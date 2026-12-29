#!/usr/bin/env python3
"""Imports statements, explanations and animation traces from the Java collection into tools/content/NNNN.json.

Only needed when the Java collection changes:  python3 tools/import_content.py /path/to/gradle-java
Everything language-specific (solutions and tests) is left out; the C code lives in tools/solutions/NNNN.c.
"""
import json
import re
import sys
from pathlib import Path

sys.dont_write_bytecode = True
OUT = Path(__file__).resolve().parent / "content"

# Java names in the explanations -> what the C version uses. Per-problem wording goes in a "//// sub" section.
WORDS = [
    (r"We use our own `MyHashMap` \(bucket array \+ chaining\)", "We use our own `HashMap` (bucket array + chaining)"),
    (r"`MyHashMap<[^`]*>`", "`HashMap`"), (r"\bMyHashMap\b", "HashMap"), (r"\bMyHashSet\b", "HashMap"),
    (r"`StringBuilder`", "string buffer"), (r"\bStringBuilder\b", "StrBuf"), (r"\bArrayList\b", "Growable array"),
    (r"`Arrays\.sort`", "`qsort`"), (r"`Arrays\.sort\([^`]*\)`", "`qsort`"), (r"`System\.arraycopy`", "`memmove`"),
    (r"\bInteger\.MIN_VALUE\b", "INT_MIN"), (r"\bInteger\.MAX_VALUE\b", "INT_MAX"), (r"`MAX_VALUE`", "`INT_MAX`"),
    (r"\bboolean\b", "bool"), (r"`long`", "`long long`"),
    # null in a tree such as [1,null,2] stays
    (r"(?<![\[,])\bnull\b(?![,\]])|(?<=\[)null(?= )", "NULL"),
    (r"\b([Aa]ll other|[Tt]he other|[Ee]very|[Ee]ach|[Ss]ingle|One|[Cc]all the|The|Library) method(s?)\b", r"\1 function\2"),
    (r"\b([Tt]he|an O\(n\)) constructor\b", r"\1 create function"),
]


# In the animation traces, which are JavaScript, only the labels change.
NAME_WORDS = [(r"\bStringBuilder\b", "string buffer"), (r"\bTreeSet\b", "a sorted array")]
TRACE_WORDS = [(r"\bMyHash(Map|Set)\b", "HashMap"), (r"\bArrayList\b", "growable array"), (r"\b([Tt]he) constructor\b", r"\1 create function")]


def to_c(text, words=WORDS):
    for pattern, word in words:
        text = re.sub(pattern, word, text)
    return text


def main():
    source = Path(sys.argv[1]).resolve() / "tools"
    sys.path.insert(0, str(source))
    import generate as java  # the Java collection's own generator
    problems = java.load_problems()
    for order, p in enumerate(problems):
        item = {k: p[k] for k in ("num", "slug", "title", "diff", "topic", "cls")}
        item["order"] = order
        item["companies"] = java.COMPANIES.get(p["num"], 0)
        item["spec"] = to_c(p["spec"].strip())
        item["variants"] = [
            {"v": v["v"], "name": to_c(v["name"], NAME_WORDS), "idea": to_c(v["idea"]), "approach": to_c(v["approach"].strip()),
             "tc": v["cx"]["tc"], "sc": v["cx"]["sc"], "trace": to_c(v["trace"].strip(), TRACE_WORDS)}
            for v in java.variants(p)]
        (OUT / f"{p['num']:04d}.json").write_text(json.dumps(item, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
    (OUT / "stages.json").write_text(json.dumps(java.STAGES, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
    print(f"imported {len(problems)} problems")


if __name__ == "__main__":
    main()
