#!/usr/bin/env python3
"""Generates one standalone C project per solution variant, plus both indexes and the guide RUNNING.md / .html.

  tools/content/NNNN.json   statement, explanations and animation trace (see import_content.py)
  tools/solutions/NNNN.c    the C code: sections "//// h", "//// v1" ..., "//// test" and, if needed, "//// sub"

Run from anywhere:  python3 tools/generate.py [NUMBER...]
"""
import functools
import html
import json
import re
import shutil
import sys
from pathlib import Path

sys.dont_write_bytecode = True
TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
sys.path.insert(0, str(TOOLS))
import guide_format  # noqa: E402
import run_guide  # noqa: E402
MAX_VARIANTS = 5
STAGES = json.loads((TOOLS / "content" / "stages.json").read_text(encoding="utf-8"))
STAGE_OF = {t: i for i, (_, _, ts) in enumerate(STAGES) for t in ts}

# A helper header is copied into a project when the code uses one of its names.
HELPERS = {
    "alloc.h": r"\bx(malloc|calloc|realloc)\(",
    "hash_map.h": r"\b(HashMap|StrMap|MapEntry)\b",
    "heap.h": r"\b(Heap|HeapItem)\b",
    "list_node.h": r"\b(ListNode|LIST)\b",
    "tree_node.h": r"\b(TreeNode|TREE|NIL)\b",
    "util.h": r"\b(imin|imax|lmin|lmax|swap_int|cmp_int|cmp_ll|cmp_char|cmp_str|cmp_first|sort_ints|copy_ints|copy_mem|copy_str)\b",
    "vec.h": r"\b(Vec|Vec2|StrVec|StrBuf|CHECK_VEC2?(_ANY)?|CHECK_STRVEC(_ANY)?)\b",
}
HELPER_NOTES = {
    "alloc.h": "Memory allocation that stops the program when memory runs out",
    "hash_map.h": "Hash table written from scratch: buckets, chaining, resizing",
    "heap.h": "Binary heap written from scratch",
    "list_node.h": "Linked list node and helpers",
    "tree_node.h": "Binary tree node and helpers",
    "util.h": "Small helpers: min / max, comparators, copies",
    "vec.h": "Growable array and string buffer",
}
STD = [
    ("ctype.h", r"\b(is(alpha|digit|alnum|space|upper|lower|punct)|to(upper|lower))\("),
    ("float.h", r"\bDBL_(MIN|MAX|EPSILON)\b"),
    ("limits.h", r"\b(INT|ULLONG|LLONG|ULONG|LONG|UINT|CHAR)_(MIN|MAX)\b"),
    ("math.h", r"\b(sqrt|pow|floor|ceil|fabs|log|log2|log10|round|hypot|cos|sin|atan2|exp|cbrt|fmod|fmax|fmin|lround|llround)\(|\b(INFINITY|M_PI)\b"),
    ("pthread.h", r"\bpthread_"),
    ("regex.h", r"\breg(comp|exec|free|ex_t)\b"),
    ("stdbool.h", r"\b(bool|true|false)\b"),
    ("stdint.h", r"\bu?int(8|16|32|64)_t\b"),
    ("stdio.h", r"\b(s?n?printf|sscanf)\("),
    ("stdlib.h", r"\b(malloc|calloc|realloc|free|qsort|bsearch|abs|llabs|rand|srand|strtol|strtoll|atoi|NULL|size_t)\b"),
    ("string.h", r"\b(mem(cpy|set|move|cmp|chr)|str(len|cmp|ncmp|cpy|ncpy|chr|rchr|str|cat|spn|cspn|tok|pbrk))\("),
]


def snake(name):
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])", "_", name).lower()


def sections(text):
    """Splits a solution bundle at its //// markers."""
    out, name = {}, None
    for line in text.splitlines():
        m = re.fullmatch(r"//// (\w+)", line)
        if m:
            name = m.group(1)
            assert name not in out, f"section {name} appears twice"
            out[name] = []
        elif name:
            out[name].append(line)
    return {k: "\n".join(v).strip("\n") for k, v in out.items()}


def helper_headers(code):
    return [h for h, names in HELPERS.items() if re.search(names, code)]


def std_headers(code):
    return [h for h, names in STD if re.search(names, code)]


def includes(std, own):
    parts = ["\n".join(f"#include <{h}>" for h in std), "\n".join(f'#include "{h}"' for h in own)]
    return "\n\n".join(p for p in parts if p)


def strip_comments(code):
    return re.sub(r"//[^\n]*|/\*.*?\*/", "", code, flags=re.S)


@functools.cache
def load(num):
    p = json.loads((TOOLS / "content" / f"{num:04d}.json").read_text(encoding="utf-8"))
    code = sections((TOOLS / "solutions" / f"{num:04d}.c").read_text(encoding="utf-8"))
    p["file"] = snake(p["cls"])
    expected = {"h", "test"} | {v["v"] for v in p["variants"]}
    assert expected <= set(code) <= expected | {"sub"}, f"{num}: sections {sorted(code)}, expected {sorted(expected)}"
    subs = [line.split(" => ") for line in code.get("sub", "").splitlines() if line.strip()]
    used = set()
    def reword(text):
        for old, new in subs:
            if old in text:
                used.add(old)
                text = text.replace(old, new)
        return text
    p["spec"] = reword(p["spec"])
    p["h"], p["test"] = code["h"], code["test"]
    assert len(p["variants"]) <= MAX_VARIANTS
    for v in p["variants"]:
        v["name"], v["idea"], v["approach"], v["trace"] = (reword(v[k]) for k in ("name", "idea", "approach", "trace"))
        v["dir"] = f"{v['v']}-" + re.sub(r"[^a-z0-9]+", "-", v["name"].lower()).strip("-")
        v["cx"] = complexity(v)
        v["code"] = code[v["v"]]
    unused = [old for old, _ in subs if old not in used]
    assert not unused, f"{num}: sub without a match: {unused}"
    return p


def learning_order(probs):
    """Stage by stage, easy to hard, and the most frequently asked problems first within a difficulty."""
    level = {"Easy": 0, "Medium": 1, "Hard": 2}
    return sorted(probs, key=lambda p: (STAGE_OF[p["topic"]], level[p["diff"]], -p["companies"], p["num"]))


def dir_name(p):
    return f"{p['num']:04d}-{p['slug']}"


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(text if isinstance(text, bytes) else (text.strip("\n") + "\n").encode("utf-8"))


def inline_md(t):
    t = html.escape(t, quote=False)
    t = re.sub(r"`([^`]+)`", r"<code>\1</code>", t)
    t = re.sub(r"\*\*(.+?)\*\*", r"<strong>\1</strong>", t)
    t = re.sub(r"\[([^\]]+)\]\(([^)]+)\)", r'<a href="\2">\1</a>', t)
    return t


def md_to_html(text):
    """Small Markdown subset: headings, fenced code, bullet/numbered lists, bold, inline code, paragraphs."""
    out, para, lst, code = [], [], None, None
    def flush():
        nonlocal para, lst
        if para:
            out.append("<p>" + inline_md(" ".join(para)) + "</p>")
            para = []
        if lst:
            tag = lst[0]
            out.append(f"<{tag}>" + "".join(f"<li>{inline_md(i)}</li>" for i in lst[1]) + f"</{tag}>")
            lst = None
    for line in text.strip().splitlines():
        if code is not None:
            if line.strip().startswith("```"):
                out.append("<pre><code>" + html.escape("\n".join(code)) + "</code></pre>")
                code = None
            else:
                code.append(line)
            continue
        s = line.strip()
        if s.startswith("```"):
            flush(); code = []
        elif not s:
            flush()
        elif s.startswith("#"):
            flush(); lvl = len(s) - len(s.lstrip("#")); out.append(f"<h{lvl + 1}>{inline_md(s[lvl:].strip())}</h{lvl + 1}>")
        elif re.match(r"^[*-] ", s):
            if para: out.append("<p>" + inline_md(" ".join(para)) + "</p>"); para = []
            if not lst or lst[0] != "ul": flush(); lst = ("ul", [])
            lst[1].append(s[2:])
        elif re.match(r"^\d+\. ", s):
            if para: out.append("<p>" + inline_md(" ".join(para)) + "</p>"); para = []
            if not lst or lst[0] != "ol": flush(); lst = ("ol", [])
            lst[1].append(re.sub(r"^\d+\. ", "", s))
        elif lst and line.startswith("  "):
            lst[1][-1] += " " + s
        else:
            if lst: flush()
            para.append(s)
    flush()
    return "\n".join(out)


def complexity(v):
    def grab(kind):
        m = re.search(kind + r":\s*\*\*(.+?)\*\*\s*(?:[—–-]+\s*(.*))?", v["approach"])
        return (m.group(1).strip(), (m.group(2) or "").strip()) if m else ("?", "")
    (t, tw), (s, sw) = grab("Time"), grab("Space")
    assert "?" not in (t, s), f"complexity missing: {v['name']}"
    return {"time": t, "timeWhy": tw, "space": s, "spaceWhy": sw, "tc": v["tc"], "sc": v["sc"]}


def variant_nav(vs, cur):
    if len(vs) == 1:
        return ""
    links = "".join(
        f'<a class="{"on" if v["v"] == cur["v"] else ""}" href="../../{v["dir"]}/animation/index.html">{v["v"]} · {html.escape(v["name"])}</a>'
        for v in vs)
    return f'<nav class="variants" aria-label="Solution variants">{links}</nav>'


def compare_table(vs, cur):
    if len(vs) == 1:
        return ""
    rows = "".join(
        f'<tr class="{"on" if v["v"] == cur["v"] else ""}"><td><a href="../../{v["dir"]}/animation/index.html">{v["v"]}</a></td>'
        f'<td>{html.escape(v["name"])}</td><td><code>{html.escape(v["cx"]["time"])}</code></td><td><code>{html.escape(v["cx"]["space"])}</code></td></tr>'
        for v in vs)
    return f'<div class="card md" style="margin-top:18px"><h3>All variants of this problem</h3><table class="cmp"><tr><th>Version</th><th>Approach</th><th>Time</th><th>Space</th></tr>{rows}</table></div>'


def animation_html(p, vs, v, solution_src):
    css = (TOOLS / "engine" / "animator.css").read_text()
    js = (TOOLS / "engine" / "animator.js").read_text()
    cx = v["cx"]
    meta = {"num": p["num"], "title": p["title"], "idea": v["idea"], **cx}
    title = html.escape(p["title"])
    vlabel = f'<span class="vtag">{v["v"]} · {html.escape(v["name"])}</span>'
    return f"""<!DOCTYPE html>
<html lang="en" data-theme="dark">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{p['num']}. {title} ({v['v']}) · Animated walkthrough</title>
<style>
{css}</style>
</head>
<body>
<header>
  <div class="hwrap">
    <span class="hnum">#{p['num']}</span><h1>{title}</h1><span class="badge {p['diff']}">{p['diff']}</span><span class="topic">{html.escape(p['topic'])}</span>{vlabel}
    <span class="spacer"></span>
    <a class="lc" href="https://leetcode.com/problems/{p['slug']}/" target="_blank" rel="noopener">LeetCode ↗</a>
    <div class="themes" role="group" aria-label="Theme"><button data-theme="light">☀ Light</button><button data-theme="medium">◐ Medium</button><button data-theme="dark">☾ Dark</button></div>
  </div>
  <nav class="tabs">
    <button data-tab="problem" class="on"><span class="n">1</span>Problem</button>
    <button data-tab="walk"><span class="n">2</span>Walkthrough</button>
    <button data-tab="cx"><span class="n">3</span>Complexity</button>
    <span class="spacer"></span>{variant_nav(vs, v)}
  </nav>
</header>
<main>
  <section class="tab on" id="tab-problem">
    <div class="two">
      <div class="card md">{md_to_html(p['spec'])}</div>
      <div>
        <div class="card md">
          <h3>💡 Key idea ({v['v']} · {html.escape(v['name'])})</h3>
          <div class="idea">{html.escape(v['idea'])}</div>
          {md_to_html(v['approach'])}
          <div class="chips"><span class="chip">⏱ {html.escape(cx['time'])}</span><span class="chip">🧠 {html.escape(cx['space'])}</span><span class="chip">🎬 <span id="scount"></span>&nbsp;scenarios</span></div>
          <button class="cta" data-goto="walk">▶ Start the animated walkthrough</button>
        </div>
      </div>
    </div>
  </section>

  <section class="tab" id="tab-walk">
    <div class="scen" id="scen"></div>
    <section id="stage" aria-live="polite"></section>
    <div class="narr" id="narr"><span class="spk">🔊</span><span id="say"></span></div>
    <div id="controls">
      <button id="first" title="First step">⏮</button>
      <button id="prev" title="Previous step (←)">◀</button>
      <button id="play" class="primary" title="Play / pause (space)">▶ Play</button>
      <button id="next" title="Next step (→)">▶</button>
      <button id="last" title="Last step">⏭</button>
      <select id="speed" title="Speed"><option value="0.75">0.75×</option><option value="1" selected>1×</option><option value="1.25">1.25×</option><option value="1.5">1.5×</option><option value="2">2×</option></select>
      <button id="voiceOn" class="toggle on" aria-pressed="true" title="Turn spoken narration on or off (N)">🔊 Narration on</button>
      <select id="voice" title="Narrator voice (Amy unless you choose another; female voices marked ♀)"></select>
      <span id="counter"></span>
    </div>
    <div id="timeline" title="Jump to a step"></div>
    <div class="legend"><span style="--c:var(--cur)">current</span><span style="--c:var(--sel)">selected / window</span><span style="--c:var(--ok)">done / match</span><span style="--c:var(--bad)">rejected</span><span style="--c:var(--alt)">special</span></div>
    <div class="kbd"><kbd>Space</kbd> play/pause · <kbd>←</kbd> <kbd>→</kbd> step · <kbd>1</kbd>–<kbd>9</kbd> pick scenario · <kbd>N</kbd> narration on/off</div>
    <details class="code card"><summary>📄 C solution ({v['v']})</summary><pre class="src"><code id="srccode">{html.escape(solution_src)}</code></pre></details>
  </section>

  <section class="tab" id="tab-cx">
    <div class="cxgrid" id="cx-cards"></div>
    {compare_table(vs, v)}
    <div class="card md" style="margin-top:18px"><h3>How the cost adds up</h3>{md_to_html(v['approach'])}</div>
  </section>
</main>
<script src="https://jk-boot-up.github.io/voice/amy.js"></script>
<script src="https://jk-boot-up.github.io/player/player.js"></script>
<script>
window.PROBLEM = {json.dumps(meta)};
{js}</script>
<script>
function trace(A) {{
{v['trace'].strip()}
}}
</script>
</body>
</html>
"""


def header_file(p):
    guard = p["file"].upper() + "_H"
    code = strip_comments(p["h"])
    std = [h for h in std_headers(code) if h != "stdlib.h" or "size_t" in code]
    inc = includes(std, helper_headers(code))
    return f"#ifndef {guard}\n#define {guard}\n\n{inc + chr(10) * 2 if inc else ''}{p['h']}\n\n#endif"


def source_file(p, v):
    code = strip_comments(v["code"])
    return f'#include "{p["file"]}.h"\n\n{includes(std_headers(code), helper_headers(code))}'.rstrip() + f"\n\n{v['code']}"


def test_file(p):
    names = re.findall(r"^TEST\((\w+)\)", p["test"], re.M)
    assert names, f"{p['num']}: no tests"
    own = [f"{p['file']}.h"] + helper_headers(strip_comments(p["test"])) + ["test.h"]
    runs = "\n".join(f"    RUN({n});" for n in names)
    return f"{includes([], own)}\n\n{p['test']}\n\nint main(void) {{\n{runs}\n    return test_failures != 0;\n}}"


def makefile(p):
    name = p["file"]
    return f"""# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_{name}: tests/test_{name}.c src/{name}.c $(wildcard src/*.h tests/*.h)
\t@mkdir -p build
\t$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/{name}.c tests/test_{name}.c -lm -o $@

.PHONY: test clean
test: build/test_{name}
\t./build/test_{name}

clean:
\trm -rf build
"""


def variants_table(p):
    rows = "\n".join(
        f"| [{v['dir']}]({v['dir']}/README.md) | {v['name']} | `{v['cx']['time']}` | `{v['cx']['space']}` | [▶ animation]({v['dir']}/animation/index.html) |"
        for v in p["variants"])
    return "| Project | Approach | Time | Space | Animation |\n|---------|----------|------|-------|-----------|\n" + rows


def problem_readme(p):
    many = len(p["variants"]) > 1
    return f"""# {p['num']}. {p['title']}

**Difficulty:** {p['diff']} &nbsp;|&nbsp; **Topic:** {p['topic']} &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/{p['slug']}/)

## Problem

{p['spec']}

## Solutions

{"Each folder below is a separate, self-contained C project, ordered from the simplest idea to the most efficient one." if many else "The folder below is a self-contained C project."}
Open any of them on its own: it has its own Makefile, README, tests and animation, and a step-by-step guide on how to
run it (`HOW_TO_RUN.md`, `.html` and `.pdf`).

{variants_table(p)}
"""


def variant_readme(p, v, helpers):
    others = [o for o in p["variants"] if o is not v]
    see_also = ("\n## Other approaches\n\n" + "\n".join(f"* [{o['dir']}](../{o['dir']}/README.md): {o['name']} (`{o['cx']['time']}` time, `{o['cx']['space']}` space)" for o in others) + "\n") if others else ""
    rows = "".join(f"| `src/{h}` | {HELPER_NOTES[h]} |\n" for h in helpers)
    return f"""# {p['num']}. {p['title']} — {v['v']}: {v['name']}

**Difficulty:** {p['diff']} &nbsp;|&nbsp; **Topic:** {p['topic']} &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/{p['slug']}/)

## Problem

{p['spec']}

## Approach: {v['name']}

> {v['idea']}

{v['approach']}

## Project layout

| Path | Contents |
|------|----------|
| `src/{p['file']}.h` | Interface, with who frees what |
| `src/{p['file']}.c` | Solution |
{rows}| `tests/test_{p['file']}.c` | Tests |
| `tests/test.h`, `tests/mem_check.h` | Tiny test framework and leak check |
| `animation/index.html` | Animated walkthrough with spoken narration |
| `HOW_TO_RUN.md`, `.html`, `.pdf` | How to run this project, step by step |

## Build and test

Step-by-step guide: [Markdown](HOW_TO_RUN.md), [HTML](HOW_TO_RUN.html) or [PDF](HOW_TO_RUN.pdf).

This folder is a standalone project. It needs only `make` and a C11 compiler (GCC or Clang).

```bash
make test
```

The tests run with the address and undefined-behaviour sanitizers, and fail if the code leaks memory.

## Animation

Open [`animation/index.html`](animation/index.html) in a browser. It has three tabs:

* **Problem:** the statement and the key idea.
* **Walkthrough:** pick a scenario and press **Play**. Each step is animated and read aloud by your browser's speech
  engine (use the 🔊 *Narration* button to turn the voice on or off; Amy reads unless you choose another voice from the list). Keys: space = play/pause, ← / → = step, 1–9 = scenario.
* **Complexity:** time and space cost, plotted against the common growth curves{", and compared with the other approaches" if others else ""}.

Switch between Light, Medium and Dark themes in the header.
{see_also}"""


def generate_problem(p):
    d = ROOT / dir_name(p)
    if d.exists():
        shutil.rmtree(d)
    header, test = header_file(p), test_file(p)
    for v in p["variants"]:
        vd, source = d / v["dir"], source_file(p, v)
        helpers = helper_headers(strip_comments(p["h"] + v["code"] + p["test"]))
        if "alloc.h" not in helpers and any('"alloc.h"' in (TOOLS / "helpers" / h).read_text() for h in helpers):
            helpers.insert(0, "alloc.h")
        write(vd / "src" / f"{p['file']}.h", header)
        write(vd / "src" / f"{p['file']}.c", source)
        for h in helpers:
            shutil.copy(TOOLS / "helpers" / h, vd / "src" / h)
        write(vd / "tests" / f"test_{p['file']}.c", test)
        for h in ("test.h", "mem_check.h"):
            shutil.copy(TOOLS / "harness" / h, vd / "tests" / h)
        write(vd / "Makefile", makefile(p))
        write(vd / ".gitignore", "build/")
        write(vd / "README.md", variant_readme(p, v, helpers))
        write(vd / "animation/index.html", animation_html(p, p["variants"], v, source))
        for name, text in guide_format.files(run_guide.variant_guide(p, v, dir_name(p))).items():
            write(vd / name, text)
    write(d / "README.md", problem_readme(p))


def inline_html(text):
    """Code, bold and links of one line of the guide."""
    parts = re.split(r"`([^`]*)`", text)
    for i, part in enumerate(parts):
        part = html.escape(part)
        if i % 2:
            parts[i] = f"<code>{part}</code>"
        else:
            parts[i] = re.sub(r"\*\*(.+?)\*\*", r"<strong>\1</strong>", re.sub(r"\[([^]]*)\]\(([^)]*)\)", r'<a href="\2">\1</a>', part))
    return "".join(parts)


def guide_html(text):
    """Turns the few kinds of Markdown blocks that the guide uses into HTML."""
    out = []
    for block in re.findall(r"^```.*?^```$|(?:^(?!```)[^\n]+\n?)+", text, re.S | re.M):
        lines = block.strip().split("\n")
        if lines[0].startswith("```"):
            out.append(f"<pre><code>{html.escape(chr(10).join(lines[1:-1]))}</code></pre>")
        elif m := re.match(r"(#+) (.*)", lines[0]):
            level, title = len(m[1]), m[2]
            anchor = re.sub(r"[^a-z0-9 -]", "", title.lower()).replace(" ", "-")
            out.append(f'<h{level} id="{anchor}">{inline_html(title)}</h{level}>')
        elif lines[0].startswith("|"):
            head, *rows = [[c.strip() for c in line.strip("|").split("|")] for line in lines if not line.startswith("|-")]
            out.append("<table><thead><tr>" + "".join(f"<th>{inline_html(c)}</th>" for c in head) + "</tr></thead><tbody>"
                       + "".join("<tr>" + "".join(f"<td>{inline_html(c)}</td>" for c in r) + "</tr>" for r in rows) + "</tbody></table>")
        elif m := re.match(r"(\d+)\. ", lines[0]):
            items = "".join(f"<li>{inline_html(i)}</li>" for i in re.split(r"(?:^|\n)\d+\. ", "\n".join(lines))[1:])
            out.append(f'<ol start="{m[1]}">{items}</ol>')
        else:
            out.append(f"<p>{inline_html(' '.join(lines))}</p>")
    return "\n".join(out)


def generate_guide(probs):
    """RUNNING.md and RUNNING.html: how to run every project. tools/make_pdf.js prints the PDF from the HTML."""
    text = (TOOLS / "engine" / "running_template.md").read_text(encoding="utf-8")
    text = text.replace("__PROBLEMS__", f"{len(probs):,}").replace("__VARIANTS__", f"{sum(len(p['variants']) for p in probs):,}")
    md, page = [], []
    for p in sorted(probs, key=lambda p: p["num"]):
        d = dir_name(p)
        commands = [(v, f"(cd {d}/{v['dir']} && make test)") for v in p["variants"]]
        md.append(f"**{p['num']}. {p['title']}**\n\n```bash\n" + "\n".join(c for _, c in commands) + "\n```")
        page.append(f'<div class="p"><h3>{p["num"]}. {html.escape(p["title"])}</h3>' + "".join(
            f'<div class="v"><a href="{d}/{v["dir"]}/animation/index.html">{v["v"]} · {html.escape(v["name"])}</a><code>{html.escape(c)}</code></div>'
            for v, c in commands) + "</div>")
    write(ROOT / "RUNNING.md", text.replace("__PROJECTS__", "\n\n".join(md)))
    template = (TOOLS / "engine" / "running_template.html").read_text(encoding="utf-8")
    write(ROOT / "RUNNING.html", template.replace("__GUIDE__", guide_html(text.replace("__PROJECTS__", ""))).replace("__PROJECTS__", "\n".join(page)))


def generate_root(probs):
    ordered = learning_order(probs)
    data = [{"i": i, "num": p["num"], "title": p["title"], "diff": p["diff"], "topic": p["topic"], "dir": dir_name(p),
             "stage": STAGE_OF[p["topic"]], "companies": p["companies"],
             "versions": [{"v": v["v"], "dir": v["dir"], "name": v["name"], "time": v["cx"]["time"], "space": v["cx"]["space"]} for v in p["variants"]]}
            for i, p in enumerate(ordered, 1)]
    page = (TOOLS / "engine" / "index_template.html").read_text(encoding="utf-8")
    write(ROOT / "index.html", page.replace("__DATA__", json.dumps(data)).replace("__STAGES__", json.dumps([s[:2] for s in STAGES])))
    head = ("| # | LeetCode | Problem | Difficulty | Companies | Approaches (time, space) |\n"
            "|---|----------|---------|------------|-----------|--------------------------|")
    rows, stage = [], -1
    for i, p in enumerate(ordered, 1):
        if STAGE_OF[p["topic"]] != stage:
            stage = STAGE_OF[p["topic"]]
            rows.append(f"\n### Stage {stage + 1}: {STAGES[stage][0]}\n\n{STAGES[stage][1]}\n\n{head}")
        d = dir_name(p)
        links = "<br>".join(f"[{v['dir']}]({d}/{v['dir']}/README.md) · [▶]({d}/{v['dir']}/animation/index.html) (`{v['cx']['time']}`, `{v['cx']['space']}`)" for v in p["variants"])
        rows.append(f"| {i} | {p['num']} | [{p['title']}]({d}/README.md) | {p['diff']} | {p['companies'] or '–'} | {links} |")
    readme = (TOOLS / "engine" / "readme_template.md").read_text(encoding="utf-8")
    write(ROOT / "README.md", readme.replace("__PROBLEMS__", str(len(probs))).replace("__VARIANTS__", str(sum(len(p["variants"]) for p in probs))).replace("__TABLE__", "\n".join(rows)))
    shutil.copy(TOOLS / "engine" / "root.mk", ROOT / "Makefile")
    write(ROOT / ".gitignore", "build/\n__pycache__/\n.DS_Store")
    write(ROOT / ".gitattributes", "*.pdf binary")


def main():
    done = sorted(int(f.stem) for f in (TOOLS / "solutions").glob("*.c"))
    only = [int(a) for a in sys.argv[1:]] or done
    for num in only:
        generate_problem(load(num))
    probs = []
    for n in done:
        try:
            probs.append(load(n))
        except AssertionError as e:
            print("left out of the index:", e, file=sys.stderr)
    generate_root(probs)
    generate_guide(probs)
    print(f"generated {len(only)} of {len(done)} problems, {sum(len(p['variants']) for p in probs)} variants in all")


if __name__ == "__main__":
    main()
