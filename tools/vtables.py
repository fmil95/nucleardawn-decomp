#!/usr/bin/env python3
"""Move every vtable behind the code of its class.

    cc1plus ... | tools/vtables.py | maspsx ...

Our cc1plus 2.8.0 writes all the vtables at the end of the file. In the enemy sources of
the game each one directly follows the last member function of its class, so its place in
.rodata is behind the jump tables of that function. No option we tried makes the compiler do this;
the original one was probably a slightly different build.
"""

import os
import re
import sys

text = sys.stdin.read()
# Inline functions that the source file defines behind their class; they come behind the vtable
source = open(sys.argv[1]).read() if len(sys.argv) > 1 else ""
inlines = {f"{name}__{len(cls)}{cls}" for cls, name in re.findall(r"^inline .*?(\w+)::(\w+)\(", source, flags=re.M)}
# The same for the ones that config/inline_order.txt puts behind the rest of the file
deferred = set()
if len(sys.argv) > 1:
    for line in open("config/inline_order.txt"):
        path, _, names = line.partition(":")
        if path == sys.argv[1]:
            deferred |= {n for n in names.split() if not n.startswith(("_._", "!"))}
VTABLE = re.compile(r"\t\.globl\t_vt\.(\w+)\n(?:\t\.rdata\n)?(?:\t\.align\t\d+\n)?_vt\.\1:\n(?:\t\.(?:half|word)\t.*\n)+")
tables = list(VTABLE.finditer(text))
for m in tables:
    text = text.replace(m[0], "")
if tables and os.environ.get("MOVE_VTABLES") == "2":
    # They are together, right before the functions that come behind the rest of the file
    start = min(text.index(f"\t.ent\t{n}\n") for n in deferred if f"\t.ent\t{n}\n" in text)
    end = text.rindex("\t.end\t", 0, start)
    end = text.index("\n", end) + 1
    text = text[:end] + "\t.rdata\n" + "".join(m[0].replace("\t.rdata\n", "") for m in tables) + "\t.text\n" + text[end:]
    tables = []
elif tables and len(os.environ.get("MOVE_VTABLES", "")) > 1:
    # They are together behind the function with this name
    end = re.search(rf"^\t\.end\t(?:__maspsx_include_asm_hack_)?{os.environ['MOVE_VTABLES']}\n", text, flags=re.M).end()
    text = text[:end] + "\t.rdata\n" + "".join(m[0].replace("\t.rdata\n", "") for m in tables) + "\t.text\n" + text[end:]
    tables = []
for m in tables:
    # Inline functions come last, starting with the destructors; they don't count
    dtor = re.search(r"^\t\.ent\t_\._\w+\n", text, flags=re.M)
    code = text[:dtor.start()] if dtor else text
    member = re.compile(rf"^\t\.end\t(?:__maspsx_include_asm_hack_)?(?!__|_\._)\w+__{m[1]}\w*\n", flags=re.M)
    # A class can also be behind the destructors of the others
    ends = list(member.finditer(code)) or list(member.finditer(text))
    ends = [e for e in ends if not any(i in e[0] for i in inlines)]
    ends = [e for e in ends if not any(i in e[0] for i in deferred)] or ends
    if not ends:
        sys.exit(f"vtables.py: {m[1]} has no member function in this file")
    end = ends[-1].end()
    table = m[0].replace("\t.rdata\n", "")
    text = text[:end] + "\t.rdata\n" + table + "\t.text\n" + text[end:]
sys.stdout.write(text)
