#include "webserver.h"

#include <new>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <time.h>

// mbedTLS headers removed - using static cert from cert.h

#include "html.h"
#include "style.h"
#include "script.h"
#include "cert.h"
#include "config.h"
#include "settings.h"
#include "wifi_manager.h"
#include "statistics.h"
#include "state.h"
#include "sensor.h"
#include "player.h"
#include "tvcontrol.h"
#include "ircontrol.h"
#include "app.h"   // warningCount, tvEnforcedOff, resetWarnings()

//============================================================
// Static member init
//============================================================

WebServerManager webServer;

bool              WebServerManager::_sPendingRestart = false;
unsigned long     WebServerManager::_sRestartTime    = 0;
SemaphoreHandle_t WebServerManager::_sScanMutex      = nullptr;
String            WebServerManager::_sCachedNetworks[WebServerManager::MAX_CACHED_NETWORKS];
size_t            WebServerManager::_sCachedCount    = 0;
unsigned long     WebServerManager::_sLastScanTime   = 0;
bool              WebServerManager::_sScanInProgress = false;
std::atomic<bool> WebServerManager::_sPendingIrTest{false};
std::atomic<bool> WebServerManager::_sBuzzerTesting{false};
unsigned long     WebServerManager::_sBuzzerStopTime = 0;

//============================================================
// Constructor
//============================================================

WebServerManager::WebServerManager() : _server(nullptr) {}

// Cert generation removed — using cert.h

//============================================================
// Begin — HTTPS on port 443
//============================================================

void WebServerManager::begin()
{
    if (_sScanMutex == nullptr)
    {
        _sScanMutex = xSemaphoreCreateMutex();
    }

    httpd_ssl_config_t conf = HTTPD_SSL_CONFIG_DEFAULT();

    conf.servercert = (const uint8_t *)SERVER_CERT;
    conf.servercert_len = strlen(SERVER_CERT) + 1;
    conf.prvtkey_pem = (const uint8_t *)SERVER_KEY;
    conf.prvtkey_len = strlen(SERVER_KEY) + 1;

    // Multi-device responsiveness & ESP32 mbedTLS memory safety:
    // Each TLS socket uses ~38-40KB DRAM; capping max_open_sockets=2 + Connection: close
    // prevents -0x7F00 (MBEDTLS_ERR_SSL_ALLOC_FAILED) across concurrent devices.
    conf.httpd.stack_size        = 12288;
    conf.httpd.max_uri_handlers  = 30;
    conf.httpd.max_open_sockets  = 2;
    conf.httpd.backlog_conn      = 8;
    conf.httpd.lru_purge_enable  = true;
    conf.httpd.recv_wait_timeout = 2;
    conf.httpd.send_wait_timeout = 2;
    conf.tls_handshake_timeout_ms = 2500;

    esp_err_t ret = httpd_ssl_start(&_server, &conf);
    if (ret != ESP_OK)
    {
        Serial.printf("[Web] HTTPS start failed: %s\n", esp_err_to_name(ret));
        return;
    }

    registerHandlers(_server);

    Serial.println("[Web] HTTPS Server started on port 443.");
    Serial.printf("[Web] Free heap: %u bytes\n", ESP.getFreeHeap());
    Serial.printf("[Web] Open: https://%s/ (by IP)\n", wifiManager.getIP().toString().c_str());
    Serial.println("[Web] Open: https://smartnanny.local/ (works on any network via mDNS)");
}

//============================================================
// Loop
//============================================================

void WebServerManager::loop()
{
    if (_sPendingRestart && (long)(millis() - _sRestartTime) >= 0)
    {
        ESP.restart();
    }

    if (_sBuzzerTesting.load() && (long)(millis() - _sBuzzerStopTime) >= 0)
    {
        _sBuzzerTesting.store(false);
        buzzerStop();
    }

    if (_sPendingIrTest.exchange(false))
    {
        irController.powerToggle();
    }

    if (_sScanInProgress && _sScanMutex && xSemaphoreTake(_sScanMutex, 0) == pdTRUE)
    {
        collectScanResultsLocked();
        xSemaphoreGive(_sScanMutex);
    }
}

//============================================================
// Register all URI handlers
//============================================================

void WebServerManager::registerHandlers(httpd_handle_t srv)
{
#define REG(uri, method, handler) \
    { httpd_uri_t r = { (uri), (method), (handler), nullptr }; \
      httpd_register_uri_handler(srv, &r); }

    // Pages
    REG("/",                   HTTP_GET,  handleRoot)
    REG("/style.css",          HTTP_GET,  handleCSS)
    REG("/script.js",          HTTP_GET,  handleJS)
    REG("/favicon.ico",        HTTP_GET,  handleFavicon)
    REG("/health",             HTTP_GET,  handleHealth)

    // API — GET
    REG("/api/status",         HTTP_GET,  handleStatus)
    REG("/api/dashboard",      HTTP_GET,  handleDashboard)
    REG("/api/settings",       HTTP_GET,  handleSettingsGet)
    REG("/api/networks",       HTTP_GET,  handleNetworkScan)

    // API — POST
    REG("/api/settings",       HTTP_POST, handleSettingsPost)
    REG("/api/wifi",           HTTP_POST, handleWifiPost)
    REG("/api/tv/toggle",      HTTP_POST, handleTvToggle)
    REG("/api/tv/sleep",       HTTP_POST, handleTvSleep)
    REG("/api/tv/sync",        HTTP_POST, handleTvSync)
    REG("/api/warnings/reset", HTTP_POST, handleWarningsReset)
    REG("/api/ir/test",        HTTP_POST, handleIrTest)
    REG("/api/speaker/test",   HTTP_POST, handleSpeakerTest)
    REG("/api/buzzer/test",    HTTP_POST, handleBuzzerTest)
    REG("/api/restart",        HTTP_POST, handleRestart)
    REG("/api/reset",          HTTP_POST, handleFactoryReset)
    REG("/api/forget",         HTTP_POST, handleForgetWifi)

#undef REG

    httpd_register_err_handler(srv, HTTPD_404_NOT_FOUND, handleNotFound);
}

//============================================================
// Helpers
//============================================================

String WebServerManager::readBody(httpd_req_t *req)
{
    int len = req->content_len;
    if (len <= 0 || len > 4096) return "{}";

    char *buf = new (std::nothrow) char[len + 1];
    if (!buf) return "{}";

    int total = 0;
    int timeouts = 0;
    while (total < len)
    {
        int received = httpd_req_recv(req, buf + total, len - total);
        if (received <= 0)
        {
            if (received == HTTPD_SOCK_ERR_TIMEOUT && ++timeouts <= 2) continue;
            break;
        }
        total += received;
    }
    buf[total] = '\0';
    String result(buf);
    delete[] buf;
    return result;
}

esp_err_t WebServerManager::sendJson(httpd_req_t *req, const String &json)
{
    httpd_resp_set_type(req, "application/json");
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    httpd_resp_set_hdr(req, "Cache-Control", "no-cache");
    httpd_resp_set_hdr(req, "Connection", "close");
    return httpd_resp_sendstr(req, json.c_str()) == ESP_OK ? ESP_OK : ESP_FAIL;
}

esp_err_t WebServerManager::sendChunkedStr(httpd_req_t *req, const char *str)
{
    if (!str) return ESP_OK;
    size_t len = strlen(str);
    size_t offset = 0;
    const size_t CHUNK_SIZE = 4096;
    while (offset < len)
    {
        size_t toSend = len - offset;
        if (toSend > CHUNK_SIZE) toSend = CHUNK_SIZE;
        esp_err_t err = httpd_resp_send_chunk(req, str + offset, toSend);
        if (err != ESP_OK) return err;
        offset += toSend;
    }
    return ESP_OK;
}

void WebServerManager::collectScanResultsLocked()
{
    int16_t status = WiFi.scanComplete();
    if (status == WIFI_SCAN_RUNNING)
    {
        _sScanInProgress = true;
        return;
    }

    if (status >= 0)
    {
        int indices[32];
        int n = (status > 32) ? 32 : status;
        for (int i = 0; i < n; i++) indices[i] = i;

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (WiFi.RSSI(indices[j]) > WiFi.RSSI(indices[i]))
                {
                    int tmp = indices[i];
                    indices[i] = indices[j];
                    indices[j] = tmp;
                }
            }
        }

        _sCachedCount = 0;
        for (int i = 0; i < n && _sCachedCount < MAX_CACHED_NETWORKS; i++)
        {
            String s = WiFi.SSID(indices[i]);
            if (s.length() == 0) continue;
            bool dup = false;
            for (size_t k = 0; k < _sCachedCount; k++)
            {
                if (_sCachedNetworks[k] == s)
                {
                    dup = true;
                    break;
                }
            }
            if (!dup)
            {
                _sCachedNetworks[_sCachedCount++] = s;
            }
        }

        WiFi.scanDelete();
        _sLastScanTime = millis();
        _sScanInProgress = false;

        // If in AP-only mode, turn STA back off after scan to free memory
        if (wifiManager.isAPMode() && !wifiManager.isConnected() && !wifiManager.isConnecting())
        {
            WiFi.enableSTA(false);
        }
    }
    else
    {
        _sScanInProgress = false;
    }
}

//============================================================
// Page Handlers
//============================================================

esp_err_t WebServerManager::handleRoot(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/html");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    httpd_resp_set_hdr(req, "Connection", "close");

    // Stream self-contained HTML + CSS + JS over 1 socket to avoid parallel TLS bursts
    if (sendChunkedStr(req, HTML_HEAD) != ESP_OK)               return ESP_FAIL;
    if (httpd_resp_sendstr_chunk(req, "\n<style>\n") != ESP_OK) return ESP_FAIL;
    if (sendChunkedStr(req, STYLE_PAGE) != ESP_OK)              return ESP_FAIL;
    if (httpd_resp_sendstr_chunk(req, "\n</style>\n") != ESP_OK)return ESP_FAIL;
    if (sendChunkedStr(req, HTML_BODY) != ESP_OK)               return ESP_FAIL;
    if (httpd_resp_sendstr_chunk(req, "\n<script>\n") != ESP_OK)return ESP_FAIL;
    if (sendChunkedStr(req, SCRIPT_PAGE) != ESP_OK)             return ESP_FAIL;
    if (httpd_resp_sendstr_chunk(req, "\n</script>\n") != ESP_OK)return ESP_FAIL;
    if (sendChunkedStr(req, HTML_TAIL) != ESP_OK)               return ESP_FAIL;

    if (httpd_resp_send_chunk(req, nullptr, 0) != ESP_OK)       return ESP_FAIL;
    return ESP_OK;
}

esp_err_t WebServerManager::handleCSS(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/css");
    httpd_resp_set_hdr(req, "Cache-Control", "public, max-age=3600");
    httpd_resp_set_hdr(req, "Connection", "close");
    if (sendChunkedStr(req, STYLE_PAGE) != ESP_OK)        return ESP_FAIL;
    if (httpd_resp_send_chunk(req, nullptr, 0) != ESP_OK) return ESP_FAIL;
    return ESP_OK;
}

esp_err_t WebServerManager::handleJS(httpd_req_t *req)
{
    httpd_resp_set_type(req, "application/javascript");
    httpd_resp_set_hdr(req, "Cache-Control", "public, max-age=3600");
    httpd_resp_set_hdr(req, "Connection", "close");
    if (sendChunkedStr(req, SCRIPT_PAGE) != ESP_OK)       return ESP_FAIL;
    if (httpd_resp_send_chunk(req, nullptr, 0) != ESP_OK) return ESP_FAIL;
    return ESP_OK;
}

esp_err_t WebServerManager::handleFavicon(httpd_req_t *req)
{
    httpd_resp_set_status(req, HTTPD_204);
    httpd_resp_set_hdr(req, "Connection", "close");
    httpd_resp_send(req, nullptr, 0);
    return ESP_OK;
}

esp_err_t WebServerManager::handleHealth(httpd_req_t *req)
{
    httpd_resp_set_hdr(req, "Connection", "close");
    httpd_resp_sendstr(req, "OK");
    return ESP_OK;
}

esp_err_t WebServerManager::handleNotFound(httpd_req_t *req, httpd_err_code_t /*err*/)
{
    httpd_resp_set_type(req, "application/json");
    httpd_resp_set_hdr(req, "Connection", "close");
    httpd_resp_send_err(req, HTTPD_404_NOT_FOUND, "{\"error\":\"Not Found\"}");
    return ESP_FAIL;
}

//============================================================
// GET /api/status
//============================================================

esp_err_t WebServerManager::handleStatus(httpd_req_t *req)
{
    StaticJsonDocument<384> doc;
    bool isConn = wifiManager.isConnected();
    doc["setup"]      = !isConn;
    doc["apMode"]     = wifiManager.isAPMode();
    doc["connected"]  = isConn;
    doc["connecting"] = wifiManager.isConnecting();
    doc["ssid"]       = wifiManager.getSSID();
    doc["device"]     = settingsManager.get().deviceName;
    doc["version"]    = PROJECT_VERSION;

    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// GET /api/dashboard
//============================================================

esp_err_t WebServerManager::handleDashboard(httpd_req_t *req)
{
    StaticJsonDocument<2048> doc;

    float dist = statistics.getLastDistance();
    doc["distance"]       = (dist > 0) ? String(dist, 1) : String("--");
    doc["state"]          = stateManager.getStateName();
    doc["tv"]             = tvController.isTvOn();
    doc["speaker"]        = audioPlayer.isReady();
    doc["uptime"]         = millis() / 1000;
    doc["sleepTimer"]     = tvController.getSleepTimerRemaining();
    doc["warningCount"]   = warningCount;
    doc["warningLimit"]   = WARNING_LIMIT;
    doc["tvEnforcedOff"]  = tvEnforcedOff;

    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 0))
    {
        char ts[9];
        sprintf(ts, "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
        doc["currentTime"] = String(ts);
    }
    else doc["currentTime"] = "--:--:--";

    JsonObject wifi = doc.createNestedObject("wifi");
    wifi["connected"] = wifiManager.isConnected();
    wifi["ssid"]      = wifiManager.getSSID();
    wifi["ip"]        = wifiManager.getIP().toString();
    wifi["rssi"]      = WiFi.RSSI();

    JsonObject stats = doc.createNestedObject("statistics");
    stats["warnings"]       = statistics.getWarningCount();
    stats["tvOff"]          = statistics.getTvOffCount();
    stats["protectionTime"] = statistics.getProtectionTime();
    stats["maxDistance"]    = statistics.getMaxDistance();
    stats["minDistance"]    = statistics.getMinDistance();

    JsonArray logs = doc.createNestedArray("logs");
    for (uint8_t i = 0; i < statistics.getLogCount(); i++)
        logs.add(statistics.getLog(i));

    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// GET /api/settings
//============================================================

esp_err_t WebServerManager::handleSettingsGet(httpd_req_t *req)
{
    SmartNannySettings s = settingsManager.get();
    StaticJsonDocument<512> doc;
    doc["distance"]         = s.distanceLimit;
    doc["warning"]          = s.warningTime;
    doc["volume"]           = s.volume;
    doc["irRepeat"]         = s.irRepeat;
    doc["mode"]             = s.controlMode;
    doc["autoTV"]           = s.autoTVOn;
    doc["device"]           = s.deviceName;
    doc["tvMac"]            = s.tvMacAddress;
    doc["haWebhook"]        = s.haWebhook;
    doc["bedtimeEnabled"]   = s.bedtimeEnabled;
    doc["bedtimeOffHour"]   = s.bedtimeOffHour;
    doc["bedtimeOffMinute"] = s.bedtimeOffMinute;
    doc["bedtimeOnHour"]    = s.bedtimeOnHour;
    doc["bedtimeOnMinute"]  = s.bedtimeOnMinute;
    doc["timeZoneOffset"]   = s.timeZoneOffset;

    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/settings
//============================================================

esp_err_t WebServerManager::handleSettingsPost(httpd_req_t *req)
{
    String body = readBody(req);
    StaticJsonDocument<512> json;
    if (deserializeJson(json, body))
    {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "{\"error\":\"Bad JSON\"}");
        return ESP_FAIL;
    }

    SmartNannySettings &s = settingsManager.get();
    if (json.containsKey("distance"))        s.distanceLimit   = json["distance"];
    if (json.containsKey("warning"))         s.warningTime     = json["warning"];
    if (json.containsKey("volume"))          { s.volume = json["volume"]; audioPlayer.setVolume(s.volume); }
    if (json.containsKey("irRepeat"))        { s.irRepeat = json["irRepeat"]; irController.setRepeatCount(s.irRepeat); }
    if (json.containsKey("mode"))            s.controlMode     = json["mode"];
    if (json.containsKey("autoTV"))          s.autoTVOn        = json["autoTV"];
    if (json.containsKey("tvMac"))           s.tvMacAddress    = json["tvMac"].as<String>();
    if (json.containsKey("haWebhook"))       s.haWebhook       = json["haWebhook"].as<String>();
    if (json.containsKey("bedtimeEnabled"))  s.bedtimeEnabled  = json["bedtimeEnabled"];
    if (json.containsKey("bedtimeOffHour"))  s.bedtimeOffHour  = json["bedtimeOffHour"];
    if (json.containsKey("bedtimeOffMinute"))s.bedtimeOffMinute= json["bedtimeOffMinute"];
    if (json.containsKey("bedtimeOnHour"))   s.bedtimeOnHour   = json["bedtimeOnHour"];
    if (json.containsKey("bedtimeOnMinute")) s.bedtimeOnMinute = json["bedtimeOnMinute"];
    if (json.containsKey("timeZoneOffset"))  s.timeZoneOffset  = json["timeZoneOffset"];
    settingsManager.save();

    StaticJsonDocument<128> doc;
    doc["success"] = true;
    doc["message"] = "Settings Saved";
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// GET /api/networks
//============================================================

esp_err_t WebServerManager::handleNetworkScan(httpd_req_t *req)
{
    bool forceRefresh = false;
    bool cachedOnly   = false;
    char qbuf[32];
    if (httpd_req_get_url_query_str(req, qbuf, sizeof(qbuf)) == ESP_OK)
    {
        char val[8];
        if (httpd_query_key_value(qbuf, "refresh", val, sizeof(val)) == ESP_OK)
        {
            forceRefresh = (strcmp(val, "1") == 0);
        }
        if (httpd_query_key_value(qbuf, "cached", val, sizeof(val)) == ESP_OK)
        {
            cachedOnly = (strcmp(val, "1") == 0);
        }
    }

    StaticJsonDocument<1536> doc;
    JsonArray networks = doc.createNestedArray("networks");
    bool scanning = false;

    if (_sScanMutex && xSemaphoreTake(_sScanMutex, pdMS_TO_TICKS(100)) == pdTRUE)
    {
        collectScanResultsLocked();

        if (!cachedOnly &&
            !_sScanInProgress &&
            !wifiManager.isConnecting() &&
            (forceRefresh || _sLastScanTime == 0 || (millis() - _sLastScanTime > 30000)))
        {
            if (WiFi.scanNetworks(true) == WIFI_SCAN_RUNNING)
            {
                _sScanInProgress = true;
            }
        }

        for (size_t i = 0; i < _sCachedCount; i++)
        {
            networks.add(_sCachedNetworks[i]);
        }
        scanning = _sScanInProgress;
        xSemaphoreGive(_sScanMutex);
    }

    doc["scanning"] = scanning;

    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/wifi
//============================================================

esp_err_t WebServerManager::handleWifiPost(httpd_req_t *req)
{
    String body = readBody(req);
    StaticJsonDocument<256> json;
    if (deserializeJson(json, body))
    {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "{\"error\":\"Bad JSON\"}");
        return ESP_FAIL;
    }

    String newSSID = json["ssid"] | "";
    String newPass = json["password"] | "";

    if (newSSID.length() == 0)
    {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "{\"error\":\"SSID required\"}");
        return ESP_FAIL;
    }

    settingsManager.setWiFi(newSSID, newPass);
    if (json.containsKey("device"))
    {
        String dev = json["device"] | "";
        if (dev.length() > 0) settingsManager.setDeviceName(dev);
    }
    settingsManager.save();

    StaticJsonDocument<128> doc;
    doc["success"] = true;
    doc["message"] = "Wi-Fi Saved. Restarting...";
    String r; serializeJson(doc, r);
    sendJson(req, r);

    _sPendingRestart = true;
    _sRestartTime    = millis() + 800;
    return ESP_OK;
}

//============================================================
// POST /api/tv/toggle
//============================================================

esp_err_t WebServerManager::handleTvToggle(httpd_req_t *req)
{
    bool success = tvController.togglePower();
    StaticJsonDocument<128> doc;
    doc["success"] = success;
    doc["tvState"] = tvController.isTvOn();
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/tv/sleep
//============================================================

esp_err_t WebServerManager::handleTvSleep(httpd_req_t *req)
{
    String body = readBody(req);
    StaticJsonDocument<128> json; deserializeJson(json, body);
    tvController.setSleepTimer(json["minutes"] | 0);

    StaticJsonDocument<128> doc;
    doc["success"]    = true;
    doc["sleepTimer"] = tvController.getSleepTimerRemaining();
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/tv/sync
//============================================================

esp_err_t WebServerManager::handleTvSync(httpd_req_t *req)
{
    String body = readBody(req);
    StaticJsonDocument<128> json; deserializeJson(json, body);
    if (json.containsKey("state")) tvController.setTvState((bool)json["state"]);

    StaticJsonDocument<128> doc;
    doc["success"] = true; doc["tvState"] = tvController.isTvOn();
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/warnings/reset
//============================================================

esp_err_t WebServerManager::handleWarningsReset(httpd_req_t *req)
{
    Serial.println("[API] POST /api/warnings/reset — manual reset by parent.");
    resetWarnings();

    if (stateManager.isState(STATE_TV_OFF))
    {
        stateManager.setState(STATE_SAFE);
        tvController.turnOn(true);
        statistics.addLog("Warning reset by parent — TV restored manually.");
    }

    StaticJsonDocument<128> doc;
    doc["success"]      = true;
    doc["warningCount"] = warningCount;
    doc["message"]      = "Warnings reset. System ready.";
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/ir/test
//============================================================

esp_err_t WebServerManager::handleIrTest(httpd_req_t *req)
{
    _sPendingIrTest.store(true);
    StaticJsonDocument<128> doc;
    doc["success"] = true; doc["message"] = "IR signal sent";
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/speaker/test
//============================================================

esp_err_t WebServerManager::handleSpeakerTest(httpd_req_t *req)
{
    bool ready = audioPlayer.isReady();
    if (ready) audioPlayer.play(1);

    StaticJsonDocument<128> doc;
    doc["success"] = ready;
    doc["speaker"] = ready;
    doc["message"] = ready ? "Playing track 1" : "Speaker not ready";
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/buzzer/test
//============================================================

esp_err_t WebServerManager::handleBuzzerTest(httpd_req_t *req)
{
    Serial.println("[API] POST /api/buzzer/test");
    _sBuzzerTesting.store(false);
    buzzerStart();
    _sBuzzerStopTime = millis() + 1000;
    _sBuzzerTesting.store(true);

    StaticJsonDocument<128> doc;
    doc["success"] = true;
    doc["message"] = "Buzzer tested for 1s";
    String r; serializeJson(doc, r);
    return sendJson(req, r);
}

//============================================================
// POST /api/restart
//============================================================

esp_err_t WebServerManager::handleRestart(httpd_req_t *req)
{
    StaticJsonDocument<128> doc;
    doc["success"] = true; doc["message"] = "Restarting";
    String r; serializeJson(doc, r);
    sendJson(req, r);
    _sPendingRestart = true; _sRestartTime = millis() + 1000;
    return ESP_OK;
}

//============================================================
// POST /api/reset
//============================================================

esp_err_t WebServerManager::handleFactoryReset(httpd_req_t *req)
{
    settingsManager.reset();

    StaticJsonDocument<128> doc;
    doc["success"] = true; doc["message"] = "Factory Reset Complete";
    String r; serializeJson(doc, r);
    sendJson(req, r);
    _sPendingRestart = true; _sRestartTime = millis() + 1000;
    return ESP_OK;
}

//============================================================
// POST /api/forget
//============================================================

esp_err_t WebServerManager::handleForgetWifi(httpd_req_t *req)
{
    settingsManager.setWiFi("", "");
    settingsManager.save();

    StaticJsonDocument<128> doc;
    doc["success"] = true; doc["message"] = "WiFi Credentials Removed";
    String r; serializeJson(doc, r);
    sendJson(req, r);
    _sPendingRestart = true; _sRestartTime = millis() + 1000;
    return ESP_OK;
}