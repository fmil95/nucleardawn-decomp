#!/usr/bin/env python3
"""Decompilation progress: measures it and builds the page published with GitHub Pages.

    tools/progress.py                          # print the progress as a Markdown table
    tools/progress.py summary --base OLD.json  # the same, with the change since an older progress.json
    tools/progress.py update                   # rewrite config/functions.txt from a matching build
    tools/progress.py site OUTDIR [--history HISTORY.json] [--commit SHA] [--repo OWNER/NAME]

A function counts as decompiled when no source file has an INCLUDE_ASM for it. The sizes come from
config/functions.txt, so neither the game nor a build is needed; whether the C++ really matches is
what `ninja` checks. PsyQ library objects (psyq/* in main.yaml) and data are not counted.

`site` writes index.html, progress.json, history.json and badges/<target>_{code,functions}.svg
(target "all": whole project). Based on progress_site.py of https://github.com/fmil95/soul-re.
"""

import argparse
import datetime
import html
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "config/functions.txt"
TITLE = "Covert Ops: Nuclear Dawn Progress"
VERSION = "NTSC-U release (SLUS_011.51 / SLUS_011.57)"

# What each binary is for; keep the table in README.md the same
TARGETS = {
    "main": "Main executable",
    "gl_00": "Inventory, files and map",
    "gl_01": "Options menu",
    "gl_02": "Title menu",
    "gl_03": "Save data and disc change",
    "gl_04": "Car 1",
    "gl_05": "Car 2",
    "gl_06": "Car 3",
    "gl_07": "Car 4",
    "gl_08": "Car 5",
    "gl_09": "Car 6",
    "gl_10": "Car 7",
    "gl_11": "Car 8",
    "gl_12": "Car 9",
    "gl_13": "Car 10",
    "gl_14": "Car 11",
    "gl_15": "Car 12",
    "gl_16": "Car 13",
    "gl_17": "Car 15",
    "gl_18": "Freight train",
    "gl_19": "Church",
    "gl_20": "Car 14 and outside the train",
    "gl_21": "Prisoner scene",
    "gl_22": "Missile stage",
    "gl_23": "Boss stage",
    "gl_24": "Flame thrower boss stage",
    "gl_25": "Enemy stage",
    "gl_26": "Falling ceiling boss stage",
    "gl_27": "Wire cutting stage",
    "gl_28": "News texts and movie test",
    "gl_29": "Helicopter stage",
}

INCLUDE_ASM = re.compile(r'^\s*(?:extern "C" \{ *)?INCLUDE_ASM\("(?:\.\./)*asm/\w+/nonmatchings/([^"]+)",\s*(\w+)\)', re.M)


# --- measuring ----------------------------------------------------------------

def update() -> None:
    """Writes the functions of all sources, from the symbols and link maps of the build."""
    if subprocess.run([sys.executable, ROOT / "tools/check.py", *TARGETS], stdout=subprocess.DEVNULL).returncode:
        sys.exit("progress: the build does not match the originals; run `ninja` first")
    out = ["# Size of every function, by source file. Written by tools/progress.py update, do not edit.\n"]
    count = 0
    for target in TARGETS:
        elf = ROOT / "build" / target / f"{target}.elf"
        symbols = set()
        for line in subprocess.run(["mipsel-linux-gnu-readelf", "-sW", elf], check=True, capture_output=True,
                                   text=True).stdout.splitlines():
            f = line.split()
            if len(f) == 8 and f[3] == "FUNC" and int(f[2], 0):
                symbols.add((int(f[1], 16), int(f[2], 0), f[7]))
        sections = re.findall(rf"^ \.text\s+(0x\w+)\s+(0x\w+) build/{target}/src/(\S+)\.o$",
                              Path(f"{elf}.map").read_text(), re.M)
        for start, size, source in sections:
            start, end = int(start, 16), int(start, 16) + int(size, 16)
            functions = sorted(s for s in symbols if start <= s[0] < end) if start else []  # 0: discarded
            if functions:
                out.append(f"\n{source}\n")
                out += [f"    {size:#x} {name}\n" for _, size, name in functions]
                count += len(functions)
    TABLE.write_text("".join(out))
    print(f"progress: wrote {count} functions to {TABLE.relative_to(ROOT)}")


def read_table() -> dict[str, dict[str, int]]:
    sources: dict[str, dict[str, int]] = {}
    for line in TABLE.read_text().splitlines():
        if line.startswith("    "):
            size, name = line.split()
            sources[source][name] = int(size, 0)
        elif line and not line.startswith("#"):
            source = line
            sources[source] = {}
    return sources


def measures(functions: list[tuple[int, bool]]) -> dict:
    m = {
        "total_code": sum(size for size, _ in functions),
        "matched_code": sum(size for size, done in functions if done),
        "total_functions": len(functions),
        "matched_functions": sum(done for _, done in functions),
    }
    for kind in ("code", "functions"):
        m[f"matched_{kind}_percent"] = round(100 * m[f"matched_{kind}"] / m[f"total_{kind}"], 4)
    return m


def measure() -> dict:
    """The report: totals, one category per binary and one unit per source file."""
    table = read_table()
    todo = {pair for path in (ROOT / "src").rglob("*.c*") for pair in INCLUDE_ASM.findall(path.read_text())}
    if unknown := sorted(f"{source}: {name}" for source, name in todo if name not in table.get(source, {})):
        sys.exit("progress: INCLUDE_ASM of functions that are not in config/functions.txt:\n  "
                 + "\n  ".join(unknown) + "\nRun `ninja` and then `tools/progress.py update`.")
    units = {source: [(size, (source, name) not in todo) for name, size in functions.items()]
             for source, functions in table.items()}
    of = lambda target: [f for source, fs in units.items() if source.split("/")[0] == target for f in fs]
    return {
        "measures": measures([f for fs in units.values() for f in fs]),
        "categories": [{"id": t, "name": name, "measures": measures(of(t))} for t, name in TARGETS.items()],
        "units": [{"name": source, "measures": measures(fs)} for source, fs in units.items()],
    }


def rows(report: dict) -> list[tuple[str, str, dict]]:
    return [("all", "Whole project", report["measures"]),
            *((c["id"], c["name"], c["measures"]) for c in report["categories"])]


def percent(value: float) -> str:
    """Two decimals, but 100.00% only when nothing is left."""
    return f"{value if value >= 100 else min(value, 99.99):.2f}%"


# --- badges -------------------------------------------------------------------

def text_width(s: str) -> int:
    # Rough Verdana 11px metrics, good enough for short badge labels
    return int(sum(7.0 if ch.isupper() or ch in "%MW" else 6.0 if ch.isdigit() else 5.5 for ch in s)) + 10


def badge_color(p: float) -> str:
    return next(color for limit, color in ((100, "#4c1"), (75, "#97ca00"), (50, "#dfb317"), (25, "#fe7d37"),
                                           (0, "#e05d44")) if p >= limit)


def badge_svg(label: str, p: float) -> str:
    value, color = percent(p), badge_color(p)
    lw, vw = text_width(label), text_width(value)
    w = lw + vw
    return f"""<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="20" role="img" aria-label="{label}: {value}">
<title>{label}: {value}</title>
<linearGradient id="s" x2="0" y2="100%"><stop offset="0" stop-color="#bbb" stop-opacity=".1"/><stop offset="1" stop-opacity=".1"/></linearGradient>
<clipPath id="r"><rect width="{w}" height="20" rx="3" fill="#fff"/></clipPath>
<g clip-path="url(#r)"><rect width="{lw}" height="20" fill="#555"/><rect x="{lw}" width="{vw}" height="20" fill="{color}"/><rect width="{w}" height="20" fill="url(#s)"/></g>
<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif" font-size="11">
<text x="{lw / 2}" y="15" fill="#010101" fill-opacity=".3">{label}</text><text x="{lw / 2}" y="14">{label}</text>
<text x="{lw + vw / 2}" y="15" fill="#010101" fill-opacity=".3">{value}</text><text x="{lw + vw / 2}" y="14">{value}</text>
</g></svg>
"""


# --- page ---------------------------------------------------------------------

def chart_svg(history: list[dict], width: int = 760, height: int = 220) -> str:
    left, right, top, bottom = 40, width - 10, 10, height - 25
    values = [e["categories"]["all"]["code_percent"] for e in history]
    y = lambda v: bottom - (bottom - top) * v / 100
    points = [(left + (right - left) * i / max(1, len(values) - 1), y(v)) for i, v in enumerate(values)]
    grid = "".join(
        f'<line x1="{left}" x2="{right}" y1="{y(g)}" y2="{y(g)}" stroke="var(--grid)"/>'
        f'<text x="{left - 6}" y="{y(g) + 4}" text-anchor="end" font-size="11" fill="var(--muted)">{g}%</text>'
        for g in (0, 25, 50, 75, 100))
    line = " ".join(f"{px:.1f},{py:.1f}" for px, py in points)
    dates = f'<text x="{left}" y="{height - 6}" font-size="11" fill="var(--muted)">{history[0]["date"][:10]}</text>'
    if len(history) > 1:
        dates += (f'<text x="{right}" y="{height - 6}" font-size="11" fill="var(--muted)" text-anchor="end">'
                  f'{history[-1]["date"][:10]}</text>')
    return f"""<svg viewBox="0 0 {width} {height}" width="100%" role="img" aria-label="History of the matched code, now {percent(values[-1])}">
{grid}
<polyline points="{line}" fill="none" stroke="var(--accent)" stroke-width="2"/>
<circle cx="{points[-1][0]:.1f}" cy="{points[-1][1]:.1f}" r="3.5" fill="var(--accent)"/>
{dates}
</svg>"""


def page(report: dict, history: list[dict], repo: str, commit: str) -> str:
    body = ""
    for id_, name, m in rows(report):
        code, functions = m["matched_code_percent"], m["matched_functions_percent"]
        file = "" if id_ == "all" else "SLUS_011.51" if id_ == "main" else id_
        body += (f'<tr><td>{file}</td><td>{html.escape(name)}</td>'
                 f'<td class=nowrap><div class=bar><span style="width:{code:.2f}%"></span></div>{percent(code)}</td>'
                 f'<td class=nowrap>{m["matched_functions"]} / {m["total_functions"]} ({percent(functions)})</td>'
                 f'<td class=nowrap>{m["matched_code"]:,} / {m["total_code"]:,}</td>'
                 f'<td class=nowrap><img alt="" src="badges/{id_}_code.svg?v={code:.2f}"> '
                 f'<img alt="" src="badges/{id_}_functions.svg?v={functions:.2f}"></td></tr>\n')
    info = [f"Last updated {history[-1]['date']}"]
    if repo:
        url = f"https://github.com/{html.escape(repo)}"
        if commit:
            info.append(f'commit <a href="{url}/commit/{html.escape(commit)}">{html.escape(commit[:8])}</a>')
        info.append(f'<a href="{url}">source code</a>')
    info += ['<a href="progress.json">progress.json</a>', '<a href="history.json">history.json</a>']
    return f"""<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>{TITLE}</title>
<style>
:root{{color-scheme:light dark;--bg:#fff;--fg:#1b1f23;--muted:#6a737d;--grid:#e1e4e8;--accent:#2f81f7;--bar:#e1e4e8}}
@media (prefers-color-scheme: dark){{:root{{--bg:#0d1117;--fg:#e6edf3;--muted:#8b949e;--grid:#30363d;--accent:#58a6ff;--bar:#30363d}}}}
body{{background:var(--bg);color:var(--fg);font:15px/1.5 system-ui,sans-serif;max-width:1080px;margin:0 auto;padding:16px}}
a{{color:var(--accent)}}
table{{border-collapse:collapse;width:100%}} td,th{{padding:6px 8px;border-bottom:1px solid var(--grid);text-align:left;vertical-align:middle}}
.bar{{display:inline-block;width:120px;height:8px;background:var(--bar);border-radius:4px;margin-right:8px;vertical-align:middle}}
.bar span{{display:block;height:100%;background:var(--accent);border-radius:4px}}
td img{{vertical-align:middle}}
.muted{{color:var(--muted)}} .wrap{{overflow-x:auto}} .nowrap{{white-space:nowrap}}
</style></head><body>
<h1>{TITLE}</h1>
<p>Tracking: <b>{VERSION}</b></p>
<p class=muted>{' &middot; '.join(info)}</p>
<h2>Matched code (whole project)</h2>
{chart_svg(history)}
<h2>By binary</h2>
<div class=wrap><table><thead><tr><th>File</th><th>Purpose</th><th>Code</th><th>Functions</th><th>Bytes</th><th>Badges</th></tr></thead>
<tbody>{body}</tbody></table></div>
<p class=muted>PsyQ library objects and data are not counted.</p>
</body></html>
"""


def write_site(report: dict, out: Path, history_file: Path | None, repo: str, commit: str) -> None:
    history = json.loads(history_file.read_text()) if history_file else []
    entry = {
        "date": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "commit": commit,
        "categories": {id_: {f"{kind}_percent": m[f"matched_{kind}_percent"] for kind in ("code", "functions")}
                       for id_, _, m in rows(report)},
    }
    if commit and history and history[-1]["commit"] == commit:  # the workflow ran again
        history.pop()
    history.append(entry)

    (out / "badges").mkdir(parents=True, exist_ok=True)
    for id_, _, m in rows(report):
        for kind in ("code", "functions"):
            (out / "badges" / f"{id_}_{kind}.svg").write_text(
                badge_svg(kind.capitalize(), m[f"matched_{kind}_percent"]))
    (out / "progress.json").write_text(json.dumps(report, indent=1))
    (out / "history.json").write_text(json.dumps(history, indent=1))
    (out / "index.html").write_text(page(report, history, repo, commit))


def print_summary(report: dict, base_file: Path | None) -> None:
    base = {id_: m for id_, _, m in rows(json.loads(base_file.read_text()))} if base_file else {}

    def delta(id_: str, m: dict, key: str, digits: int) -> str:
        d = round(m[key] - base[id_][key], digits) if id_ in base else 0
        return f" ({d:+.{digits}f})" if d else ""

    print("| File | Purpose | Code | Functions |\n| --- | --- | ---: | ---: |")
    for id_, name, m in rows(report):
        print(f"| {id_} | {name} | {percent(m['matched_code_percent'])}{delta(id_, m, 'matched_code_percent', 2)} "
              f"| {m['matched_functions']} / {m['total_functions']}{delta(id_, m, 'matched_functions', 0)} |")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="command")
    sub.add_parser("update")
    p = sub.add_parser("summary")
    p.add_argument("--base", type=Path)
    p = sub.add_parser("site")
    p.add_argument("outdir", type=Path)
    p.add_argument("--history", type=Path, help="history.json of the published page, to continue it")
    p.add_argument("--commit", default="")
    p.add_argument("--repo", default="")
    args = ap.parse_args()
    if args.command == "update":
        update()
    elif args.command == "site":
        write_site(measure(), args.outdir, args.history, args.repo, args.commit)
    else:
        print_summary(measure(), getattr(args, "base", None))


if __name__ == "__main__":
    main()
