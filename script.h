#ifndef SCRIPT_H
#define SCRIPT_H

const char SCRIPT_PAGE[] PROGMEM = R"rawliteral(

/***************************************************
 * Smart Nanny Dashboard — script.js
 * Fixes:
 *   - Removed broken #rescanBtn reference
 *   - Stable distance display (cached from server)
 *   - IR test & Speaker test buttons
 *   - State color coding
 *   - Signal bar rendering
 *   - Distance gauge bar
 *   - Premium toast notifications
 *   - Retry on connection loss
 ***************************************************/

'use strict';

//===========================
// Constants & State
//===========================

const UPDATE_INTERVAL    = 2500;   // Dashboard refresh ms
const RETRY_DELAY        = 2500;   // Reconnect delay after loss ms
const API_TIMEOUT_MS     = 6000;   // Request timeout ms
const DISTANCE_MAX_RANGE = 400;    // cm — for gauge bar scaling
const WARNING_LIMIT      = 3;      // Must match firmware WARNING_LIMIT

let refreshTimer       = null;
let dashboardActive    = false;
let dashboardInFlight  = false;
let dashboardFailCount = 0;
let scanPollTimers     = { setup: null, dash: null };
let currentWifiSsid    = '';
let setupMode          = false;
let lostConn           = false;

// Bluetooth state
let btDevice    = null;
let btServer    = null;
let btConnected = false;

// Previous TV state — used to detect ON/OFF transitions for auto-BLE
let prevTvOn = null; // null = not yet known (first poll)

//===========================
// DOM Helper
//===========================

function $(id) {
  return document.getElementById(id);
}

function show(id) {
  const el = $(id);
  if (el) el.classList.remove('hidden');
}

function hide(id) {
  const el = $(id);
  if (el) el.classList.add('hidden');
}

function setText(id, val) {
  const el = $(id);
  if (el) el.innerText = val;
}

function clearLogView() {
  const el = $('logs');
  if (el) el.value = '';
}

//===========================
// Password Toggle
//===========================

function togglePw(inputId, btn) {
  const inp = $(inputId);
  if (!inp) return;
  inp.type = inp.type === 'password' ? 'text' : 'password';
}

//===========================
// Toast Notification
//===========================

function toast(message, type = 'success') {
  // Remove existing toasts
  document.querySelectorAll('.toast').forEach(t => t.remove());

  const icons = {
    success: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="width:18px;height:18px"><path stroke-linecap="round" stroke-linejoin="round" d="M9 12.75L11.25 15 15 9.75M21 12a9 9 0 11-18 0 9 9 0 0118 0z"/></svg>',
    error:   '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="width:18px;height:18px"><path stroke-linecap="round" stroke-linejoin="round" d="M9.75 9.75l4.5 4.5m0-4.5l-4.5 4.5M21 12a9 9 0 11-18 0 9 9 0 0118 0z"/></svg>',
    info:    '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="width:18px;height:18px"><path stroke-linecap="round" stroke-linejoin="round" d="M11.25 11.25l.041-.02a.75.75 0 011.063.852l-.708 2.836a.75.75 0 001.063.853l.041-.021M21 12a9 9 0 11-18 0 9 9 0 0118 0zm-9-3.75h.008v.008H12V8.25z"/></svg>'
  };

  const el = document.createElement('div');
  el.className = `toast toast-${type}`;
  el.innerHTML = (icons[type] || '') + `<span>${message}</span>`;
  document.body.appendChild(el);

  setTimeout(() => {
    el.style.opacity = '0';
    el.style.transform = 'translateY(10px)';
    el.style.transition = 'all 0.3s';
    setTimeout(() => el.remove(), 350);
  }, 2800);
}

//===========================
// HTTP API Helper
//===========================

async function api(url, method = 'GET', body = null, retryOnNetErr = (method === 'GET')) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), API_TIMEOUT_MS);
  const options = {
    method,
    signal: controller.signal
  };
  if (body !== null) {
    options.headers = { 'Content-Type': 'application/json' };
    options.body = JSON.stringify(body);
  }

  try {
    const response = await fetch(url, options);
    clearTimeout(timer);
    if (!response.ok) throw new Error(`HTTP ${response.status}`);
    return await response.json();
  } catch (e) {
    clearTimeout(timer);
    if (retryOnNetErr && (!e.message || !e.message.startsWith('HTTP '))) {
      await new Promise(r => setTimeout(r, 150));
      return api(url, method, body, false);
    }
    throw e;
  }
}

//===========================
// Initialization
//===========================

if (document.readyState === 'loading') {
  document.addEventListener('DOMContentLoaded', initialize);
} else {
  initialize();
}

async function initialize() {
  console.log('[SmartNanny] Initializing...');
  try {
    const status = await api('/api/status');
    console.log('[SmartNanny] Status:', status);

    currentWifiSsid = status.ssid || '';
    if (status.device && $('deviceName')) {
      $('deviceName').value = status.device;
    }
    const offlineBtn = $('offlineBtn');
    if (offlineBtn) {
      offlineBtn.innerText = status.connected ? 'Continue to Dashboard' : 'Continue Offline';
    }

    if (!status.connected) {
      // ESP32 is in AP mode -> always load Wi-Fi setup page
      setupMode = true;
      stopDashboard();
      hide('loadingPage');
      hide('dashboardPage');
      show('setupPage');
      scanNetworks(false);
    } else {
      // Saved Wi-Fi is connected -> open directly to dashboard
      setupMode = false;
      hide('loadingPage');
      hide('setupPage');
      show('dashboardPage');
      await loadSettings();
      startDashboard();
    }
  } catch (e) {
    console.error('[SmartNanny] Init failed:', e);
    toast('Cannot reach ESP32', 'error');
    // Retry after delay
    setTimeout(initialize, RETRY_DELAY);
  }
}

//===========================
// Dashboard Loop
//===========================

function startDashboard() {
  stopDashboard();
  dashboardActive = true;
  dashboardFailCount = 0;
  updateDashboard();
  dashScanNetworks(false, true);
}

function stopDashboard() {
  dashboardActive = false;
  if (refreshTimer) {
    clearTimeout(refreshTimer);
    refreshTimer = null;
  }
}

function scheduleNextDashboardPoll() {
  if (!dashboardActive) return;
  if (refreshTimer) clearTimeout(refreshTimer);
  refreshTimer = setTimeout(() => {
    if (dashboardActive && !document.hidden) {
      updateDashboard();
    } else if (dashboardActive) {
      scheduleNextDashboardPoll();
    }
  }, UPDATE_INTERVAL);
}

document.addEventListener('visibilitychange', () => {
  if (!document.hidden && dashboardActive && !dashboardInFlight) {
    if (refreshTimer) clearTimeout(refreshTimer);
    updateDashboard();
  }
});

//===========================
// Update Dashboard
//===========================

async function updateDashboard() {
  if (dashboardInFlight) return;
  dashboardInFlight = true;
  try {
    const data = await api('/api/dashboard');
    dashboardFailCount = 0;
    lostConn = false;

    // --- Distance ---
    const distNum = parseFloat(data.distance);
    const distDisplay = isNaN(distNum) ? '-- cm' : distNum.toFixed(1) + ' cm';
    setText('distance', distDisplay);

    // Distance gauge bar
    const barPct = isNaN(distNum) ? 0 : Math.min(100, (distNum / DISTANCE_MAX_RANGE) * 100);
    const distBar = $('distBar');
    if (distBar) distBar.style.width = barPct + '%';

    // --- State ---
    const stateName = data.state || 'SAFE';
    const stateEl   = $('status');
    if (stateEl) {
      stateEl.innerText = stateName;
      stateEl.className = 'stat-value ' + getStateClass(stateName);
    }

    // --- Time ---
    if (data.currentTime) setText('liveLocalTime', data.currentTime);

    // --- TV ---
    const tvOn = data.tv;
    const tvEl = $('tvStatus');
    if (tvEl) {
      tvEl.innerText = tvOn ? 'ON' : 'OFF';
      tvEl.style.color = tvOn ? 'var(--green)' : 'var(--red)';
    }

    // --- Auto Bluetooth sync on TV state change ---
    // Only fire if: BT is connected AND TV state actually changed this poll.
    // prevTvOn === null means first poll — don't fire on initial load.
    if (btConnected && prevTvOn !== null && prevTvOn !== tvOn) {
      if (tvOn) {
        // TV just turned ON (child left, system restored) → send BLE ON
        console.log('[BT-Auto] TV turned ON — sending BLE Power ON');
        bluetoothTvPower(true);
        toast('BLE: Auto Power ON sent to TV 📺', 'info');
      } else {
        // TV just turned OFF (enforced by system or manual) → send BLE OFF
        console.log('[BT-Auto] TV turned OFF — sending BLE Power OFF');
        bluetoothTvPower(false);
        toast('BLE: Auto Power OFF sent to TV 🔴', 'info');
      }
    }
    prevTvOn = tvOn; // Update tracked state for next poll

    // --- Warning Integrity ---
    updateWarningUI(data.warningCount || 0, data.tvEnforcedOff || false);

    // --- Speaker ---
    const spkEl = $('speakerStatus');
    if (spkEl) {
      spkEl.innerText = data.speaker ? 'READY' : 'OFFLINE';
      spkEl.style.color = data.speaker ? 'var(--green)' : 'var(--red)';
    }

    // --- WiFi ---
    const wifi  = data.wifi || {};
    const wfEl  = $('wifiStatus');
    if (wfEl) {
      wfEl.innerText = wifi.connected ? (wifi.ssid || 'Connected') : 'Offline';
      wfEl.style.color = wifi.connected ? 'var(--green)' : 'var(--red)';
    }

    updateSignalBars(wifi.rssi || -100);

    // Footer IP
    if (wifi.ip) setText('footerIP', wifi.ip);

    // --- Connection chip ---
    const chip     = $('connectionChip');
    const chipText = $('chipText');
    if (chip && chipText) {
      if (wifi.connected) {
        chip.className = 'chip chip-online';
        chipText.innerText = wifi.ssid || 'Connected';
      } else {
        chip.className = 'chip chip-offline';
        chipText.innerText = 'Offline';
      }
    }

    // --- Bedtime controls state ---
    const btFields = ['bedtimeEnabled', 'bedtimeOff', 'bedtimeOn', 'timeZoneOffset'];
    const btWarn   = $('bedtimeWarning');
    const btCard   = $('bedtimeCard');
    if (btWarn && btCard) {
      if (!wifi.connected) {
        btWarn.classList.remove('hidden');
        btCard.style.opacity = '0.6';
        btFields.forEach(id => { const el = $(id); if (el) el.disabled = true; });
      } else {
        btWarn.classList.add('hidden');
        btCard.style.opacity = '1';
        btFields.forEach(id => { const el = $(id); if (el) el.disabled = false; });
      }
    }

    // --- Uptime ---
    setText('uptime', formatTime(data.uptime || 0));

    // --- Sleep Timer ---
    const sleepEl = $('sleepTimerStatus');
    if (sleepEl) {
      if (data.sleepTimer > 0) {
        sleepEl.innerText = data.sleepTimer + 'm left';
        sleepEl.className = 'badge badge-active';
      } else {
        sleepEl.innerText = 'Off';
        sleepEl.className = 'badge badge-off';
      }
    }

    // --- Statistics ---
    updateStatistics(data.statistics || {});

    // --- Logs ---
    updateLogs(data.logs || []);

  } catch (e) {
    dashboardFailCount++;
    if (dashboardFailCount >= 2 && !lostConn) {
      lostConn = true;
      console.error('[SmartNanny] Dashboard update failed:', e);
      toast('Connection lost — retrying...', 'error');

      // Mark connection chip as offline
      const chip = $('connectionChip');
      if (chip) chip.className = 'chip chip-offline';
      const chipText = $('chipText');
      if (chipText) chipText.innerText = 'Offline';
    }
    // Keep retrying via chained setTimeout — don't stack overlapping requests
  } finally {
    dashboardInFlight = false;
    scheduleNextDashboardPoll();
  }
}

//===========================
// Warning Integrity UI
//===========================

function updateWarningUI(count, enforced) {
  const display = $('warningDisplay');
  const bar     = $('warnBar');
  const banner  = $('tvLockedBanner');
  const resetBtn = $('resetWarningsBtn');
  const card    = $('warningCard');

  if (display) display.innerText = count + ' / ' + WARNING_LIMIT;

  if (bar) {
    const pct = Math.min(100, (count / WARNING_LIMIT) * 100);
    bar.style.width = pct + '%';
    bar.classList.toggle('at-limit', count >= WARNING_LIMIT);
  }

  if (banner) banner.classList.toggle('hidden', !enforced);
  if (resetBtn) resetBtn.classList.toggle('hidden', !enforced);
  if (card) card.style.border = enforced
    ? '1px solid rgba(248,113,113,0.5)'
    : '';
}

async function resetWarnings() {
  try {
    const res = await api('/api/warnings/reset', 'POST');
    toast(res.message || 'Warnings reset!', 'success');
    updateDashboard();
  } catch (e) {
    toast('Failed to reset warnings', 'error');
  }
}

//===========================
// State Class Helper
//===========================

function getStateClass(state) {
  const s = state.toUpperCase();
  if (s.includes('SAFE'))    return 'state-safe';
  if (s.includes('WARNING')) return 'state-warning';
  if (s.includes('COUNTDOWN')) return 'state-warning';
  if (s.includes('TV_OFF') || s.includes('TVOFF')) return 'state-danger';
  if (s.includes('WAIT'))    return 'state-wait';
  if (s.includes('CHILD'))   return 'state-warning';
  return '';
}

//===========================
// Signal Bars
//===========================

function updateSignalBars(rssi) {
  const bars     = $('signalBars');
  if (!bars) return;
  const spans    = bars.querySelectorAll('span');
  const quality  = rssiToBars(rssi);
  spans.forEach((s, i) => {
    s.classList.toggle('active', i < quality);
  });
}

function rssiToBars(rssi) {
  if (rssi >= -55) return 4;
  if (rssi >= -67) return 3;
  if (rssi >= -75) return 2;
  if (rssi >= -85) return 1;
  return 0;
}

//===========================
// Statistics
//===========================

function updateStatistics(stats) {
  setText('warningCount',   stats.warnings || 0);
  setText('tvOffCount',     stats.tvOff    || 0);
  setText('protectionTime', formatTime(stats.protectionTime || 0));
  const maxDist = stats.maxDistance || 0;
  setText('maxDistance', maxDist > 0 ? maxDist.toFixed(1) + ' cm' : '-- cm');
}

//===========================
// Logs
//===========================

function updateLogs(logs) {
  if (Array.isArray(logs)) {
    const el = $('logs');
    if (el) {
      el.value = logs.join('\n');
      el.scrollTop = el.scrollHeight;
    }
  }
}

//===========================
// Settings Load
//===========================

async function loadSettings() {
  try {
    const data = await api('/api/settings');

    const ds = $('distanceSlider');
    if (ds) { ds.value = data.distance; }
    setText('distanceValue', (data.distance || 200) + ' cm');

    const wt = $('warningTime');
    if (wt) wt.value = data.warning;

    const vs = $('volumeSlider');
    if (vs) { vs.value = data.volume; }
    setText('volumeValue', data.volume || 30);

    const ir = $('irRepeat');
    if (ir) ir.value = data.irRepeat;

    const tm = $('tvMode');
    if (tm) tm.value = data.mode;

    const atv = $('autoTV');
    if (atv) atv.checked = data.autoTV;

    const mac = $('tvMac');
    if (mac && data.tvMac) mac.value = data.tvMac;

    const ha = $('haWebhook');
    if (ha && data.haWebhook) ha.value = data.haWebhook;

    const be = $('bedtimeEnabled');
    if (be) be.checked = data.bedtimeEnabled;

    const bOff = $('bedtimeOff');
    if (bOff) bOff.value =
      String(data.bedtimeOffHour || 21).padStart(2, '0') + ':' +
      String(data.bedtimeOffMinute || 0).padStart(2, '0');

    const bOn = $('bedtimeOn');
    if (bOn) bOn.value =
      String(data.bedtimeOnHour || 7).padStart(2, '0') + ':' +
      String(data.bedtimeOnMinute || 0).padStart(2, '0');

    const tz = $('timeZoneOffset');
    if (tz) tz.value = data.timeZoneOffset || 5.5;

  } catch (e) {
    console.warn('[SmartNanny] Could not load settings:', e);
  }
}

//===========================
// Save Settings
//===========================

async function saveSettings() {
  try {
    let bOffH = 21, bOffM = 0, bOnH = 7, bOnM = 0;

    const bOff = $('bedtimeOff');
    if (bOff && bOff.value) {
      const parts = bOff.value.split(':');
      bOffH = Number(parts[0]); bOffM = Number(parts[1]);
    }

    const bOn = $('bedtimeOn');
    if (bOn && bOn.value) {
      const parts = bOn.value.split(':');
      bOnH = Number(parts[0]); bOnM = Number(parts[1]);
    }

    await api('/api/settings', 'POST', {
      distance:        Number($('distanceSlider').value),
      warning:         Number($('warningTime').value),
      volume:          Number($('volumeSlider').value),
      irRepeat:        Number($('irRepeat').value),
      mode:            Number($('tvMode').value),
      autoTV:          $('autoTV').checked,
      tvMac:           $('tvMac').value,
      haWebhook:       $('haWebhook').value,
      bedtimeEnabled:  $('bedtimeEnabled').checked,
      bedtimeOffHour:  bOffH,
      bedtimeOffMinute: bOffM,
      bedtimeOnHour:   bOnH,
      bedtimeOnMinute: bOnM,
      timeZoneOffset:  Number($('timeZoneOffset').value)
    });

    toast('Settings saved!', 'success');
  } catch (e) {
    toast('Failed to save settings', 'error');
  }
}

//===========================
// WiFi Setup
//===========================

async function fetchAndRenderNetworks(opts) {
  const { key, listId, btnId, forceRefresh = false, cachedOnly = false, preselect = '', shouldContinue = () => true, toastDone = false } = opts;
  if (scanPollTimers[key]) {
    clearTimeout(scanPollTimers[key]);
    scanPollTimers[key] = null;
  }
  const btn = $(btnId);
  if (btn && (forceRefresh || toastDone)) btn.style.opacity = '0.5';
  try {
    const url    = forceRefresh
      ? '/api/networks?refresh=1'
      : (cachedOnly ? '/api/networks?cached=1' : '/api/networks');
    const result = await api(url);
    const list   = $(listId);
    if (!list) return;
    const prevSelected = list.value;
    list.innerHTML = '';

    if (!result.networks || result.networks.length === 0) {
      const opt = document.createElement('option');
      opt.value = '';
      opt.text  = result.scanning ? 'Scanning...' : 'No networks found';
      list.appendChild(opt);
    } else {
      result.networks.forEach(ssid => {
        const opt = document.createElement('option');
        opt.value = ssid; opt.text = ssid;
        list.appendChild(opt);
      });
      if (prevSelected && result.networks.includes(prevSelected)) {
        list.value = prevSelected;
      } else if (preselect && result.networks.includes(preselect)) {
        list.value = preselect;
      }
    }

    if (result.scanning && shouldContinue()) {
      scanPollTimers[key] = setTimeout(() => {
        fetchAndRenderNetworks({ ...opts, forceRefresh: false });
      }, 1000);
    } else if (!result.scanning && toastDone) {
      toast('Scan complete', 'info');
    }
  } catch (e) {
    toast('Wi-Fi scan failed', 'error');
  } finally {
    if (btn) btn.style.opacity = '1';
  }
}

function scanNetworks(forceRefresh = false) {
  return fetchAndRenderNetworks({
    key: 'setup',
    listId: 'wifiList',
    btnId: 'scanBtn',
    forceRefresh,
    preselect: currentWifiSsid,
    shouldContinue: () => setupMode,
    toastDone: false
  });
}

function showNoPasswordConfirm(ssid) {
  return new Promise((resolve) => {
    const modal   = $('noPwModal');
    const msg     = $('noPwModalMsg');
    const cancel  = $('noPwCancelBtn');
    const confirm = $('noPwConfirmBtn');
    if (!modal || !cancel || !confirm) {
      resolve(window.confirm(`No password entered for "${ssid}". Connect without a password?`));
      return;
    }

    if (msg) {
      msg.textContent = `No Wi-Fi password was entered for "${ssid}". Do you want to connect without a password, or go back and enter one?`;
    }

    const cleanup = (result) => {
      modal.classList.add('hidden');
      cancel.removeEventListener('click', onCancel);
      confirm.removeEventListener('click', onConfirm);
      modal.removeEventListener('click', onBackdrop);
      document.removeEventListener('keydown', onKey);
      if (!result) {
        const pwEl = $('wifiPassword');
        if (pwEl) pwEl.focus();
      }
      resolve(result);
    };

    const onCancel   = () => cleanup(false);
    const onConfirm  = () => cleanup(true);
    const onBackdrop = (e) => { if (e.target === modal) cleanup(false); };
    const onKey      = (e) => { if (e.key === 'Escape') cleanup(false); };

    cancel.addEventListener('click', onCancel);
    confirm.addEventListener('click', onConfirm);
    modal.addEventListener('click', onBackdrop);
    document.addEventListener('keydown', onKey);

    modal.classList.remove('hidden');
    cancel.focus();
  });
}

async function saveWifi() {
  const ssid = $('wifiList')     ? $('wifiList').value     : '';
  const pw   = $('wifiPassword') ? $('wifiPassword').value : '';
  const name = $('deviceName')   ? $('deviceName').value   : 'Smart Nanny';

  if (!ssid) { toast('Please select a network', 'error'); return; }

  if (!pw) {
    const proceed = await showNoPasswordConfirm(ssid);
    if (!proceed) return;
  }

  const btn = $('connectBtn');
  if (btn) btn.disabled = true;
  try {
    await api('/api/wifi', 'POST', { ssid, password: pw, device: name });
    toast('Wi-Fi saved! Restarting and connecting to ' + ssid + '...', 'success');
    setTimeout(() => { if (btn) btn.disabled = false; }, 5000);
  } catch (e) {
    toast('Cannot save Wi-Fi', 'error');
    if (btn) btn.disabled = false;
  }
}

//===========================
// Dashboard Wi-Fi
//===========================

function dashScanNetworks(forceRefresh = false, cachedOnly = false) {
  return fetchAndRenderNetworks({
    key: 'dash',
    listId: 'dashWifiList',
    btnId: 'dashScanBtn',
    forceRefresh,
    cachedOnly,
    shouldContinue: () => !setupMode,
    toastDone: forceRefresh
  });
}

async function dashConnectWifi() {
  const btn = $('dashConnectBtn');
  try {
    const ssid = $('dashWifiList').value;
    const pw   = $('dashWifiPassword').value;
    if (!ssid) { toast('Please select a network', 'error'); return; }

    if (btn) { btn.disabled = true; btn.innerText = 'Saving...'; }
    await api('/api/wifi', 'POST', { ssid, password: pw });
    toast('Wi-Fi saved! Restarting and connecting to ' + ssid + '...', 'success');
    setTimeout(() => {
      if (btn) { btn.disabled = false; btn.innerText = 'Connect to Network'; }
    }, 5000);
  } catch (e) {
    toast('Cannot save Wi-Fi', 'error');
    if (btn) { btn.disabled = false; btn.innerText = 'Connect to Network'; }
  }
}

//===========================
// TV Controls
//===========================

async function toggleTV() {
  try {
    await api('/api/tv/toggle', 'POST');
    updateDashboard();
    toast('TV toggled', 'info');
  } catch (e) {
    toast('Failed to toggle TV', 'error');
  }
}

async function syncTV() {
  try {
    const tvEl     = $('tvStatus');
    const isOn     = tvEl && tvEl.innerText.trim() === 'ON';
    await api('/api/tv/sync', 'POST', { state: !isOn });
    updateDashboard();
    toast('TV state synced', 'success');
  } catch (e) {
    toast('Failed to sync TV', 'error');
  }
}

async function setSleepTimer(minutes) {
  try {
    await api('/api/tv/sleep', 'POST', { minutes });
    toast(minutes > 0 ? `Sleep timer: ${minutes}m` : 'Sleep timer cancelled', 'info');
    updateDashboard();
  } catch (e) {
    toast('Failed to set timer', 'error');
  }
}

//===========================
// IR Test
//===========================

async function testIR() {
  const btn = $('testIrBtn');
  if (btn) { btn.innerText = 'Sending...'; btn.disabled = true; }
  try {
    const res = await api('/api/ir/test', 'POST');
    toast(res.message || 'IR signal sent!', 'success');
  } catch (e) {
    toast('IR test failed', 'error');
  } finally {
    if (btn) { btn.innerText = 'Test IR'; btn.disabled = false; }
  }
}

//===========================
// Speaker Test
//===========================

async function testSpeaker() {
  const btn  = $('testSpeakerBtn');
  const btn2 = $('testSpeakerBtn2');
  [btn, btn2].forEach(b => { if (b) { b.innerText = 'Playing...'; b.disabled = true; } });
  try {
    const res = await api('/api/speaker/test', 'POST');
    if (res.success) {
      toast('Playing 0001.mp3 — listen for audio!', 'success');
    } else {
      toast('Speaker not ready: ' + (res.message || ''), 'error');
    }
  } catch (e) {
    toast('Speaker test failed', 'error');
  } finally {
    [btn, btn2].forEach(b => {
      if (b) { b.innerText = b.id === 'testSpeakerBtn2' ? 'Test Audio' : 'Test Sound'; b.disabled = false; }
    });
  }
}

//===========================
// Buzzer Test
//===========================

async function testBuzzer() {
  const btn = $('testBuzzerBtn');
  if (btn) { btn.innerText = 'Buzzing...'; btn.disabled = true; }
  try {
    const res = await api('/api/buzzer/test', 'POST');
    toast(res.message || 'Buzzer tested!', 'success');
  } catch (e) {
    toast('Buzzer test failed', 'error');
  } finally {
    if (btn) { btn.innerText = 'Test Buzzer'; btn.disabled = false; }
  }
}

//===========================
// System
//===========================

async function restartESP() {
  if (!confirm('Restart Smart Nanny?')) return;
  try {
    await api('/api/restart', 'POST');
    toast('Restarting...', 'info');
  } catch (e) {
    toast('Restart sent', 'info');
  }
}

async function factoryReset() {
  if (!confirm('⚠️ This will erase ALL settings. Are you sure?')) return;
  try {
    await api('/api/reset', 'POST');
    toast('Factory reset — rebooting', 'info');
  } catch (e) {
    toast('Reset sent', 'info');
  }
}

async function forgetWifi() {
  if (!confirm('Remove saved Wi-Fi credentials?')) return;
  try {
    await api('/api/forget', 'POST');
    toast('Wi-Fi forgotten — rebooting', 'info');
  } catch (e) {
    toast('Forget sent', 'info');
  }
}

//===========================
// Format Time HH:MM:SS
//===========================

function formatTime(seconds) {
  seconds = parseInt(seconds) || 0;
  const h = Math.floor(seconds / 3600);
  const m = Math.floor((seconds % 3600) / 60);
  const s = seconds % 60;
  return String(h).padStart(2,'0') + ':' +
         String(m).padStart(2,'0') + ':' +
         String(s).padStart(2,'0');
}

//===========================
// Slider Labels
//===========================

const distSlider = $('distanceSlider');
if (distSlider) {
  distSlider.oninput = function() {
    setText('distanceValue', this.value + ' cm');
  };
}

const volSlider = $('volumeSlider');
if (volSlider) {
  volSlider.oninput = function() {
    setText('volumeValue', this.value);
  };
}

//===========================
// Event Listeners
//===========================

// Setup page
const scanBtn    = $('scanBtn');    if (scanBtn)    scanBtn.onclick    = () => scanNetworks(true);
const connectBtn = $('connectBtn'); if (connectBtn) connectBtn.onclick = saveWifi;
const offlineBtn = $('offlineBtn'); if (offlineBtn) offlineBtn.onclick = async () => {
  if (scanPollTimers.setup) { clearTimeout(scanPollTimers.setup); scanPollTimers.setup = null; }
  setupMode = false;
  hide('setupPage');
  show('dashboardPage');
  await loadSettings();
  startDashboard();
};

// Dashboard
const saveSettingsBtn = $('saveSettings');  if (saveSettingsBtn)  saveSettingsBtn.onclick  = saveSettings;
const restartBtn      = $('restartBtn');    if (restartBtn)       restartBtn.onclick       = restartESP;
const factoryResetBtn = $('factoryResetBtn'); if (factoryResetBtn) factoryResetBtn.onclick = factoryReset;
const disconnectBtn   = $('disconnectBtn'); if (disconnectBtn)    disconnectBtn.onclick    = forgetWifi;
const tvToggleBtn     = $('tvToggleBtn');   if (tvToggleBtn)      tvToggleBtn.onclick      = toggleTV;
const tvSyncBtn       = $('tvSyncBtn');     if (tvSyncBtn)        tvSyncBtn.onclick        = syncTV;
const testIrBtn       = $('testIrBtn');     if (testIrBtn)        testIrBtn.onclick        = testIR;
const testSpeakerBtn  = $('testSpeakerBtn'); if (testSpeakerBtn)  testSpeakerBtn.onclick   = testSpeaker;
const testSpeakerBtn2 = $('testSpeakerBtn2'); if (testSpeakerBtn2) testSpeakerBtn2.onclick = testSpeaker;
const testBuzzerBtn   = $('testBuzzerBtn');   if (testBuzzerBtn)   testBuzzerBtn.onclick   = testBuzzer;

const dashScanBtn    = $('dashScanBtn');    if (dashScanBtn)    dashScanBtn.onclick    = () => dashScanNetworks(true);
const dashConnectBtn = $('dashConnectBtn'); if (dashConnectBtn) dashConnectBtn.onclick = dashConnectWifi;

const setCustomSleepBtn = $('setCustomSleepBtn');
if (setCustomSleepBtn) {
  setCustomSleepBtn.onclick = () => {
    const m = Number($('customSleepInput').value);
    if (m >= 1) setSleepTimer(m);
    else toast('Enter a valid number of minutes', 'error');
  };
}

const resetWarningsBtn = $('resetWarningsBtn');
if (resetWarningsBtn) resetWarningsBtn.onclick = resetWarnings;

//===========================
// Web Bluetooth TV Remote
// Android TV must have BLE enabled.
// Uses HID-over-GATT or a generic write approach.
//===========================

// Well-known GATT service/characteristic UUIDs for Android TV remote
// These work on most Android TV / Google TV devices with BLE remote support.
const BT_SERVICE_UUID        = 0x1812; // HID Service
const BT_CHAR_REPORT_UUID    = 0x2a4d; // HID Report
const BT_SCAN_TIMEOUT_MS     = 10000;

async function connectBluetoothTV() {
  if (!navigator.bluetooth) {
    toast('Web Bluetooth not supported. Use Chrome/Edge.', 'error');
    return;
  }

  const btn = $('btConnectBtn');
  if (btn) { btn.innerText = 'Scanning...'; btn.disabled = true; }

  try {
    btDevice = await navigator.bluetooth.requestDevice({
      acceptAllDevices: true,
      optionalServices: [BT_SERVICE_UUID, 'generic_attribute', 'generic_access']
    });

    btDevice.addEventListener('gattserverdisconnected', onBluetoothDisconnected);

    btServer = await btDevice.gatt.connect();
    btConnected = true;

    updateBtUI(true, btDevice.name || 'TV');
    toast('Bluetooth connected: ' + (btDevice.name || 'Unknown device'), 'success');

  } catch (e) {
    if (e.name === 'NotFoundError') {
      toast('No device selected — cancelled.', 'info');
    } else {
      toast('Bluetooth error: ' + e.message, 'error');
    }
    updateBtUI(false);
  } finally {
    if (btn) { btn.innerText = 'Connect TV'; btn.disabled = false; }
  }
}

function onBluetoothDisconnected() {
  btConnected = false;
  btServer    = null;
  updateBtUI(false);
  toast('Bluetooth disconnected', 'info');
}

async function disconnectBluetoothTV() {
  if (btDevice && btDevice.gatt.connected) {
    btDevice.gatt.disconnect();
  }
  btConnected = false;
  btDevice    = null;
  btServer    = null;
  updateBtUI(false);
}

// Send BLE power toggle (Android TV HID consumer key: Power = 0x0030)
async function bluetoothTvPower(on) {
  if (!btConnected || !btServer) {
    toast('Bluetooth not connected', 'error');
    return;
  }

  const label = on ? 'Power ON' : 'Power OFF';
  try {
    const service = await btServer.getPrimaryService(BT_SERVICE_UUID);
    const chars   = await service.getCharacteristics(BT_CHAR_REPORT_UUID);

    if (!chars || chars.length === 0) {
      toast('HID characteristic not found — TV may not support this', 'error');
      return;
    }

    // HID Consumer Control: Power key (0x0030) — key down then key up
    const keyDown = new Uint8Array([0x02, 0x00, 0x30, 0x00]); // HID report: power key
    const keyUp   = new Uint8Array([0x02, 0x00, 0x00, 0x00]);

    // Write without response for lower latency
    const char = chars[0];
    await char.writeValueWithoutResponse(keyDown);
    await new Promise(r => setTimeout(r, 80)); // key hold
    await char.writeValueWithoutResponse(keyUp);

    toast('BLE: ' + label + ' sent!', 'success');

  } catch (e) {
    // Graceful fallback — many TVs need pairing first or use custom UUIDs
    toast('BLE command failed — ensure TV is paired: ' + e.message, 'error');
  }
}

function updateBtUI(connected, name) {
  const chip       = $('btChip');
  const chipText   = $('btChipText');
  const connectBtn = $('btConnectBtn');
  const onBtn      = $('btPowerOnBtn');
  const offBtn     = $('btPowerOffBtn');
  const discBtn    = $('btDisconnectBtn');
  const note       = $('btNote');

  if (chip)     chip.className = connected ? 'chip chip-online' : 'chip chip-offline';
  if (chipText) chipText.innerText = connected ? (name || 'Connected') : 'Disconnected';

  if (onBtn)   onBtn.disabled  = !connected;
  if (offBtn)  offBtn.disabled = !connected;

  if (connectBtn) {
    connectBtn.innerText = connected ? 'Connected ✓' : 'Connect TV';
    connectBtn.disabled  = connected;
    // Re-add the icon when disconnected
    if (!connected) {
      connectBtn.innerHTML = `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="width:16px;height:16px">
        <path stroke-linecap="round" stroke-linejoin="round" d="M13.19 8.688a4.5 4.5 0 011.242 7.244l-4.5 4.5a4.5 4.5 0 01-6.364-6.364l1.757-1.757m13.35-.622l1.757-1.757a4.5 4.5 0 00-6.364-6.364l-4.5 4.5a4.5 4.5 0 001.242 7.244"/>
      </svg> Connect TV`;
    }
  }

  if (discBtn) discBtn.classList.toggle('hidden', !connected);
  if (note)    note.classList.toggle('hidden',  connected);
}

)rawliteral";

#endif