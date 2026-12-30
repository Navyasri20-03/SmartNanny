#ifndef STYLE_H
#define STYLE_H

const char STYLE_PAGE[] PROGMEM = R"rawliteral(

/* =============================================
   SMART NANNY — Premium Dark UI
   ============================================= */

*, *::before, *::after {
  margin: 0; padding: 0;
  box-sizing: border-box;
}

:root {
  --bg:        #080c14;
  --bg2:       #0d1220;
  --surface:   rgba(15, 22, 40, 0.75);
  --surface2:  rgba(20, 30, 55, 0.6);
  --border:    rgba(255,255,255,0.08);
  --border-hi: rgba(129,140,248,0.4);

  --indigo:    #818cf8;
  --purple:    #a78bfa;
  --pink:      #f472b6;
  --green:     #34d399;
  --amber:     #fbbf24;
  --red:       #f87171;
  --slate:     #94a3b8;
  --text:      #e2e8f0;
  --text-dim:  #64748b;

  --r-card:    18px;
  --r-input:   12px;
  --r-btn:     12px;

  --shadow: 0 4px 32px rgba(0,0,0,0.35);
  --glow:   0 0 20px rgba(129,140,248,0.25);
}

html { scroll-behavior: smooth; }

body {
  font-family: 'Inter', 'Segoe UI', system-ui, -apple-system, sans-serif;
  background: var(--bg);
  background-image:
    radial-gradient(ellipse 80% 60% at 10% 0%,   rgba(99,102,241,0.18) 0%, transparent 70%),
    radial-gradient(ellipse 60% 50% at 90% 100%, rgba(168,85,247,0.15) 0%, transparent 70%),
    radial-gradient(ellipse 50% 40% at 50% 50%,  rgba(15,22,40,0.8) 0%, transparent 100%);
  background-attachment: fixed;
  color: var(--text);
  min-height: 100vh;
  -webkit-font-smoothing: antialiased;
}

/* =============================================
   SCROLLBAR
   ============================================= */

::-webkit-scrollbar { width: 6px; }
::-webkit-scrollbar-track { background: transparent; }
::-webkit-scrollbar-thumb { background: #2d3a55; border-radius: 99px; }
::-webkit-scrollbar-thumb:hover { background: #3d4f70; }

/* =============================================
   LOADING SCREEN
   ============================================= */

.loading-page {
  position: fixed; inset: 0;
  display: flex; align-items: center; justify-content: center;
  background: var(--bg);
  z-index: 9999;
}

.loading-content {
  display: flex; flex-direction: column;
  align-items: center; gap: 16px;
  text-align: center;
}

.logo-spinner {
  width: 72px; height: 72px;
  animation: spin 1.4s linear infinite;
  filter: drop-shadow(0 0 12px rgba(129,140,248,0.5));
}

@keyframes spin { to { transform: rotate(360deg); } }

.loading-title {
  font-size: 2rem; font-weight: 800;
  background: linear-gradient(135deg, var(--indigo), var(--purple), var(--pink));
  -webkit-background-clip: text; -webkit-text-fill-color: transparent;
  background-clip: text;
}

.loading-sub {
  color: var(--slate); font-size: 0.9rem;
}

.loading-dots {
  display: flex; gap: 6px;
}
.loading-dots span {
  width: 8px; height: 8px; border-radius: 50%;
  background: var(--indigo);
  animation: dotPulse 1.2s ease-in-out infinite;
}
.loading-dots span:nth-child(2) { animation-delay: 0.2s; }
.loading-dots span:nth-child(3) { animation-delay: 0.4s; }
@keyframes dotPulse {
  0%, 100% { opacity: 0.2; transform: scale(0.8); }
  50% { opacity: 1; transform: scale(1.2); }
}

/* =============================================
   SETUP PAGE
   ============================================= */

.page { min-height: 100vh; }
.hidden { display: none !important; }

.setup-wrap {
  min-height: 100vh;
  display: flex; align-items: center; justify-content: center;
  padding: 20px;
}

.setup-card {
  background: var(--surface);
  backdrop-filter: blur(20px); -webkit-backdrop-filter: blur(20px);
  border: 1px solid var(--border);
  border-radius: 24px;
  padding: 40px 36px;
  width: 100%; max-width: 440px;
  box-shadow: var(--shadow), var(--glow);
}

.setup-icon {
  width: 56px; height: 56px;
  background: linear-gradient(135deg, rgba(129,140,248,0.2), rgba(167,139,250,0.2));
  border: 1px solid var(--border-hi);
  border-radius: 16px;
  display: flex; align-items: center; justify-content: center;
  margin-bottom: 20px;
  color: var(--indigo);
}
.setup-icon svg { width: 28px; height: 28px; }

.setup-card h1 {
  font-size: 1.75rem; font-weight: 800;
  background: linear-gradient(to right, var(--indigo), var(--purple));
  -webkit-background-clip: text; -webkit-text-fill-color: transparent;
  background-clip: text;
  margin-bottom: 8px;
}

.setup-desc {
  color: var(--slate); font-size: 0.9rem; margin-bottom: 28px; line-height: 1.5;
}

/* =============================================
   HEADER
   ============================================= */

.dash-header {
  position: sticky; top: 0; z-index: 100;
  background: rgba(8,12,20,0.85);
  backdrop-filter: blur(20px); -webkit-backdrop-filter: blur(20px);
  border-bottom: 1px solid var(--border);
  padding: 14px 20px;
  display: flex; justify-content: space-between; align-items: center;
}

.header-brand {
  display: flex; align-items: center; gap: 10px;
}

.brand-dot {
  width: 10px; height: 10px; border-radius: 50%;
  background: var(--green);
  box-shadow: 0 0 10px var(--green);
  animation: brandPulse 2s ease-in-out infinite;
}
@keyframes brandPulse {
  0%, 100% { box-shadow: 0 0 6px var(--green); }
  50% { box-shadow: 0 0 16px var(--green), 0 0 30px rgba(52,211,153,0.3); }
}

.dash-header h1 {
  font-size: 1.3rem; font-weight: 800;
  background: linear-gradient(135deg, var(--indigo) 0%, var(--purple) 60%, var(--pink) 100%);
  -webkit-background-clip: text; -webkit-text-fill-color: transparent;
  background-clip: text;
}

.header-right {
  display: flex; align-items: center; gap: 12px;
}

.live-time {
  font-size: 0.85rem; font-weight: 600;
  color: var(--slate); font-variant-numeric: tabular-nums;
  letter-spacing: 0.05em;
}

/* Chip */
.chip {
  display: flex; align-items: center; gap: 6px;
  padding: 6px 12px; border-radius: 99px;
  font-size: 0.78rem; font-weight: 600;
  border: 1px solid transparent;
  transition: all 0.3s;
}
.chip-dot {
  width: 7px; height: 7px; border-radius: 50%;
}
.chip-online {
  background: rgba(52,211,153,0.15);
  border-color: rgba(52,211,153,0.35);
  color: var(--green);
}
.chip-online .chip-dot { background: var(--green); box-shadow: 0 0 6px var(--green); }
.chip-offline {
  background: rgba(248,113,113,0.12);
  border-color: rgba(248,113,113,0.3);
  color: var(--red);
}
.chip-offline .chip-dot { background: var(--red); }

/* =============================================
   MAIN & SECTION
   ============================================= */

.dash-main {
  max-width: 960px;
  margin: 0 auto;
  padding: 24px 16px 40px;
  display: flex; flex-direction: column; gap: 32px;
}

.dash-section {}

.section-header {
  display: flex; justify-content: space-between; align-items: center;
  margin-bottom: 16px;
}
.section-header h2 {
  font-size: 1.1rem; font-weight: 700; color: var(--text);
}

.live-badge {
  display: flex; align-items: center; gap: 6px;
  font-size: 0.68rem; font-weight: 700; letter-spacing: 0.1em;
  color: var(--green);
  background: rgba(52,211,153,0.1);
  border: 1px solid rgba(52,211,153,0.25);
  padding: 4px 10px; border-radius: 99px;
}
.pulse-dot {
  width: 6px; height: 6px; border-radius: 50%;
  background: var(--green);
  animation: pulseDot 1.5s ease-in-out infinite;
}
@keyframes pulseDot {
  0%, 100% { opacity: 1; }
  50% { opacity: 0.3; }
}

/* =============================================
   STATUS GRID — STAT CARDS
   ============================================= */

.status-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
  gap: 14px;
}

.stat-card {
  background: var(--surface);
  backdrop-filter: blur(16px); -webkit-backdrop-filter: blur(16px);
  border: 1px solid var(--border);
  border-radius: var(--r-card);
  padding: 18px;
  display: flex; gap: 14px; align-items: flex-start;
  box-shadow: var(--shadow);
  transition: transform 0.25s ease, border-color 0.25s ease, box-shadow 0.25s ease;
}
.stat-card:hover {
  transform: translateY(-3px);
  border-color: var(--border-hi);
  box-shadow: var(--shadow), var(--glow);
}

.stat-icon {
  width: 40px; height: 40px; min-width: 40px;
  border-radius: 12px;
  background: linear-gradient(135deg, rgba(129,140,248,0.15), rgba(167,139,250,0.15));
  border: 1px solid rgba(129,140,248,0.2);
  display: flex; align-items: center; justify-content: center;
  color: var(--indigo);
}
.stat-icon svg { width: 20px; height: 20px; }

.stat-body { flex: 1; min-width: 0; }

.stat-label {
  font-size: 0.72rem; font-weight: 600;
  color: var(--slate); text-transform: uppercase; letter-spacing: 0.07em;
  margin-bottom: 4px;
}

.stat-value {
  font-size: 1.5rem; font-weight: 800;
  color: var(--indigo);
  line-height: 1.1;
  word-break: break-all;
}

/* Distance bar */
.dist-bar-wrap {
  height: 4px; border-radius: 99px;
  background: rgba(255,255,255,0.07);
  margin-top: 10px; overflow: hidden;
}
.dist-bar {
  height: 100%; border-radius: 99px; width: 0%;
  background: linear-gradient(to right, var(--green), var(--amber), var(--red));
  transition: width 0.4s ease;
}

/* TV action buttons inside card */
.tv-actions {
  display: flex; gap: 6px; margin-top: 10px;
}

/* Signal bars */
.signal-bars {
  display: flex; align-items: flex-end; gap: 3px; height: 16px; margin-top: 8px;
}
.signal-bars span {
  width: 5px; border-radius: 2px;
  background: rgba(255,255,255,0.12);
  transition: background 0.3s;
}
.signal-bars span:nth-child(1) { height: 4px; }
.signal-bars span:nth-child(2) { height: 7px; }
.signal-bars span:nth-child(3) { height: 11px; }
.signal-bars span:nth-child(4) { height: 16px; }
.signal-bars span.active { background: var(--green); }

/* =============================================
   STATE COLORS
   ============================================= */

.state-safe    { color: var(--green) !important; }
.state-warning { color: var(--amber) !important; }
.state-danger  { color: var(--red)   !important; }
.state-wait    { color: var(--purple)!important; }

/* =============================================
   TEST CARDS
   ============================================= */

.test-row {
  display: grid; grid-template-columns: 1fr 1fr; gap: 14px;
}

.test-card {
  background: var(--surface);
  backdrop-filter: blur(16px); -webkit-backdrop-filter: blur(16px);
  border: 1px solid var(--border);
  border-radius: var(--r-card);
  padding: 16px 18px;
  display: flex; align-items: center; gap: 12px;
  transition: border-color 0.25s;
}
.test-card:hover { border-color: var(--border-hi); }

.test-icon {
  width: 40px; height: 40px; min-width: 40px;
  border-radius: 12px;
  display: flex; align-items: center; justify-content: center;
}
.test-icon svg { width: 20px; height: 20px; }

.ir-icon {
  background: rgba(251,191,36,0.1);
  border: 1px solid rgba(251,191,36,0.25);
  color: var(--amber);
}
.spk-icon {
  background: rgba(52,211,153,0.1);
  border: 1px solid rgba(52,211,153,0.25);
  color: var(--green);
}

.test-label { font-size: 0.88rem; font-weight: 700; color: var(--text); }
.test-sub   { font-size: 0.75rem; color: var(--slate); margin-top: 2px; }

/* =============================================
   SLEEP TIMER
   ============================================= */

.sleep-input-group {
  display: flex;
  gap: 12px;
  align-items: stretch;
}

.sleep-input-group input {
  flex: 1;
  min-width: 0;
}

.sleep-btn-row {
  display: flex;
  flex-direction: column;
  gap: 8px;
  flex-shrink: 0;
}

.btn-sleep-set {
  padding: 10px 20px;
  background: linear-gradient(135deg, #6366f1 0%, #8b5cf6 100%);
  color: white;
  border-radius: var(--r-btn);
  font-size: 0.88rem;
  font-weight: 700;
  box-shadow: 0 3px 14px rgba(99,102,241,0.35);
  white-space: nowrap;
  flex: 1;
}
.btn-sleep-set:hover { filter: brightness(1.12); box-shadow: 0 4px 20px rgba(99,102,241,0.5); }

.btn-sleep-cancel {
  padding: 10px 20px;
  background: rgba(248,113,113,0.1);
  border: 1px solid rgba(248,113,113,0.3);
  color: var(--red);
  border-radius: var(--r-btn);
  font-size: 0.88rem;
  font-weight: 600;
  white-space: nowrap;
  flex: 1;
}
.btn-sleep-cancel:hover { background: rgba(248,113,113,0.2); border-color: rgba(248,113,113,0.5); }

/* =============================================
   STATS GRID
   ============================================= */

.stats-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(160px, 1fr));
  gap: 14px;
}

.stats-card {
  background: var(--surface);
  backdrop-filter: blur(16px); -webkit-backdrop-filter: blur(16px);
  border: 1px solid var(--border);
  border-radius: var(--r-card);
  padding: 20px;
  text-align: center;
  transition: transform 0.25s, border-color 0.25s;
}
.stats-card:hover {
  transform: translateY(-3px);
  border-color: var(--border-hi);
}

.stats-num {
  font-size: 1.9rem; font-weight: 800;
  color: var(--indigo); margin-bottom: 6px;
  font-variant-numeric: tabular-nums;
}
.stats-lbl {
  font-size: 0.8rem; color: var(--slate); font-weight: 500;
}

/* =============================================
   BADGES
   ============================================= */

.badge {
  font-size: 0.75rem; font-weight: 700;
  padding: 4px 10px; border-radius: 99px;
  border: 1px solid;
}
.badge-off {
  background: rgba(100,116,139,0.15);
  border-color: rgba(100,116,139,0.3);
  color: var(--slate);
}
.badge-active {
  background: rgba(251,191,36,0.15);
  border-color: rgba(251,191,36,0.35);
  color: var(--amber);
}

/* =============================================
   CARD
   ============================================= */

.card {
  background: var(--surface);
  backdrop-filter: blur(16px); -webkit-backdrop-filter: blur(16px);
  border: 1px solid var(--border);
  border-radius: var(--r-card);
  padding: 22px;
  box-shadow: var(--shadow);
}

.card-title {
  font-size: 0.95rem; font-weight: 700; color: var(--text);
  margin-bottom: 14px;
}

.settings-card { display: flex; flex-direction: column; gap: 0; }

/* =============================================
   BEDTIME GRID
   ============================================= */

.bedtime-grid {
  display: grid; grid-template-columns: 1fr 1fr; gap: 14px;
}

/* =============================================
   SYSTEM GRID
   ============================================= */

.sys-grid {
  display: grid; grid-template-columns: repeat(3, 1fr); gap: 12px;
}

/* =============================================
   WARNING BANNER
   ============================================= */

.warning-banner {
  display: flex; align-items: center; gap: 8px;
  background: rgba(248,113,113,0.1);
  border: 1px solid rgba(248,113,113,0.25);
  border-radius: 10px;
  padding: 12px 14px;
  font-size: 0.85rem; color: var(--red);
  margin-top: 14px;
}
.warning-banner svg { width: 18px; height: 18px; flex-shrink: 0; }

/* =============================================
   FORMS
   ============================================= */

.field-group { margin-top: 18px; }
.field-group:first-child { margin-top: 0; }

label {
  display: block;
  font-size: 0.8rem; font-weight: 600;
  color: var(--slate); text-transform: uppercase;
  letter-spacing: 0.06em;
  margin-bottom: 8px;
}

input[type=text],
input[type=password],
input[type=number],
input[type=time],
select,
textarea {
  width: 100%; padding: 11px 14px;
  background: rgba(8,12,20,0.6);
  color: var(--text);
  border: 1px solid var(--border);
  border-radius: var(--r-input);
  outline: none; font-size: 0.9rem;
  font-family: inherit;
  transition: border-color 0.25s, box-shadow 0.25s;
  appearance: none; -webkit-appearance: none;
}

select {
  background-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' fill='none' viewBox='0 0 24 24' stroke='%2394a3b8' stroke-width='2'%3E%3Cpath stroke-linecap='round' stroke-linejoin='round' d='M19 9l-7 7-7-7'/%3E%3C/svg%3E");
  background-repeat: no-repeat;
  background-position: right 12px center;
  background-size: 16px;
  padding-right: 36px;
}

input:focus, select:focus, textarea:focus {
  border-color: var(--indigo);
  box-shadow: 0 0 0 3px rgba(129,140,248,0.15);
}

input[type=range] {
  width: 100%; margin-top: 6px;
  accent-color: var(--indigo);
  height: 4px; cursor: pointer;
}

textarea {
  height: 200px; resize: none;
  font-family: 'JetBrains Mono', 'Fira Code', monospace;
  font-size: 0.8rem; line-height: 1.6;
}

/* Input row (select + icon btn side by side) */
.input-row {
  display: flex; gap: 8px; align-items: center;
}
.input-row select { flex: 1; }

/* Password wrap */
.input-pw-wrap {
  position: relative;
}
.input-pw-wrap input { padding-right: 44px; }
.pw-toggle {
  position: absolute; right: 10px; top: 50%; transform: translateY(-50%);
  background: none; border: none; cursor: pointer;
  color: var(--slate); padding: 4px; width: auto; margin: 0;
  display: flex; align-items: center;
}
.pw-toggle:hover { color: var(--text); }
.pw-toggle svg { width: 18px; height: 18px; }

/* Toggle switch */
.toggle { position: relative; display: inline-block; width: 46px; height: 26px; flex-shrink: 0; }
.toggle input { opacity: 0; width: 0; height: 0; }
.toggle-slider {
  position: absolute; inset: 0;
  background: rgba(255,255,255,0.08); border: 1px solid var(--border);
  border-radius: 99px; cursor: pointer;
  transition: background 0.25s, border-color 0.25s;
}
.toggle-slider::before {
  content: "";
  position: absolute; height: 18px; width: 18px;
  left: 3px; top: 3px;
  background: var(--slate); border-radius: 50%;
  transition: transform 0.25s, background 0.25s;
}
.toggle input:checked + .toggle-slider {
  background: rgba(129,140,248,0.25);
  border-color: var(--indigo);
}
.toggle input:checked + .toggle-slider::before {
  transform: translateX(20px);
  background: var(--indigo);
  box-shadow: 0 0 10px rgba(129,140,248,0.5);
}

/* Switch row */
.switch-row {
  display: flex; justify-content: space-between; align-items: center;
}
.switch-row label:first-child { margin: 0; text-transform: none; font-size: 0.9rem; color: var(--text); }

/* =============================================
   BUTTONS
   ============================================= */

button {
  cursor: pointer; border: none; font-family: inherit;
  font-weight: 600; transition: all 0.2s ease;
}
button:active { transform: scale(0.96); }

.btn-primary {
  width: 100%; padding: 13px 20px;
  background: linear-gradient(135deg, #6366f1 0%, #8b5cf6 100%);
  color: white; border-radius: var(--r-btn); font-size: 0.95rem;
  box-shadow: 0 4px 18px rgba(99,102,241,0.35);
  display: flex; align-items: center; justify-content: center; gap: 8px;
  margin-top: 18px;
}
.btn-primary svg { width: 18px; height: 18px; }
.btn-primary:hover { filter: brightness(1.12); box-shadow: 0 6px 24px rgba(99,102,241,0.5); }

.btn-secondary {
  width: 100%; padding: 12px 20px;
  background: var(--surface2); border: 1px solid var(--border);
  color: var(--slate); border-radius: var(--r-btn); font-size: 0.9rem;
  margin-top: 10px;
}
.btn-secondary:hover { border-color: var(--border-hi); color: var(--text); }

.btn-danger {
  padding: 11px 16px;
  background: rgba(248,113,113,0.15);
  border: 1px solid rgba(248,113,113,0.3);
  color: var(--red); border-radius: var(--r-btn); font-size: 0.85rem;
}
.btn-danger:hover { background: rgba(248,113,113,0.25); }

.btn-sm {
  padding: 7px 14px;
  border-radius: 8px; font-size: 0.8rem;
  line-height: 1;
}
.btn-ghost {
  background: rgba(255,255,255,0.06);
  border: 1px solid var(--border);
  color: var(--slate);
}
.btn-ghost:hover { background: rgba(255,255,255,0.1); color: var(--text); }

.btn-accent {
  background: rgba(129,140,248,0.15);
  border: 1px solid rgba(129,140,248,0.3);
  color: var(--indigo);
}
.btn-accent:hover { background: rgba(129,140,248,0.25); }

.btn-purple {
  background: linear-gradient(135deg, rgba(99,102,241,0.8), rgba(139,92,246,0.8));
  color: white;
  box-shadow: 0 2px 12px rgba(99,102,241,0.3);
  margin-left: auto; flex-shrink: 0;
}
.btn-purple:hover { filter: brightness(1.12); }

.btn-icon {
  width: 42px; height: 42px; min-width: 42px;
  display: flex; align-items: center; justify-content: center;
  background: var(--surface2); border: 1px solid var(--border);
  border-radius: var(--r-input); color: var(--slate);
  flex-shrink: 0; padding: 0;
}
.btn-icon svg { width: 18px; height: 18px; }
.btn-icon:hover { border-color: var(--border-hi); color: var(--indigo); }

/* System buttons */
.btn-sys {
  padding: 13px 10px; border-radius: var(--r-btn);
  font-size: 0.8rem; display: flex; flex-direction: column;
  align-items: center; gap: 8px; text-align: center;
}
.btn-sys svg { width: 22px; height: 22px; flex-shrink: 0; }
.btn-warn {
  background: rgba(251,191,36,0.1);
  border: 1px solid rgba(251,191,36,0.25);
  color: var(--amber);
}
.btn-warn:hover { background: rgba(251,191,36,0.2); }

/* =============================================
   LOGS
   ============================================= */

.log-details summary {
  cursor: pointer; list-style: none;
  padding: 12px 16px;
  background: var(--surface2); border: 1px solid var(--border);
  border-radius: 12px; font-weight: 600; font-size: 0.9rem;
  color: var(--slate); transition: color 0.2s;
}
.log-details summary:hover { color: var(--text); }
.log-details summary::-webkit-details-marker { display: none; }

/* =============================================
   FOOTER
   ============================================= */

.dash-footer {
  text-align: center; padding: 20px;
  color: var(--text-dim); font-size: 0.8rem;
  border-top: 1px solid var(--border);
}

/* =============================================
   TOAST NOTIFICATIONS
   ============================================= */

.toast {
  position: fixed; bottom: 24px; right: 24px; z-index: 9999;
  display: flex; align-items: center; gap: 10px;
  padding: 13px 18px;
  background: rgba(15,22,40,0.95);
  border: 1px solid var(--border);
  border-radius: 14px;
  box-shadow: 0 8px 32px rgba(0,0,0,0.5);
  font-size: 0.9rem; font-weight: 500;
  backdrop-filter: blur(20px);
  animation: toastIn 0.3s cubic-bezier(0.34,1.56,0.64,1);
  max-width: 320px;
}

@keyframes toastIn {
  from { opacity: 0; transform: translateY(20px) scale(0.95); }
  to   { opacity: 1; transform: translateY(0) scale(1); }
}

.toast-success { border-color: rgba(52,211,153,0.35); color: var(--green); }
.toast-error   { border-color: rgba(248,113,113,0.35); color: var(--red); }
.toast-info    { border-color: rgba(129,140,248,0.35); color: var(--indigo); }

/* =============================================
   RESPONSIVE
   ============================================= */

@media (max-width: 640px) {
  .dash-header h1 { font-size: 1.1rem; }
  .live-time { display: none; }
  .status-grid { grid-template-columns: 1fr 1fr; }
  .test-row { grid-template-columns: 1fr; }
  .sys-grid { grid-template-columns: 1fr; }
  .bedtime-grid { grid-template-columns: 1fr; }
  .sleep-input-group { flex-direction: column; }
  .sleep-btn-row { flex-direction: row; }
  .stats-grid { grid-template-columns: 1fr 1fr; }
}

@media (max-width: 400px) {
  .status-grid { grid-template-columns: 1fr; }
  .stats-grid { grid-template-columns: 1fr; }
}


/* =============================================
   WARNING INTEGRITY BAR
   ============================================= */

.warn-bar-wrap {
  width: 100%;
  height: 6px;
  background: rgba(255,255,255,0.08);
  border-radius: 4px;
  margin-top: 8px;
  overflow: hidden;
}

.warn-bar {
  height: 100%;
  width: 0%;
  border-radius: 4px;
  background: linear-gradient(90deg, var(--amber), var(--red));
  transition: width 0.5s cubic-bezier(.4,0,.2,1), background 0.4s;
}

.warn-bar.at-limit {
  background: var(--red);
  box-shadow: 0 0 8px rgba(248,113,113,0.6);
  animation: pulse-red 0.8s infinite alternate;
}

@keyframes pulse-red {
  from { opacity: 0.8; }
  to   { opacity: 1;   }
}

.tv-locked-banner {
  margin-top: 8px;
  padding: 5px 10px;
  background: rgba(248,113,113,0.15);
  border: 1px solid rgba(248,113,113,0.4);
  border-radius: 8px;
  color: var(--red);
  font-size: 0.72rem;
  font-weight: 600;
  letter-spacing: 0.03em;
  animation: pulse-red 1s infinite alternate;
}

.btn-warn-reset {
  background: rgba(251,191,36,0.15);
  border: 1px solid rgba(251,191,36,0.35);
  color: var(--amber);
  border-radius: var(--r-btn);
  padding: 5px 12px;
  font-size: 0.75rem;
  font-weight: 600;
  cursor: pointer;
  transition: background 0.2s;
}
.btn-warn-reset:hover {
  background: rgba(251,191,36,0.28);
}

/* =============================================
   BLUETOOTH REMOTE PANEL
   ============================================= */

.bt-card {
  display: flex;
  flex-direction: column;
  gap: 16px;
}

.bt-info {
  display: flex;
  align-items: center;
  gap: 14px;
  color: var(--slate);
}

.bt-title {
  font-size: 0.95rem;
  font-weight: 600;
  color: var(--text);
}

.bt-sub {
  font-size: 0.78rem;
  color: var(--text-dim);
  margin-top: 2px;
}

.bt-actions {
  display: flex;
  flex-wrap: wrap;
  gap: 10px;
  align-items: center;
}

.bt-connect-btn {
  display: flex;
  align-items: center;
  gap: 6px;
  font-size: 0.85rem;
  padding: 9px 18px;
}

.bt-pwr-btn {
  min-width: 72px;
}

.btn-danger-sm {
  background: rgba(248,113,113,0.15);
  border: 1px solid rgba(248,113,113,0.35);
  color: var(--red);
  border-radius: var(--r-btn);
  padding: 5px 14px;
  font-size: 0.78rem;
  font-weight: 600;
  cursor: pointer;
  transition: background 0.2s;
}
.btn-danger-sm:hover:not(:disabled) {
  background: rgba(248,113,113,0.28);
}
.btn-danger-sm:disabled,
.bt-pwr-btn:disabled {
  opacity: 0.35;
  cursor: not-allowed;
}

.bt-note {
  font-size: 0.75rem;
  color: var(--text-dim);
  background: rgba(129,140,248,0.06);
  border: 1px solid rgba(129,140,248,0.15);
  border-radius: 10px;
  padding: 8px 12px;
}

/* =============================================
   CONFIRMATION MODAL
   ============================================= */

.modal-overlay {
  position: fixed; inset: 0;
  background: rgba(4, 7, 14, 0.78);
  backdrop-filter: blur(8px); -webkit-backdrop-filter: blur(8px);
  display: flex; align-items: center; justify-content: center;
  padding: 20px;
  z-index: 10000;
}

.modal-card {
  background: var(--surface);
  border: 1px solid var(--border-hi);
  border-radius: 22px;
  padding: 28px 24px;
  width: 100%; max-width: 400px;
  box-shadow: var(--shadow), var(--glow);
  text-align: center;
}

.modal-icon {
  width: 52px; height: 52px;
  margin: 0 auto 16px;
  border-radius: 14px;
  background: rgba(251, 191, 36, 0.14);
  border: 1px solid rgba(251, 191, 36, 0.35);
  color: var(--amber);
  display: flex; align-items: center; justify-content: center;
}
.modal-icon svg { width: 26px; height: 26px; }

.modal-card h2 {
  font-size: 1.2rem; font-weight: 700;
  color: var(--text);
  margin-bottom: 10px;
}

.modal-desc {
  color: var(--slate);
  font-size: 0.9rem;
  line-height: 1.5;
  margin-bottom: 22px;
  word-break: break-word;
}

.modal-actions {
  display: flex;
  gap: 10px;
}

.modal-actions .btn-primary,
.modal-actions .btn-secondary {
  margin-top: 0;
  flex: 1;
}

@media (max-width: 400px) {
  .modal-actions { flex-direction: column-reverse; }
}

)rawliteral";

#endif