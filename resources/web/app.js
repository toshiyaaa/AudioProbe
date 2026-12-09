// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe web viewer: asks the application for its state a few times per
// second and draws it. Names coming from the application are always set as
// text, never as HTML.
"use strict";

const TEXTS = {
  en: {
    viewerTitle: "AudioProbe web viewer",
    loginText: "Enter the connection code shown in AudioProbe (Tools → Web viewer).",
    code: "Connection code", connect: "Connect",
    wrongCode: "The code is not right. Check it in AudioProbe.",
    locked: "Too many wrong codes. Try again in {0} s.",
    lost: "AudioProbe cannot be reached. Is the web viewer still on?",
    stopped: "The measurement is stopped in AudioProbe.",
    tabSpl: "Sound level", tabSpectrum: "Spectrum", tabTransfer: "Transfer function",
    noMics: "No input is set to \"Measurement mic\".",
    record: "● Record", stopLog: "■ Stop logging",
    magnitude: "Magnitude (dB) and coherence",
    capture: "＋ Capture",
    noTransfer: "No result yet: the transfer function needs a reference signal input and the signal generator on.",
    timer: "Timer", timerStart: "▶ Start the timer", timerStop: "■ Stop the timer",
    timerNote: "Starts with the settings last used on the timer screen. The impulse response timer can only be started in AudioProbe.",
    notRunning: "Not running",
    elapsed: "Measuring for {0}",
    logging: "Logging", timerChip: "Timer: {0}",
    spectrumTitle: "1/3 octave band levels ({0})",
    delay: "delay {0} ms",
    overload: "Overload",
  },
  ja: {
    viewerTitle: "AudioProbe Web ビューア",
    loginText: "AudioProbe に表示している接続コードを入力してください（ツール → Web ビューア）。",
    code: "接続コード", connect: "接続",
    wrongCode: "コードが違います。AudioProbe の画面で確かめてください。",
    locked: "コードを何度もまちがえました。{0} 秒後にもう一度試してください。",
    lost: "AudioProbe につながりません。Web ビューアはまだ公開していますか？",
    stopped: "AudioProbe で測定が止まっています。",
    tabSpl: "SPL（音圧）", tabSpectrum: "スペクトラム", tabTransfer: "トランスファー",
    noMics: "「測定マイク」にした入力がありません。",
    record: "● 記録", stopLog: "■ 記録を止める",
    magnitude: "振幅（dB）とコヒーレンス",
    capture: "＋ 取り込み",
    noTransfer: "まだ結果がありません。トランスファーには、基準信号の入力と、シグナルジェネレーターの出力が必要です。",
    timer: "タイマー", timerStart: "▶ タイマーを開始", timerStop: "■ タイマーを停止",
    timerNote: "タイマーの画面で最後に使った設定で始めます。インパルス応答のタイマーは、AudioProbe の本体でだけ始められます。",
    notRunning: "止まっています",
    elapsed: "測定時間 {0}",
    logging: "ログを記録中", timerChip: "タイマー：{0}",
    spectrumTitle: "1/3 オクターブの帯域レベル（{0}）",
    delay: "ディレイ {0} ms",
    overload: "過大入力",
  },
};

let lang = (navigator.language || "en").toLowerCase().startsWith("ja") ? "ja" : "en";
let token = sessionStorage.getItem("audioprobe-token") || "";
let tab = sessionStorage.getItem("audioprobe-tab") || "spl";
let state = null;
let failures = 0;

const $ = (id) => document.getElementById(id);
const t = (key, ...args) => (TEXTS[lang][key] || TEXTS.en[key] || key).replace(/\{(\d)\}/g, (m, i) => args[i]);

function applyTexts() {
  document.documentElement.lang = lang;
  for (const el of document.querySelectorAll("[data-t]")) el.textContent = t(el.dataset.t);
}

function show(view) {
  $("login").hidden = view !== "login";
  $("viewer").hidden = view !== "viewer";
}

async function api(path, body) {
  const options = { method: body ? "POST" : "GET", headers: {} };
  if (token) options.headers["X-AudioProbe-Token"] = token;
  if (body) {
    options.headers["Content-Type"] = "application/json";
    options.body = JSON.stringify(body);
  }
  const r = await fetch(path, options);
  let data = {};
  try { data = await r.json(); } catch (e) { /* not JSON */ }
  return { status: r.status, data };
}

async function login(code) {
  const err = $("loginError");
  err.hidden = true;
  try {
    const r = await api("api/login", { code });
    if (r.status === 200 && r.data.token) {
      token = r.data.token;
      sessionStorage.setItem("audioprobe-token", token);
      show("viewer");
      poll();
      return;
    }
    err.textContent = r.status === 429 ? t("locked", r.data.seconds || 300) : t("wrongCode");
  } catch (e) {
    err.textContent = t("lost");
  }
  err.hidden = false;
}

function setTab(name) {
  tab = name;
  sessionStorage.setItem("audioprobe-tab", name);
  for (const b of document.querySelectorAll(".tabs button")) b.classList.toggle("active", b.dataset.tab === name);
  for (const s of document.querySelectorAll(".tab")) s.classList.toggle("active", s.id === "tab-" + name);
  if (state) render();
}

async function act(action) {
  const msg = $("actionMessage");
  try {
    const r = await api("api/action", { action });
    if (r.status === 401) return lostCode();
    msg.textContent = r.data.message || "";
    msg.hidden = !r.data.message;
  } catch (e) {
    msg.textContent = t("lost");
    msg.hidden = false;
  }
}

function lostCode() {
  token = "";
  sessionStorage.removeItem("audioprobe-token");
  show("login");
}

async function poll() {
  if (!token) return;
  try {
    const r = await api("api/state");
    if (r.status === 401) return lostCode();
    if (r.status === 200) {
      failures = 0;
      state = r.data;
      if (state.lang && state.lang !== lang) {
        lang = state.lang;
        applyTexts();
      }
      render();
    }
  } catch (e) {
    if (++failures === 3) {
      $("actionMessage").textContent = t("lost");
      $("actionMessage").hidden = false;
    }
  }
  setTimeout(poll, 300);
}

// ---------------------------------------------------------------- drawing

function fmt(v, digits) {
  return v === null || v === undefined || !isFinite(v) ? "—" : Number(v).toFixed(digits);
}

function render() {
  const s = state;
  $("device").textContent = s.device || "";
  $("stopped").hidden = !!s.measuring;
  const timer = s.timer || {};
  $("timerChip").hidden = !timer.running;
  $("timerChip").textContent = t("timerChip", timer.text || "");
  $("timerText").textContent = timer.running ? timer.text : (timer.message || t("notRunning"));
  const tb = $("timerButton");
  tb.textContent = timer.running ? t("timerStop") : t("timerStart");
  tb.classList.toggle("on", !!timer.running);
  tb.disabled = !timer.running && !timer.canStart;
  const log = s.log || {};
  $("logChip").hidden = !log.recording;
  $("logChip").textContent = t("logging");
  const lb = $("logButton");
  lb.textContent = log.recording ? t("stopLog") : t("record");
  lb.classList.toggle("on", !!log.recording);
  lb.disabled = !log.recording && !log.canRecord;
  $("captureButton").disabled = !(s.transfer && s.transfer.canCapture);
  if (tab === "spl") renderSpl(s.spl || {});
  else if (tab === "spectrum") renderSpectrum(s.spectrum || {});
  else renderTransfer(s.transfer || {});
}

function renderSpl(spl) {
  $("elapsed").textContent = spl.elapsed ? t("elapsed", spl.elapsed) : "";
  const meters = spl.meters || [];
  $("splEmpty").hidden = meters.length > 0;
  const box = $("meters");
  while (box.children.length > meters.length) box.lastChild.remove();
  while (box.children.length < meters.length) {
    const m = document.createElement("div");
    m.className = "meter";
    m.innerHTML = '<div class="name"></div><div class="symbol">L<sub></sub></div>' +
      '<div><span class="value"></span><span class="unit"></span></div><div class="note"></div>';
    box.appendChild(m);
  }
  meters.forEach((d, i) => {
    const m = box.children[i];
    m.style.borderLeftColor = d.color;
    m.querySelector(".name").textContent = d.input;
    m.querySelector("sub").textContent = d.index;
    m.querySelector(".value").textContent = fmt(d.value, 1);
    m.querySelector(".unit").textContent = d.unit;
    m.querySelector(".note").textContent = d.overload ? t("overload") : (d.note || "");
  });
}

function canvasContext(id) {
  const c = $(id);
  const ratio = window.devicePixelRatio || 1;
  const w = c.clientWidth, h = Number(c.getAttribute("height"));
  if (c.width !== Math.round(w * ratio)) {
    c.width = Math.round(w * ratio);
    c.height = Math.round(h * ratio);
  }
  const g = c.getContext("2d");
  g.setTransform(ratio, 0, 0, ratio, 0, 0);
  g.clearRect(0, 0, w, h);
  return { g, w, h };
}

const FREQ_TICKS = [[20, "20"], [50, "50"], [100, "100"], [200, "200"], [500, "500"], [1000, "1k"], [2000, "2k"],
                    [5000, "5k"], [10000, "10k"], [20000, "20k"]];

// A graph with a logarithmic frequency axis from 20 Hz to 20 kHz.
function frame(g, w, h, top, bottom, step, labels) {
  const left = 42, right = 10, up = 10, down = labels ? 22 : 8;
  const x = (f) => left + (Math.log10(f) - Math.log10(20)) / 3 * (w - left - right);
  const y = (v) => up + (top - v) / (top - bottom) * (h - up - down);
  g.strokeStyle = "#303545";
  g.fillStyle = "#ffffff";
  g.lineWidth = 1;
  g.font = "11px system-ui, sans-serif";
  for (const [f, name] of FREQ_TICKS) {
    g.beginPath(); g.moveTo(x(f), up); g.lineTo(x(f), h - down); g.stroke();
    if (labels) { g.textAlign = "center"; g.fillText(name, x(f), h - 6); }
  }
  for (let v = bottom; v <= top + 1e-9; v += step) {
    g.beginPath(); g.moveTo(left, y(v)); g.lineTo(w - right, y(v)); g.stroke();
    g.textAlign = "right"; g.fillText(String(Math.round(v * 100) / 100), left - 6, y(v) + 4);
  }
  return { x, y, left, right, up, down };
}

function line(g, xs, ys, color, fx, fy) {
  g.strokeStyle = color;
  g.lineWidth = 2;
  g.beginPath();
  let started = false;
  for (let i = 0; i < xs.length; i++) {
    if (ys[i] === null || !isFinite(ys[i]) || xs[i] < 20 || xs[i] > 20000) { started = false; continue; }
    if (started) g.lineTo(fx(xs[i]), fy(ys[i])); else { g.moveTo(fx(xs[i]), fy(ys[i])); started = true; }
  }
  g.stroke();
}

function legend(id, items) {
  const box = $(id);
  box.replaceChildren(...items.map((it) => {
    const s = document.createElement("span");
    s.style.setProperty("--c", it.color);
    s.textContent = it.text;
    return s;
  }));
}

function renderSpectrum(sp) {
  $("spectrumTitle").textContent = t("spectrumTitle", (sp.unit || "dBFS") + (sp.weighting ? " " + sp.weighting : ""));
  const { g, w, h } = canvasContext("spectrumCanvas");
  const spl = sp.unit === "dB SPL";
  const fr = frame(g, w, h, spl ? 120 : 0, spl ? 20 : -100, spl ? 10 : 10, true);
  const clamp = (v) => (v === null ? null : Math.max(Math.min(v, spl ? 120 : 0), spl ? 20 : -100));
  for (const inp of sp.inputs || [])
    line(g, sp.centers || [], (inp.levels || []).map(clamp), inp.color, fr.x, fr.y);
  legend("spectrumLegend", (sp.inputs || []).map((i) => ({ color: i.color, text: i.name })));
}

function renderTransfer(tf) {
  const mics = tf.mics || [];
  $("transferEmpty").hidden = mics.length > 0;
  {
    const { g, w, h } = canvasContext("transferCanvas");
    const fr = frame(g, w, h, 24, -24, 6, false);
    for (const m of mics) line(g, m.f, m.db.map((v) => (v === null ? null : Math.max(-24, Math.min(24, v)))), m.color, fr.x, fr.y);
  }
  {
    const { g, w, h } = canvasContext("coherenceCanvas");
    const fr = frame(g, w, h, 1, 0, 0.5, true);
    for (const m of mics) line(g, m.f, m.coh, m.color, fr.x, fr.y);
  }
  legend("transferLegend", mics.map((m) => ({ color: m.color, text: m.name + " · " + t("delay", fmt(m.delayMs, 2)) })));
}

// ---------------------------------------------------------------- start

window.addEventListener("DOMContentLoaded", () => {
  applyTexts();
  for (const b of document.querySelectorAll(".tabs button")) b.addEventListener("click", () => setTab(b.dataset.tab));
  $("loginForm").addEventListener("submit", (e) => { e.preventDefault(); login($("code").value.trim()); });
  $("logButton").addEventListener("click", () => act(state && state.log && state.log.recording ? "logStop" : "logStart"));
  $("captureButton").addEventListener("click", () => act("capture"));
  $("timerButton").addEventListener("click", () => act(state && state.timer && state.timer.running ? "timerStop" : "timerStart"));
  window.addEventListener("resize", () => state && render());
  // "#tab=spectrum" opens a tab (for bookmarks).
  const tm = location.hash.match(/tab=(spl|spectrum|transfer)/);
  setTab(tm ? tm[1] : tab);
  // The QR code carries the code after "#code=": no typing needed.
  const m = location.hash.match(/code=(\d{6})/);
  if (m) {
    history.replaceState(null, "", location.pathname);
    login(m[1]);
  } else if (token) {
    show("viewer");
    poll();
  } else {
    show("login");
  }
});
