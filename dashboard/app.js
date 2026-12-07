"use strict";

const $ = (id) => document.getElementById(id);
const has = (value) => value !== null && value !== undefined && value !== "";
const number = (value, digits = 1) => has(value) && Number.isFinite(Number(value)) ? Number(value).toFixed(digits) : "—";
const flag = (value) => value === true || value === 1 || value === "1" || value === "true" || value === "TRUE";
const modeText = {
  BOOT: ["Starting up", "The satellite is initializing.", "neutral"],
  NOMINAL: ["All systems normal", "The satellite is operating normally.", "good"],
  LOW_POWER: ["Saving energy", "Battery is low. The payload is off.", "caution"],
  SAFE: ["Protecting itself", "A critical fault is active. Nonessential loads are off.", "critical"],
};

function renderChart(points) {
  const wrap = $("chart-wrap");
  wrap.replaceChildren();
  if (!points.length) {
    const message = document.createElement("p");
    message.className = "empty-chart";
    message.textContent = "The chart will appear when telemetry arrives.";
    wrap.append(message);
    return;
  }
  const svg = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  svg.setAttribute("viewBox", "0 0 600 200");
  svg.setAttribute("role", "img");
  svg.setAttribute("aria-label", "Battery charge trend in percent");
  const coords = points.map((point, index) => {
    const x = points.length === 1 ? 300 : 5 + 590 * index / (points.length - 1);
    const y = 195 - 190 * Math.max(0, Math.min(100, Number(point.value))) / 100;
    return `${x},${y}`;
  }).join(" ");
  const line = document.createElementNS("http://www.w3.org/2000/svg", "polyline");
  line.setAttribute("points", coords);
  line.setAttribute("fill", "none");
  line.setAttribute("stroke", "#004e47");
  line.setAttribute("stroke-width", "3");
  line.setAttribute("stroke-linecap", "round");
  line.setAttribute("stroke-linejoin", "round");
  svg.append(line);
  wrap.append(svg);
}

function renderEvents(events) {
  const list = $("events");
  list.replaceChildren();
  if (!events.length) {
    const empty = document.createElement("p");
    empty.className = "empty-events";
    empty.textContent = "No mission events received yet.";
    list.append(empty);
    return;
  }
  for (const event of events) {
    const row = document.createElement("div");
    row.className = "event-row";
    const text = document.createElement("div");
    const title = document.createElement("strong");
    title.textContent = event.name;
    const detail = document.createElement("p");
    detail.textContent = event.detail;
    const stamp = document.createElement("time");
    stamp.textContent = new Date(event.at).toLocaleTimeString();
    text.append(title, detail);
    row.append(text, stamp);
    list.append(row);
  }
}

function render(state) {
  $("connection").className = `connection ${state.live ? "live" : "waiting"}`;
  $("connection").lastChild.textContent = state.live ? "MiniSat telemetry is live" : "Waiting for MiniSat telemetry";
  const v = state.live ? state.values : {};
  const mode = has(v.mode) ? String(v.mode).toUpperCase() : "";
  const info = modeText[mode] || ["—", "Waiting for live data.", "neutral"];
  $("mode").textContent = mode || "—";
  $("mode-explain").textContent = info[1];
  $("mode-pill").textContent = mode ? info[0] : "No signal";
  $("mode-pill").className = `pill ${info[2]}`;
  $("soc").textContent = number(v.soc, 0);
  $("soc-bar").style.width = has(v.soc) ? `${Math.max(0, Math.min(100, Number(v.soc)))}%` : "0%";
  $("sunlight").textContent = has(v.eclipse) ? (flag(v.eclipse) ? "In eclipse" : "In sunlight") : "—";
  $("sunlight-explain").textContent = has(v.eclipse) && flag(v.eclipse) ? "Earth blocks the Sun, so the panels are not charging." : "Solar panels recharge the battery while sunlit.";
  $("battery-temp").textContent = number(v.batteryTemp);
  $("voltage").textContent = has(v.voltage) ? `${number(v.voltage, 2)} V` : "—";
  $("solar").textContent = has(v.solar) ? `${number(v.solar)} W` : "—";
  $("load").textContent = has(v.load) ? `${number(v.load)} W` : "—";
  $("payload").textContent = has(v.payload) ? (flag(v.payload) ? "On" : "Off") : "—";
  $("radio").textContent = has(v.radio) ? (flag(v.radio) ? "On" : "Off") : "—";
  $("angular-rate").textContent = has(v.angularRate) ? `${number(v.angularRate, 2)} °/s` : "—";
  $("mission-time").textContent = has(v.missionTime) ? `${number(v.missionTime, 0)} s` : "—";
  renderChart(state.live ? state.socHistory : []);
  renderEvents(state.live ? state.events : []);
}

async function refresh() {
  try {
    const response = await fetch("/api/state", {cache: "no-store"});
    if (!response.ok) throw new Error("Dashboard server unavailable");
    render(await response.json());
  } catch {
    render({live: false, values: {}, events: [], socHistory: []});
  }
}
const hosted = document.documentElement.dataset.hosted === "true" ||
  !["localhost", "127.0.0.1"].includes(window.location.hostname);
if (hosted) {
  document.body.classList.add("hosted");
  $("hosted-preview").hidden = false;
  $("preview-plot").src = "/combined_fault.png";
  $("connection").lastChild.textContent = "Public preview · live simulator not connected";
  $("console-link").href = "https://github.com/sahariya-divyansh/minisat-fdir";
  $("console-link").textContent = "View source ↗";
  $("footer-link").textContent = "Run make run locally for live telemetry and engineering controls.";
} else {
  $("console-link").href = "/console";
  $("footer-link").querySelector("a").href = "/console";
  refresh();
  setInterval(refresh, 1000);
}
