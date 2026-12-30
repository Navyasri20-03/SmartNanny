#ifndef HTML_H
#define HTML_H

const char HTML_HEAD[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<meta name="description" content="Smart Nanny - AI-powered child TV safety monitor dashboard">
<title>Smart Nanny</title>
<link rel="icon" href="data:,">
)rawliteral";

const char HTML_BODY[] PROGMEM = R"rawliteral(
</head>
<body>

<!-- ================================ -->
<!-- LOADING SCREEN                   -->
<!-- ================================ -->

<div id="loadingPage" class="loading-page">
  <div class="loading-content">
    <div class="logo-spinner">
      <svg viewBox="0 0 60 60" fill="none" xmlns="http://www.w3.org/2000/svg">
        <circle cx="30" cy="30" r="26" stroke="rgba(129,140,248,0.2)" stroke-width="4"/>
        <path d="M30 4 A26 26 0 0 1 56 30" stroke="#818cf8" stroke-width="4" stroke-linecap="round"/>
        <circle cx="30" cy="30" r="10" fill="rgba(129,140,248,0.3)"/>
        <circle cx="30" cy="30" r="5" fill="#818cf8"/>
      </svg>
    </div>
    <h1 class="loading-title">Smart Nanny</h1>
    <p class="loading-sub">Connecting to device...</p>
    <div class="loading-dots">
      <span></span><span></span><span></span>
    </div>
  </div>
</div>

<!-- ================================ -->
<!-- SETUP PAGE                       -->
<!-- ================================ -->

<div id="setupPage" class="page hidden">
  <div class="setup-wrap">
    <div class="setup-card">
      <div class="setup-icon">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
          <path stroke-linecap="round" stroke-linejoin="round" d="M8.288 15.038a5.25 5.25 0 017.424 0M5.106 11.856c3.807-3.808 9.98-3.808 13.788 0M1.924 8.674c5.565-5.565 14.587-5.565 20.152 0M12.53 18.22l-.53.53-.53-.53a.75.75 0 011.06 0z"/>
        </svg>
      </div>
      <h1>Wi-Fi Setup</h1>
      <p class="setup-desc">Connect Smart Nanny to your home network to enable all features.</p>

      <div class="field-group">
        <label for="wifiList">Network</label>
        <div class="input-row">
          <select id="wifiList"><option value="">Scanning...</option></select>
          <button id="scanBtn" class="btn-icon" title="Scan">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path stroke-linecap="round" stroke-linejoin="round" d="M16.023 9.348h4.992v-.001M2.985 19.644v-4.992m0 0h4.992m-4.993 0l3.181 3.183a8.25 8.25 0 0013.803-3.7M4.031 9.865a8.25 8.25 0 0113.803-3.7l3.181 3.182m0-4.991v4.99"/>
            </svg>
          </button>
        </div>
      </div>

      <div class="field-group">
        <label for="wifiPassword">Password</label>
        <div class="input-pw-wrap">
          <input type="password" id="wifiPassword" placeholder="Wi-Fi Password" autocomplete="off">
          <button class="pw-toggle" onclick="togglePw('wifiPassword',this)" type="button">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M2.036 12.322a1.012 1.012 0 010-.639C3.423 7.51 7.36 4.5 12 4.5c4.638 0 8.573 3.007 9.963 7.178.07.207.07.431 0 .639C20.577 16.49 16.64 19.5 12 19.5c-4.638 0-8.573-3.007-9.963-7.178z"/><path stroke-linecap="round" stroke-linejoin="round" d="M15 12a3 3 0 11-6 0 3 3 0 016 0z"/></svg>
          </button>
        </div>
      </div>

      <div class="field-group">
        <label for="deviceName">Device Name</label>
        <input type="text" id="deviceName" value="Smart Nanny">
      </div>

      <button id="connectBtn" class="btn-primary">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M13.19 8.688a4.5 4.5 0 011.242 7.244l-4.5 4.5a4.5 4.5 0 01-6.364-6.364l1.757-1.757m13.35-.622l1.757-1.757a4.5 4.5 0 00-6.364-6.364l-4.5 4.5a4.5 4.5 0 001.242 7.244"/></svg>
        Connect
      </button>
      <button id="offlineBtn" class="btn-secondary">
        Continue Offline
      </button>
    </div>
  </div>
</div>

<!-- ================================ -->
<!-- DASHBOARD PAGE                   -->
<!-- ================================ -->

<div id="dashboardPage" class="page hidden">

  <!-- Header -->
  <header class="dash-header">
    <div class="header-brand">
      <div class="brand-dot" id="liveDot"></div>
      <h1>Smart Nanny</h1>
    </div>
    <div class="header-right">
      <span id="liveLocalTime" class="live-time">--:--:--</span>
      <div id="connectionChip" class="chip chip-offline">
        <span class="chip-dot"></span>
        <span id="chipText">Offline</span>
      </div>
    </div>
  </header>

  <!-- Main Content -->
  <main class="dash-main">

    <!-- ======================== -->
    <!-- LIVE STATUS              -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Live Status</h2>
        <div class="live-badge">
          <span class="pulse-dot"></span>
          LIVE
        </div>
      </div>

      <div class="status-grid">

        <!-- Distance Card -->
        <div class="stat-card stat-distance" id="distanceCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M7.5 21L3 16.5m0 0L7.5 12M3 16.5h13.5m0-13.5L21 7.5m0 0L16.5 12M21 7.5H7.5"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">Distance</div>
            <div class="stat-value" id="distance">-- cm</div>
            <div class="dist-bar-wrap">
              <div class="dist-bar" id="distBar"></div>
            </div>
          </div>
        </div>

        <!-- State Card -->
        <div class="stat-card" id="stateCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M9 12.75L11.25 15 15 9.75m-3-7.036A11.959 11.959 0 013.598 6 11.99 11.99 0 003 9.749c0 5.592 3.824 10.29 9 11.623 5.176-1.332 9-6.03 9-11.622 0-1.31-.21-2.571-.598-3.751h-.152c-3.196 0-6.1-1.248-8.25-3.285z"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">System State</div>
            <div class="stat-value" id="status">SAFE</div>
          </div>
        </div>

        <!-- TV Card -->
        <div class="stat-card" id="tvCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M6 20.25h12m-7.5-3v3m3-3v3m-10.125-3h17.25c.621 0 1.125-.504 1.125-1.125V4.875C21.375 4.254 20.871 3.75 20.25 3.75H3.75c-.621 0-1.125.504-1.125 1.125v11.25c0 .621.504 1.125 1.125 1.125z"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">Television</div>
            <div class="stat-value" id="tvStatus">ON</div>
            <div class="tv-actions">
              <button id="tvSyncBtn" class="btn-sm btn-ghost">Sync</button>
              <button id="tvToggleBtn" class="btn-sm btn-accent">Toggle</button>
            </div>
          </div>
        </div>

        <!-- Speaker Card -->
        <div class="stat-card" id="speakerCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M19.114 5.636a9 9 0 010 12.728M16.463 8.288a5.25 5.25 0 010 7.424M6.75 8.25l4.72-4.72a.75.75 0 011.28.53v15.88a.75.75 0 01-1.28.53l-4.72-4.72H4.51c-.88 0-1.704-.507-1.938-1.354A9.01 9.01 0 012.25 12c0-.83.112-1.633.322-2.396C2.806 8.756 3.63 8.25 4.51 8.25H6.75z"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">Speaker & Buzzer</div>
            <div class="stat-value" id="speakerStatus">--</div>
            <div style="margin-top:8px; display:flex; gap:8px; flex-wrap:wrap;">
              <button id="testSpeakerBtn" class="btn-sm btn-ghost">Test Sound</button>
              <button id="testBuzzerBtn" class="btn-sm btn-ghost">Test Buzzer</button>
            </div>
          </div>
        </div>

        <!-- Warning Integrity Card -->
        <div class="stat-card" id="warningCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M12 9v3.75m-9.303 3.376c-.866 1.5.217 3.374 1.948 3.374h14.71c1.73 0 2.813-1.874 1.948-3.374L13.949 3.378c-.866-1.5-3.032-1.5-3.898 0L2.697 16.126zM12 15.75h.007v.008H12v-.008z"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">Warnings</div>
            <div class="stat-value" id="warningDisplay">0 / 3</div>
            <div class="warn-bar-wrap">
              <div class="warn-bar" id="warnBar"></div>
            </div>
            <div id="tvLockedBanner" class="tv-locked-banner hidden">
              🔴 TV ENFORCED OFF
            </div>
            <button id="resetWarningsBtn" class="btn-sm btn-warn-reset hidden" style="margin-top:8px;">
              Reset Warnings
            </button>
          </div>
        </div>

        <!-- WiFi Card -->
        <div class="stat-card" id="wifiCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M8.288 15.038a5.25 5.25 0 017.424 0M5.106 11.856c3.807-3.808 9.98-3.808 13.788 0M1.924 8.674c5.565-5.565 14.587-5.565 20.152 0M12.53 18.22l-.53.53-.53-.53a.75.75 0 011.06 0z"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">Wi-Fi</div>
            <div class="stat-value" id="wifiStatus">--</div>
            <div class="signal-bars" id="signalBars">
              <span></span><span></span><span></span><span></span>
            </div>
          </div>
        </div>

        <!-- Uptime Card -->
        <div class="stat-card" id="uptimeCard">
          <div class="stat-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M12 6v6h4.5m4.5 0a9 9 0 11-18 0 9 9 0 0118 0z"/>
            </svg>
          </div>
          <div class="stat-body">
            <div class="stat-label">Uptime</div>
            <div class="stat-value" id="uptime">00:00:00</div>
          </div>
        </div>

      </div>
    </section>

    <!-- ======================== -->
    <!-- BLUETOOTH TV REMOTE      -->
    <!-- ======================== -->

    <section class="dash-section" id="btSection">
      <div class="section-header">
        <h2>Bluetooth TV Remote</h2>
        <div id="btChip" class="chip chip-offline">
          <span class="chip-dot"></span>
          <span id="btChipText">Disconnected</span>
        </div>
      </div>
      <div class="card bt-card">
        <div class="bt-info">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" style="width:36px;height:36px;flex-shrink:0">
            <path stroke-linecap="round" stroke-linejoin="round" d="M8.288 15.038a5.25 5.25 0 017.424 0M5.106 11.856c3.807-3.808 9.98-3.808 13.788 0M1.924 8.674c5.565-5.565 14.587-5.565 20.152 0M12.53 18.22l-.53.53-.53-.53a.75.75 0 011.06 0z"/>
          </svg>
          <div>
            <div class="bt-title">Android TV Control via BLE</div>
            <div class="bt-sub">Requires Chrome/Edge. TV must have Bluetooth enabled.</div>
          </div>
        </div>
        <div class="bt-actions">
          <button id="btConnectBtn" class="btn-primary bt-connect-btn" onclick="connectBluetoothTV()">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="width:16px;height:16px">
              <path stroke-linecap="round" stroke-linejoin="round" d="M13.19 8.688a4.5 4.5 0 011.242 7.244l-4.5 4.5a4.5 4.5 0 01-6.364-6.364l1.757-1.757m13.35-.622l1.757-1.757a4.5 4.5 0 00-6.364-6.364l-4.5 4.5a4.5 4.5 0 001.242 7.244"/>
            </svg>
            Connect TV
          </button>
          <button id="btPowerOnBtn"  class="btn-sm btn-accent bt-pwr-btn" disabled onclick="bluetoothTvPower(true)">
            ⏏ ON
          </button>
          <button id="btPowerOffBtn" class="btn-sm btn-danger-sm bt-pwr-btn" disabled onclick="bluetoothTvPower(false)">
            ⏏ OFF
          </button>
          <button id="btDisconnectBtn" class="btn-sm btn-ghost bt-pwr-btn hidden" onclick="disconnectBluetoothTV()">
            Disconnect
          </button>
        </div>
        <div id="btNote" class="bt-note">
          🔒 <b>HTTPS is active.</b> First visit: browser shows "Not private" → click <b>Advanced → Proceed</b>. After that, Bluetooth works automatically here.
        </div>
      </div>
    </section>

    <!-- ======================== -->
    <!-- IR & SPEAKER TEST        -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Device Test</h2>
      </div>
      <div class="test-row">
        <div class="test-card">
          <div class="test-icon ir-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M9.813 15.904L9 18.75l-.813-2.846a4.5 4.5 0 00-3.09-3.09L2.25 12l2.846-.813a4.5 4.5 0 003.09-3.09L9 5.25l.813 2.846a4.5 4.5 0 003.09 3.09L15.75 12l-2.846.813a4.5 4.5 0 00-3.09 3.09z"/>
            </svg>
          </div>
          <div>
            <div class="test-label">IR Blaster</div>
            <div class="test-sub">Fire a TV power signal</div>
          </div>
          <button id="testIrBtn" class="btn-sm btn-purple">Test IR</button>
        </div>
        <div class="test-card">
          <div class="test-icon spk-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5">
              <path stroke-linecap="round" stroke-linejoin="round" d="M19.114 5.636a9 9 0 010 12.728M16.463 8.288a5.25 5.25 0 010 7.424M6.75 8.25l4.72-4.72a.75.75 0 011.28.53v15.88a.75.75 0 01-1.28.53l-4.72-4.72H4.51c-.88 0-1.704-.507-1.938-1.354A9.01 9.01 0 012.25 12c0-.83.112-1.633.322-2.396C2.806 8.756 3.63 8.25 4.51 8.25H6.75z"/>
            </svg>
          </div>
          <div>
            <div class="test-label">DFPlayer Speaker</div>
            <div class="test-sub">Play 0001.mp3 from SD card</div>
          </div>
          <button id="testSpeakerBtn2" class="btn-sm btn-purple">Test Audio</button>
        </div>
      </div>
    </section>

    <!-- ======================== -->
    <!-- TV SLEEP TIMER           -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Sleep Timer</h2>
        <span id="sleepTimerStatus" class="badge badge-off">Off</span>
      </div>
      <div class="card">
        <div class="sleep-input-group">
          <input type="number" id="customSleepInput" placeholder="Minutes (e.g. 30)" min="1" max="480">
          <div class="sleep-btn-row">
            <button id="setCustomSleepBtn" class="btn-sleep-set">Set Timer</button>
            <button onclick="setSleepTimer(0)" class="btn-sleep-cancel">Cancel Timer</button>
          </div>
        </div>
      </div>
    </section>

    <!-- ======================== -->
    <!-- STATISTICS               -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Statistics</h2>
      </div>
      <div class="stats-grid">
        <div class="stats-card">
          <div class="stats-num" id="warningCount">0</div>
          <div class="stats-lbl">⚠️ Warnings</div>
        </div>
        <div class="stats-card">
          <div class="stats-num" id="tvOffCount">0</div>
          <div class="stats-lbl">📺 TV Shutdowns</div>
        </div>
        <div class="stats-card">
          <div class="stats-num" id="protectionTime">00:00:00</div>
          <div class="stats-lbl">🛡️ Protected</div>
        </div>
        <div class="stats-card">
          <div class="stats-num" id="maxDistance">0 cm</div>
          <div class="stats-lbl">📏 Max Distance</div>
        </div>
      </div>
    </section>

    <!-- ======================== -->
    <!-- SETTINGS                 -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Settings</h2>
      </div>
      <div class="card settings-card">

        <div class="field-group">
          <label for="distanceSlider">Detection Distance — <span id="distanceValue">200 cm</span></label>
          <input type="range" id="distanceSlider" min="20" max="500" value="200">
        </div>

        <div class="field-group">
          <label for="warningTime">Warning Timer (seconds)</label>
          <input type="number" id="warningTime" min="5" max="120" value="10">
        </div>

        <div class="field-group">
          <label for="volumeSlider">Speaker Volume — <span id="volumeValue">30</span></label>
          <input type="range" id="volumeSlider" min="0" max="30" value="30">
        </div>

        <div class="field-group">
          <label for="irRepeat">IR Repeat Count</label>
          <input type="number" id="irRepeat" min="1" max="10" value="5">
        </div>

        <div class="field-group">
          <label for="tvMode">TV Control Mode</label>
          <select id="tvMode">
            <option value="0">IR Only</option>
            <option value="1">Wi-Fi Only</option>
            <option value="2">Hybrid (IR + Wi-Fi)</option>
          </select>
        </div>

        <div class="switch-row field-group">
          <label for="autoTV">Auto TV ON when child leaves</label>
          <label class="toggle">
            <input type="checkbox" id="autoTV">
            <span class="toggle-slider"></span>
          </label>
        </div>

        <div class="field-group">
          <label for="tvMac">TV MAC Address (Wake-on-LAN)</label>
          <input type="text" id="tvMac" placeholder="00:11:22:33:44:55">
        </div>

        <div class="field-group">
          <label for="haWebhook">Home Assistant Webhook (Turn Off)</label>
          <input type="text" id="haWebhook" placeholder="http://192.168.1.X:8123/api/webhook/...">
        </div>

        <button id="saveSettings" class="btn-primary">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M17.593 3.322c1.1.128 1.907 1.077 1.907 2.185V21L12 17.25 4.5 21V5.507c0-1.108.806-2.057 1.907-2.185a48.507 48.507 0 0111.186 0z"/></svg>
          Save Settings
        </button>

      </div>
    </section>

    <!-- ======================== -->
    <!-- BEDTIME SCHEDULE         -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Bedtime Schedule</h2>
      </div>
      <div class="card" id="bedtimeCard">

        <div class="switch-row field-group">
          <label for="bedtimeEnabled">Enable Bedtime Mode</label>
          <label class="toggle">
            <input type="checkbox" id="bedtimeEnabled">
            <span class="toggle-slider"></span>
          </label>
        </div>

        <div class="bedtime-grid">
          <div class="field-group">
            <label for="bedtimeOff">🌙 Sleep (TV OFF)</label>
            <input type="time" id="bedtimeOff">
          </div>
          <div class="field-group">
            <label for="bedtimeOn">☀️ Wake (TV ON)</label>
            <input type="time" id="bedtimeOn">
          </div>
        </div>

        <div class="field-group">
          <label for="timeZoneOffset">Timezone Offset (e.g. 5.5 for IST)</label>
          <input type="number" id="timeZoneOffset" step="0.5" min="-12" max="14">
        </div>

        <div id="bedtimeWarning" class="warning-banner hidden">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M12 9v3.75m-9.303 3.376c-.866 1.5.217 3.374 1.948 3.374h14.71c1.73 0 2.813-1.874 1.948-3.374L13.949 3.378c-.866-1.5-3.032-1.5-3.898 0L2.697 16.126zM12 15.75h.007v.008H12v-.008z"/></svg>
          Bedtime scheduling requires Wi-Fi for NTP time sync.
        </div>

      </div>
    </section>

    <!-- ======================== -->
    <!-- LOGS                     -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>Event Log</h2>
        <button onclick="clearLogView()" class="btn-sm btn-ghost">Clear View</button>
      </div>
      <details class="log-details">
        <summary>Show Debug Logs</summary>
        <div class="card" style="margin-top:10px;">
          <textarea id="logs" readonly></textarea>
        </div>
      </details>
    </section>

    <!-- ======================== -->
    <!-- SYSTEM & NETWORK         -->
    <!-- ======================== -->

    <section class="dash-section">
      <div class="section-header">
        <h2>System &amp; Network</h2>
      </div>

      <!-- Dashboard Wi-Fi Manager -->
      <div class="card" style="margin-bottom:16px;">
        <h3 class="card-title">Change Wi-Fi Network</h3>
        <div class="input-row" style="margin-bottom:10px;">
          <select id="dashWifiList" style="flex:1;"><option value="">Scanning...</option></select>
          <button id="dashScanBtn" class="btn-icon" title="Scan">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M16.023 9.348h4.992v-.001M2.985 19.644v-4.992m0 0h4.992m-4.993 0l3.181 3.183a8.25 8.25 0 0013.803-3.7M4.031 9.865a8.25 8.25 0 0113.803-3.7l3.181 3.182m0-4.991v4.99"/></svg>
          </button>
        </div>
        <div class="input-pw-wrap" style="margin-bottom:10px;">
          <input type="password" id="dashWifiPassword" placeholder="Password">
          <button class="pw-toggle" onclick="togglePw('dashWifiPassword',this)" type="button">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M2.036 12.322a1.012 1.012 0 010-.639C3.423 7.51 7.36 4.5 12 4.5c4.638 0 8.573 3.007 9.963 7.178.07.207.07.431 0 .639C20.577 16.49 16.64 19.5 12 19.5c-4.638 0-8.573-3.007-9.963-7.178z"/><path stroke-linecap="round" stroke-linejoin="round" d="M15 12a3 3 0 11-6 0 3 3 0 016 0z"/></svg>
          </button>
        </div>
        <button id="dashConnectBtn" class="btn-primary">Connect to Network</button>
      </div>

      <div class="sys-grid">
        <button id="restartBtn" class="btn-sys btn-warn">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M16.023 9.348h4.992v-.001M2.985 19.644v-4.992m0 0h4.992m-4.993 0l3.181 3.183a8.25 8.25 0 0013.803-3.7M4.031 9.865a8.25 8.25 0 0113.803-3.7l3.181 3.182m0-4.991v4.99"/></svg>
          Restart ESP32
        </button>
        <button id="disconnectBtn" class="btn-sys btn-ghost">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M13.181 8.68a4.503 4.503 0 011.903 6.405m-9.768-3.37A4.502 4.502 0 016.5 6.5m8.5 2l-1.5 1.5M5 5l14 14m-6-9.5L11 11"/></svg>
          Forget Wi-Fi
        </button>
        <button id="factoryResetBtn" class="btn-sys btn-danger">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path stroke-linecap="round" stroke-linejoin="round" d="M12 9v3.75m-9.303 3.376c-.866 1.5.217 3.374 1.948 3.374h14.71c1.73 0 2.813-1.874 1.948-3.374L13.949 3.378c-.866-1.5-3.032-1.5-3.898 0L2.697 16.126zM12 15.75h.007v.008H12v-.008z"/></svg>
          Factory Reset
        </button>
      </div>
    </section>

  </main>

  <footer class="dash-footer">
    Smart Nanny v2.2 &nbsp;·&nbsp; ESP32 &nbsp;·&nbsp; <span id="footerIP">--</span>
  </footer>

</div>

<!-- ================================ -->
<!-- NO-PASSWORD CONFIRMATION MODAL   -->
<!-- ================================ -->

<div id="noPwModal" class="modal-overlay hidden" role="dialog" aria-modal="true" aria-labelledby="noPwModalTitle">
  <div class="modal-card">
    <div class="modal-icon">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8">
        <path stroke-linecap="round" stroke-linejoin="round" d="M12 9v3.75m-9.303 3.376c-.866 1.5.217 3.374 1.948 3.374h14.71c1.73 0 2.813-1.874 1.948-3.374L13.949 3.378c-.866-1.5-3.032-1.5-3.898 0L2.697 16.126zM12 15.75h.007v.008H12v-.008z"/>
      </svg>
    </div>
    <h2 id="noPwModalTitle">No Password Entered</h2>
    <p id="noPwModalMsg" class="modal-desc"></p>
    <div class="modal-actions">
      <button id="noPwCancelBtn" type="button" class="btn-secondary">Enter Password</button>
      <button id="noPwConfirmBtn" type="button" class="btn-primary">Connect Anyway</button>
    </div>
  </div>
</div>
)rawliteral";

const char HTML_TAIL[] PROGMEM = R"rawliteral(
</body>
</html>
)rawliteral";

#endif