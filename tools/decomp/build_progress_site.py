#!/usr/bin/env python3
"""Build a self-contained static progress dashboard and shields.io badge endpoints.

Reads an objdiff report.json (v2), objdiff.json (for unit categories), and
optional subsystems.json (for disc serial metadata), and writes:
  - .nojekyll
  - report.json
  - badges/{functions,code,units,fuzzy}.json
  - data/progress.json
  - index.html
"""

from __future__ import annotations

import argparse
import html
import json
import shutil
import sys
from pathlib import Path
from typing import Any


def badge_color(percent: float) -> str:
    if percent >= 95.0:
        return "brightgreen"
    if percent >= 70.0:
        return "green"
    if percent >= 40.0:
        return "yellowgreen"
    if percent >= 20.0:
        return "yellow"
    return "orange"


def make_badge(label: str, message: str, percent: float) -> dict[str, Any]:
    return {
        "schemaVersion": 1,
        "label": label,
        "message": message,
        "color": badge_color(percent),
        "style": "flat-square",
    }


def load_json(path: Path) -> Any:
    return json.loads(path.read_text(encoding="utf-8"))


def build_progress_data(
    report: dict[str, Any],
    objdiff: dict[str, Any],
    serial: str,
    repo_slug: str,
) -> dict[str, Any]:
    if report.get("version") != 2:
        raise ValueError(f"Expected report.json version 2, got {report.get('version')!r}")
    measures = report.get("measures")
    raw_units = report.get("units")
    if not isinstance(measures, dict) or not isinstance(raw_units, list) or not raw_units:
        raise ValueError("Invalid report.json: missing 'measures' or non-empty 'units'")

    cat_names: dict[str, str] = {}
    cat_order: list[str] = []
    for entry in report.get("categories") or []:
        cid = str(entry.get("id", "")).strip()
        if not cid:
            continue
        cat_names[cid] = str(entry.get("name") or cid)
        cat_order.append(cid)

    unit_to_cat: dict[str, str] = {}
    for entry in objdiff.get("units") or []:
        uname = entry.get("name")
        meta = entry.get("metadata") or {}
        pcats = meta.get("progress_categories") or []
        if uname and pcats:
            unit_to_cat[str(uname)] = str(pcats[0])

    cat_aggs: dict[str, dict[str, Any]] = {}
    for cid in cat_order:
        cat_aggs[cid] = {
            "id": cid,
            "name": cat_names[cid],
            "total_units": 0,
            "complete_units": 0,
            "total_functions": 0,
            "matched_functions": 0,
            "total_code": 0,
            "matched_code": 0,
        }

    compact_units: list[dict[str, Any]] = []
    unmatched_funcs: list[dict[str, Any]] = []

    for unit in raw_units:
        uname = str(unit.get("name", ""))
        um = unit.get("measures") or {}
        cid = unit_to_cat.get(uname, "uncategorized")
        if cid not in cat_aggs:
            cat_aggs[cid] = {
                "id": cid,
                "name": cat_names.get(cid, cid.replace("_", " ").title()),
                "total_units": 0,
                "complete_units": 0,
                "total_functions": 0,
                "matched_functions": 0,
                "total_code": 0,
                "matched_code": 0,
            }
            cat_order.append(cid)

        tc = int(um.get("total_code", 0) or 0)
        mc = int(um.get("matched_code", 0) or 0)
        tf = int(um.get("total_functions", 0) or 0)
        mf = int(um.get("matched_functions", 0) or 0)
        fz = round(float(um.get("fuzzy_match_percent", 0.0) or 0.0), 2)
        done = bool(int(um.get("complete_units", 0) or 0) >= 1 or (tf > 0 and mf == tf and tc == mc))

        agg = cat_aggs[cid]
        agg["total_units"] += 1
        if done:
            agg["complete_units"] += 1
        agg["total_functions"] += tf
        agg["matched_functions"] += mf
        agg["total_code"] += tc
        agg["matched_code"] += mc

        compact_units.append(
            {
                "name": uname,
                "cat": cid,
                "tc": tc,
                "mc": mc,
                "tf": tf,
                "mf": mf,
                "fz": fz,
                "done": done,
            }
        )

        for fn in unit.get("functions") or []:
            fn_fz = float(fn.get("fuzzy_match_percent", 0.0) or 0.0)
            if fn_fz >= 100.0:
                continue
            fn_size = int(fn.get("size", 0) or 0)
            fn_meta = fn.get("metadata") or {}
            va = fn_meta.get("virtual_address")
            vram = f"0x{int(va):08X}" if isinstance(va, int) else ""
            unmatched_funcs.append(
                {
                    "name": str(fn.get("name", "")),
                    "unit": uname,
                    "vram": vram,
                    "size": fn_size,
                    "fz": round(fn_fz, 2),
                }
            )

    compact_units.sort(key=lambda u: (-u["tc"], u["name"]))
    unmatched_funcs.sort(key=lambda f: (-f["size"], f["name"]))
    largest_unmatched = unmatched_funcs[:100]

    categories_out = [cat_aggs[cid] for cid in cat_order if cat_aggs[cid]["total_units"] > 0]

    return {
        "repo_slug": repo_slug,
        "serial": serial,
        "measures": {
            "matched_functions": int(measures.get("matched_functions", 0) or 0),
            "total_functions": int(measures.get("total_functions", 0) or 0),
            "matched_functions_percent": round(float(measures.get("matched_functions_percent", 0.0) or 0.0), 4),
            "matched_code": int(measures.get("matched_code", 0) or 0),
            "total_code": int(measures.get("total_code", 0) or 0),
            "matched_code_percent": round(float(measures.get("matched_code_percent", 0.0) or 0.0), 4),
            "complete_units": int(measures.get("complete_units", 0) or 0),
            "total_units": int(measures.get("total_units", 0) or 0),
            "fuzzy_match_percent": round(float(measures.get("fuzzy_match_percent", 0.0) or 0.0), 4),
        },
        "categories": categories_out,
        "units": compact_units,
        "largest_unmatched": largest_unmatched,
    }


def render_index_html(repo_slug: str, serial: str) -> str:
    safe_slug = html.escape(repo_slug, quote=True)
    safe_serial = html.escape(serial, quote=True)
    repo_url = f"https://github.com/{safe_slug}"

    return f"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Tak and the Power of Juju ({safe_serial}) — Decompilation Progress</title>
<style>
  :root {{
    --bg: #0b1016;
    --panel: #121a24;
    --panel-2: #182230;
    --border: #253347;
    --text: #e6edf5;
    --muted: #8fa3bd;
    --gold: #f5b82e;
    --gold-dim: #7a5c17;
    --emerald: #36d399;
    --emerald-dim: #155c43;
    --slate: #334155;
    --danger: #f87171;
  }}
  * {{ box-sizing: border-box; }}
  body {{
    margin: 0;
    font-family: system-ui, -apple-system, "Segoe UI", Roboto, Ubuntu, sans-serif;
    background: radial-gradient(circle at top right, #192638 0%, var(--bg) 52%);
    color: var(--text);
    line-height: 1.45;
  }}
  .wrap {{
    max-width: 1200px;
    margin: 0 auto;
    padding: 28px 20px 56px;
  }}
  header {{
    display: flex;
    flex-wrap: wrap;
    justify-content: space-between;
    align-items: flex-end;
    gap: 16px;
    padding-bottom: 20px;
    border-bottom: 1px solid var(--border);
    margin-bottom: 24px;
  }}
  .title-block h1 {{
    margin: 0 0 6px;
    font-size: clamp(1.5rem, 3vw, 2.15rem);
    letter-spacing: -0.02em;
    color: #fff;
  }}
  .title-block h1 span {{ color: var(--gold); }}
  .subtitle {{
    color: var(--muted);
    font-size: 0.95rem;
  }}
  .header-links {{
    display: flex;
    gap: 10px;
    flex-wrap: wrap;
  }}
  .btn {{
    display: inline-flex;
    align-items: center;
    gap: 6px;
    padding: 8px 14px;
    border-radius: 8px;
    border: 1px solid var(--border);
    background: var(--panel);
    color: var(--text);
    text-decoration: none;
    font-size: 0.88rem;
    font-weight: 600;
    transition: border-color 0.15s, background 0.15s;
  }}
  .btn:hover {{ border-color: var(--gold); background: var(--panel-2); }}
  .btn-primary {{
    border-color: var(--emerald-dim);
    background: rgba(54, 211, 153, 0.12);
    color: var(--emerald);
  }}
  .btn-primary:hover {{ border-color: var(--emerald); }}
  .grid-4 {{
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(230px, 1fr));
    gap: 14px;
    margin-bottom: 24px;
  }}
  .card {{
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 12px;
    padding: 16px 18px;
  }}
  .kpi-label {{
    font-size: 0.78rem;
    text-transform: uppercase;
    letter-spacing: 0.06em;
    color: var(--muted);
    margin-bottom: 6px;
  }}
  .kpi-val {{
    font-size: 1.75rem;
    font-weight: 700;
    color: #fff;
    line-height: 1.15;
  }}
  .kpi-sub {{
    font-size: 0.84rem;
    color: var(--muted);
    margin-top: 4px;
    margin-bottom: 10px;
  }}
  .bar {{
    height: 8px;
    border-radius: 999px;
    background: #1e293b;
    overflow: hidden;
  }}
  .bar > span {{
    display: block;
    height: 100%;
    border-radius: 999px;
    background: linear-gradient(90deg, var(--emerald), #22c55e);
  }}
  .bar-gold > span {{
    background: linear-gradient(90deg, #d99b18, var(--gold));
  }}
  section {{
    margin-bottom: 26px;
  }}
  section h2 {{
    margin: 0 0 12px;
    font-size: 1.08rem;
    color: #f8fafc;
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 12px;
  }}
  .cat-grid {{
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
    gap: 12px;
  }}
  .cat-card {{
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 10px;
    padding: 14px 16px;
    cursor: pointer;
    transition: border-color 0.15s;
  }}
  .cat-card:hover {{ border-color: var(--gold); }}
  .cat-name {{
    font-weight: 700;
    font-size: 0.94rem;
    margin-bottom: 8px;
    color: #fff;
  }}
  .cat-row {{
    display: flex;
    justify-content: space-between;
    font-size: 0.8rem;
    color: var(--muted);
    margin: 6px 0 4px;
  }}
  .legend {{
    display: flex;
    gap: 14px;
    font-size: 0.8rem;
    color: var(--muted);
    font-weight: 500;
  }}
  .legend i {{
    display: inline-block;
    width: 10px;
    height: 10px;
    border-radius: 2px;
    margin-right: 5px;
    vertical-align: -1px;
  }}
  .unit-map {{
    display: flex;
    flex-wrap: wrap;
    gap: 3px;
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 12px;
    padding: 14px;
    max-height: 280px;
    overflow-y: auto;
  }}
  .cell {{
    width: 11px;
    height: 11px;
    border-radius: 2px;
    border: 0;
    padding: 0;
    cursor: pointer;
    background: var(--slate);
  }}
  .cell.done {{ background: var(--emerald); }}
  .cell.partial {{ background: var(--gold); }}
  .cell:hover {{ outline: 2px solid #fff; outline-offset: 1px; z-index: 2; }}
  .tabs {{
    display: flex;
    gap: 8px;
    margin-bottom: 12px;
  }}
  .tab {{
    padding: 8px 16px;
    border-radius: 8px;
    border: 1px solid var(--border);
    background: var(--panel);
    color: var(--muted);
    font-weight: 600;
    font-size: 0.9rem;
    cursor: pointer;
  }}
  .tab.active {{
    color: #0b1016;
    background: var(--gold);
    border-color: var(--gold);
  }}
  .controls {{
    display: flex;
    flex-wrap: wrap;
    gap: 10px;
    margin-bottom: 12px;
  }}
  .controls input, .controls select {{
    padding: 8px 12px;
    border-radius: 8px;
    border: 1px solid var(--border);
    background: var(--panel);
    color: var(--text);
    font-size: 0.88rem;
  }}
  .controls input {{ flex: 1 1 240px; }}
  .table-wrap {{
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 12px;
    overflow-x: auto;
  }}
  table {{
    width: 100%;
    border-collapse: collapse;
    font-size: 0.86rem;
  }}
  th, td {{
    text-align: left;
    padding: 10px 12px;
    border-bottom: 1px solid var(--border);
    white-space: nowrap;
  }}
  th {{
    color: var(--muted);
    font-size: 0.78rem;
    text-transform: uppercase;
    letter-spacing: 0.05em;
    background: var(--panel-2);
    user-select: none;
  }}
  th.sortable {{ cursor: pointer; }}
  th.sortable:hover {{ color: var(--gold); }}
  td.num, th.num {{ text-align: right; font-variant-numeric: tabular-nums; }}
  td.mono {{ font-family: ui-monospace, SFMono-Regular, Menlo, Consolas, monospace; font-size: 0.82rem; }}
  tr:last-child td {{ border-bottom: 0; }}
  tr:hover td {{ background: rgba(255, 255, 255, 0.025); }}
  .pill {{
    display: inline-block;
    padding: 2px 8px;
    border-radius: 999px;
    font-size: 0.75rem;
    font-weight: 700;
  }}
  .pill-done {{ background: rgba(54, 211, 153, 0.16); color: var(--emerald); }}
  .pill-part {{ background: rgba(245, 184, 46, 0.16); color: var(--gold); }}
  .pill-zero {{ background: rgba(148, 163, 184, 0.14); color: var(--muted); }}
  .more-bar {{
    display: flex;
    justify-content: space-between;
    align-items: center;
    padding: 12px 14px;
    font-size: 0.84rem;
    color: var(--muted);
  }}
  .hidden {{ display: none !important; }}
  .error-box {{
    padding: 18px;
    border-radius: 12px;
    border: 1px solid #7f1d1d;
    background: rgba(127, 29, 29, 0.25);
    color: #fecaca;
  }}
  footer {{
    margin-top: 32px;
    padding-top: 16px;
    border-top: 1px solid var(--border);
    font-size: 0.8rem;
    color: var(--muted);
    display: flex;
    flex-wrap: wrap;
    justify-content: space-between;
    gap: 8px;
  }}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <div class="title-block">
      <h1><span>Tak and the Power of Juju</span> Decompilation</h1>
      <div class="subtitle">PlayStation 2 (USA / {safe_serial}) &middot; Clean-room byte-matching progress dashboard</div>
    </div>
    <div class="header-links">
      <a class="btn" href="{repo_url}" target="_blank" rel="noopener">GitHub Repo</a>
      <a class="btn btn-primary" href="./report.json" download>Download report.json</a>
    </div>
  </header>

  <div id="error-box" class="error-box hidden"></div>

  <div id="kpi-grid" class="grid-4"></div>

  <section>
    <h2>Categories</h2>
    <div id="cat-grid" class="cat-grid"></div>
  </section>

  <section>
    <h2>
      <span>Unit Map</span>
      <span class="legend">
        <span><i style="background:var(--emerald)"></i>100% matched</span>
        <span><i style="background:var(--gold)"></i>Partial</span>
        <span><i style="background:var(--slate)"></i>0%</span>
      </span>
    </h2>
    <div id="unit-map" class="unit-map"></div>
  </section>

  <section>
    <div class="tabs">
      <button id="tab-units" class="tab active" type="button">Units</button>
      <button id="tab-unmatched" class="tab" type="button">Largest Unmatched Functions</button>
    </div>

    <div id="panel-units">
      <div class="controls">
        <input id="unit-search" type="search" placeholder="Filter units by name...">
        <select id="cat-filter"><option value="">All categories</option></select>
        <select id="status-filter">
          <option value="">All statuses</option>
          <option value="incomplete">Incomplete</option>
          <option value="complete">Complete (100%)</option>
          <option value="zero">0% matched</option>
        </select>
      </div>
      <div class="table-wrap">
        <table>
          <thead>
            <tr>
              <th class="sortable" data-sort="name">Unit</th>
              <th class="sortable" data-sort="cat">Category</th>
              <th class="sortable num" data-sort="mf">Functions</th>
              <th class="sortable num" data-sort="tc">Code Bytes</th>
              <th class="sortable num" data-sort="fz">Match %</th>
              <th class="sortable" data-sort="done">Status</th>
            </tr>
          </thead>
          <tbody id="units-tbody"></tbody>
        </table>
        <div class="more-bar">
          <span id="units-count"></span>
          <button id="show-more" class="btn hidden" type="button">Show more</button>
        </div>
      </div>
    </div>

    <div id="panel-unmatched" class="hidden">
      <div class="controls">
        <input id="fn-search" type="search" placeholder="Filter unmatched functions by name, VRAM, or unit...">
      </div>
      <div class="table-wrap">
        <table>
          <thead>
            <tr>
              <th>Function</th>
              <th>VRAM</th>
              <th class="num">Size (B)</th>
              <th class="num">Fuzzy %</th>
              <th>Unit</th>
            </tr>
          </thead>
          <tbody id="unmatched-tbody"></tbody>
        </table>
      </div>
    </div>
  </section>

  <footer>
    <span>Clean-room source only — zero retail binaries or copyrighted game assets.</span>
    <span>Generated automatically from <code>decomp/tak1/progress/report.json</code></span>
  </footer>
</div>

<script>
(() => {{
  const PAGE_SIZE = 200;
  let state = {{
    data: null,
    catMap: {{}},
    sortKey: "tc",
    sortDir: -1,
    shown: PAGE_SIZE,
  }};

  const fmtInt = (n) => Number(n || 0).toLocaleString("en-US");
  const fmtPct = (n) => `${{Number(n || 0).toFixed(2)}}%`;
  const esc = (s) => String(s ?? "").replace(/[&<>"']/g, (c) => ({{
    "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;"
  }}[c]));

  function renderKpis(m) {{
    const cup = m.total_units ? (m.complete_units / m.total_units) * 100 : 0;
    const cards = [
      {{
        label: "Matched Functions",
        val: fmtPct(m.matched_functions_percent),
        sub: `${{fmtInt(m.matched_functions)}} / ${{fmtInt(m.total_functions)}}`,
        pct: m.matched_functions_percent,
        gold: false,
      }},
      {{
        label: "Matched Code Bytes",
        val: fmtPct(m.matched_code_percent),
        sub: `${{fmtInt(m.matched_code)}} / ${{fmtInt(m.total_code)}} bytes`,
        pct: m.matched_code_percent,
        gold: true,
      }},
      {{
        label: "Complete Units",
        val: fmtPct(cup),
        sub: `${{fmtInt(m.complete_units)}} / ${{fmtInt(m.total_units)}} units`,
        pct: cup,
        gold: false,
      }},
      {{
        label: "Fuzzy Match",
        val: fmtPct(m.fuzzy_match_percent),
        sub: "Weighted instruction similarity",
        pct: m.fuzzy_match_percent,
        gold: true,
      }},
    ];
    document.getElementById("kpi-grid").innerHTML = cards.map((c) => `
      <div class="card">
        <div class="kpi-label">${{esc(c.label)}}</div>
        <div class="kpi-val">${{esc(c.val)}}</div>
        <div class="kpi-sub">${{esc(c.sub)}}</div>
        <div class="bar ${{c.gold ? "bar-gold" : ""}}">
          <span style="width:${{Math.max(0, Math.min(100, c.pct)).toFixed(2)}}%"></span>
        </div>
      </div>
    `).join("");
  }}

  function renderCategories(cats) {{
    const sel = document.getElementById("cat-filter");
    sel.innerHTML = `<option value="">All categories</option>` + cats.map(
      (c) => `<option value="${{esc(c.id)}}">${{esc(c.name)}} (${{fmtInt(c.total_units)}})</option>`
    ).join("");
    document.getElementById("cat-grid").innerHTML = cats.map((c) => {{
      const fp = c.total_functions ? (c.matched_functions / c.total_functions) * 100 : 0;
      const bp = c.total_code ? (c.matched_code / c.total_code) * 100 : 0;
      return `
        <div class="cat-card" data-cat="${{esc(c.id)}}">
          <div class="cat-name">${{esc(c.name)}}</div>
          <div class="cat-row"><span>Functions</span><span>${{fmtInt(c.matched_functions)}}/${{fmtInt(c.total_functions)}} (${{fmtPct(fp)}})</span></div>
          <div class="bar"><span style="width:${{fp.toFixed(2)}}%"></span></div>
          <div class="cat-row"><span>Code</span><span>${{fmtInt(c.matched_code)}}/${{fmtInt(c.total_code)}} (${{fmtPct(bp)}})</span></div>
          <div class="bar bar-gold"><span style="width:${{bp.toFixed(2)}}%"></span></div>
        </div>
      `;
    }}).join("");

    document.querySelectorAll(".cat-card").forEach((el) => {{
      el.addEventListener("click", () => {{
        document.getElementById("cat-filter").value = el.dataset.cat;
        switchTab("units");
        state.shown = PAGE_SIZE;
        renderUnits();
      }});
    }});
  }}

  function renderUnitMap(units) {{
    const mapEl = document.getElementById("unit-map");
    const frag = document.createDocumentFragment();
    for (const u of units) {{
      const btn = document.createElement("button");
      btn.type = "button";
      btn.className = "cell " + (u.done ? "done" : (u.fz > 0 ? "partial" : ""));
      btn.title = `${{u.name}} — ${{fmtPct(u.fz)}} | ${{u.mf}}/${{u.tf}} funcs | ${{fmtInt(u.mc)}}/${{fmtInt(u.tc)}} B`;
      btn.addEventListener("click", () => {{
        document.getElementById("unit-search").value = u.name;
        document.getElementById("cat-filter").value = "";
        document.getElementById("status-filter").value = "";
        switchTab("units");
        state.shown = PAGE_SIZE;
        renderUnits();
      }});
      frag.appendChild(btn);
    }}
    mapEl.innerHTML = "";
    mapEl.appendChild(frag);
  }}

  function renderUnits() {{
    const q = document.getElementById("unit-search").value.trim().toLowerCase();
    const cat = document.getElementById("cat-filter").value;
    const status = document.getElementById("status-filter").value;
    let rows = state.data.units.filter((u) => {{
      if (q && !u.name.toLowerCase().includes(q)) return false;
      if (cat && u.cat !== cat) return false;
      if (status === "complete" && !u.done) return false;
      if (status === "incomplete" && u.done) return false;
      if (status === "zero" && u.fz > 0) return false;
      return true;
    }});

    const key = state.sortKey;
    const dir = state.sortDir;
    rows.sort((a, b) => {{
      let av = a[key], bv = b[key];
      if (key === "cat") {{ av = state.catMap[a.cat] || a.cat; bv = state.catMap[b.cat] || b.cat; }}
      if (typeof av === "string") return av.localeCompare(bv) * dir;
      if (typeof av === "boolean") return ((av ? 1 : 0) - (bv ? 1 : 0)) * dir;
      return (av - bv) * dir;
    }});

    const slice = rows.slice(0, state.shown);
    document.getElementById("units-tbody").innerHTML = slice.map((u) => {{
      const pill = u.done
        ? `<span class="pill pill-done">Complete</span>`
        : (u.fz > 0 ? `<span class="pill pill-part">Partial</span>` : `<span class="pill pill-zero">Unmatched</span>`);
      return `
        <tr>
          <td class="mono">${{esc(u.name)}}</td>
          <td>${{esc(state.catMap[u.cat] || u.cat)}}</td>
          <td class="num">${{fmtInt(u.mf)}} / ${{fmtInt(u.tf)}}</td>
          <td class="num">${{fmtInt(u.mc)}} / ${{fmtInt(u.tc)}}</td>
          <td class="num">${{fmtPct(u.fz)}}</td>
          <td>${{pill}}</td>
        </tr>
      `;
    }}).join("");

    document.getElementById("units-count").textContent =
      `Showing ${{fmtInt(slice.length)}} of ${{fmtInt(rows.length)}} matching units`;
    const moreBtn = document.getElementById("show-more");
    moreBtn.classList.toggle("hidden", slice.length >= rows.length);
  }}

  function renderUnmatched() {{
    const q = document.getElementById("fn-search").value.trim().toLowerCase();
    const rows = state.data.largest_unmatched.filter((f) => {{
      if (!q) return true;
      return f.name.toLowerCase().includes(q) ||
             f.vram.toLowerCase().includes(q) ||
             f.unit.toLowerCase().includes(q);
    }});
    document.getElementById("unmatched-tbody").innerHTML = rows.map((f) => `
      <tr>
        <td class="mono">${{esc(f.name)}}</td>
        <td class="mono">${{esc(f.vram || "—")}}</td>
        <td class="num">${{fmtInt(f.size)}}</td>
        <td class="num">${{fmtPct(f.fz)}}</td>
        <td class="mono">${{esc(f.unit)}}</td>
      </tr>
    `).join("");
  }}

  function switchTab(name) {{
    const isUnits = name === "units";
    document.getElementById("tab-units").classList.toggle("active", isUnits);
    document.getElementById("tab-unmatched").classList.toggle("active", !isUnits);
    document.getElementById("panel-units").classList.toggle("hidden", !isUnits);
    document.getElementById("panel-unmatched").classList.toggle("hidden", isUnits);
  }}

  document.getElementById("tab-units").addEventListener("click", () => switchTab("units"));
  document.getElementById("tab-unmatched").addEventListener("click", () => switchTab("unmatched"));
  document.getElementById("unit-search").addEventListener("input", () => {{ state.shown = PAGE_SIZE; renderUnits(); }});
  document.getElementById("cat-filter").addEventListener("change", () => {{ state.shown = PAGE_SIZE; renderUnits(); }});
  document.getElementById("status-filter").addEventListener("change", () => {{ state.shown = PAGE_SIZE; renderUnits(); }});
  document.getElementById("fn-search").addEventListener("input", renderUnmatched);
  document.getElementById("show-more").addEventListener("click", () => {{ state.shown += PAGE_SIZE; renderUnits(); }});
  document.querySelectorAll("th.sortable").forEach((th) => {{
    th.addEventListener("click", () => {{
      const k = th.dataset.sort;
      if (state.sortKey === k) state.sortDir *= -1;
      else {{ state.sortKey = k; state.sortDir = (k === "name" || k === "cat") ? 1 : -1; }}
      renderUnits();
    }});
  }});

  fetch("./data/progress.json")
    .then((r) => {{
      if (!r.ok) throw new Error(`HTTP ${{r.status}} loading data/progress.json`);
      return r.json();
    }})
    .then((data) => {{
      state.data = data;
      for (const c of data.categories) state.catMap[c.id] = c.name;
      renderKpis(data.measures);
      renderCategories(data.categories);
      renderUnitMap(data.units);
      renderUnits();
      renderUnmatched();
    }})
    .catch((err) => {{
      const box = document.getElementById("error-box");
      box.textContent = `Failed to load progress data: ${{err.message}}`;
      box.classList.remove("hidden");
    }});
}})();
</script>
</body>
</html>
"""


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Build static GitHub Pages progress dashboard and shields.io badge JSONs."
    )
    parser.add_argument(
        "--report",
        default="decomp/tak1/progress/report.json",
        help="Path to objdiff report.json (default: decomp/tak1/progress/report.json).",
    )
    parser.add_argument(
        "--objdiff",
        default="decomp/tak1/objdiff.json",
        help="Path to objdiff.json for category mapping (default: decomp/tak1/objdiff.json).",
    )
    parser.add_argument(
        "--subsystems",
        default="decomp/tak1/subsystems.json",
        help="Optional path to subsystems.json for serial metadata.",
    )
    parser.add_argument(
        "--repo-slug",
        default="forgottenottsel/tak1-decomp",
        help="GitHub owner/repo slug (default: forgottenottsel/tak1-decomp).",
    )
    parser.add_argument(
        "--out",
        default="_site",
        help="Output directory for generated static site (default: _site).",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    report_path = Path(args.report)
    objdiff_path = Path(args.objdiff)
    subsystems_path = Path(args.subsystems) if args.subsystems else None
    out_dir = Path(args.out)

    report = load_json(report_path)
    objdiff = load_json(objdiff_path)
    serial = "SLUS-20519"
    if subsystems_path and subsystems_path.is_file():
        sub = load_json(subsystems_path)
        if isinstance(sub, dict) and sub.get("serial"):
            serial = str(sub["serial"])

    progress = build_progress_data(report, objdiff, serial, args.repo_slug)
    m = progress["measures"]

    mf = m["matched_functions"]
    tf = m["total_functions"]
    mfp = m["matched_functions_percent"]
    mc = m["matched_code"]
    tc = m["total_code"]
    mcp = m["matched_code_percent"]
    cu = m["complete_units"]
    tu = m["total_units"]
    cup = (cu / tu * 100.0) if tu else 0.0
    fz = m["fuzzy_match_percent"]

    if out_dir.exists():
        shutil.rmtree(out_dir)
    (out_dir / "badges").mkdir(parents=True, exist_ok=True)
    (out_dir / "data").mkdir(parents=True, exist_ok=True)

    (out_dir / ".nojekyll").write_text("", encoding="utf-8")
    shutil.copy2(report_path, out_dir / "report.json")

    badges = {
        "functions.json": make_badge("functions", f"{mf:,} / {tf:,} ({mfp:.2f}%)", mfp),
        "code.json": make_badge("code", f"{mc:,} / {tc:,} B ({mcp:.2f}%)", mcp),
        "units.json": make_badge("complete units", f"{cu:,} / {tu:,} ({cup:.2f}%)", cup),
        "fuzzy.json": make_badge("fuzzy match", f"{fz:.2f}%", fz),
    }
    for fname, payload in badges.items():
        (out_dir / "badges" / fname).write_text(
            json.dumps(payload, indent=2) + "\n", encoding="utf-8"
        )

    (out_dir / "data" / "progress.json").write_text(
        json.dumps(progress, separators=(",", ":")) + "\n", encoding="utf-8"
    )
    (out_dir / "index.html").write_text(
        render_index_html(args.repo_slug, serial), encoding="utf-8"
    )

    prog_bytes = (out_dir / "data" / "progress.json").stat().st_size
    print(
        f"Built progress site at {out_dir}: "
        f"{len(progress['categories'])} categories, "
        f"{len(progress['units'])} units, "
        f"{len(progress['largest_unmatched'])} largest_unmatched, "
        f"progress.json={prog_bytes} bytes"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
