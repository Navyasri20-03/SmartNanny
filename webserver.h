#ifndef SMARTNANNY_WEBSERVER_H
#define SMARTNANNY_WEBSERVER_H

// Uses ESP-IDF's built-in HTTPS server (esp_https_server.h).
// No extra library needed — it's part of the Arduino-ESP32 core.

#include <Arduino.h>
#include "esp_https_server.h"

class WebServerManager
{
public:
    WebServerManager();

    void begin();

    void loop();

private:
    httpd_handle_t _server;

    // Static restart flag (handlers are static, can't use 'this')
    static bool         _sPendingRestart;
    static unsigned long _sRestartTime;

    // ─── Route registration ───────────────────────────────────────
    static void registerHandlers(httpd_handle_t srv);

    // ─── Page handlers ────────────────────────────────────────────
    static esp_err_t handleRoot      (httpd_req_t *req);
    static esp_err_t handleCSS       (httpd_req_t *req);
    static esp_err_t handleJS        (httpd_req_t *req);
    static esp_err_t handleHealth    (httpd_req_t *req);
    static esp_err_t handleNotFound  (httpd_req_t *req, httpd_err_code_t err);

    // ─── API handlers ─────────────────────────────────────────────
    static esp_err_t handleStatus        (httpd_req_t *req);
    static esp_err_t handleDashboard     (httpd_req_t *req);
    static esp_err_t handleSettingsGet   (httpd_req_t *req);
    static esp_err_t handleSettingsPost  (httpd_req_t *req);
    static esp_err_t handleNetworkScan   (httpd_req_t *req);
    static esp_err_t handleWifiPost      (httpd_req_t *req);
    static esp_err_t handleTvToggle      (httpd_req_t *req);
    static esp_err_t handleTvSleep       (httpd_req_t *req);
    static esp_err_t handleTvSync        (httpd_req_t *req);
    static esp_err_t handleWarningsReset (httpd_req_t *req);
    static esp_err_t handleIrTest        (httpd_req_t *req);
    static esp_err_t handleSpeakerTest   (httpd_req_t *req);
    static esp_err_t handleBuzzerTest    (httpd_req_t *req);
    static esp_err_t handleRestart       (httpd_req_t *req);
    static esp_err_t handleFactoryReset  (httpd_req_t *req);
    static esp_err_t handleForgetWifi    (httpd_req_t *req);

    // ─── Helpers ──────────────────────────────────────────────────
    static String    readBody (httpd_req_t *req);
    static esp_err_t sendJson (httpd_req_t *req, const String &json);
};

extern WebServerManager webServer;

#endif