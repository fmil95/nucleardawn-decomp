#!/usr/bin/env python3
"""Replace the GTE placeholders of inline_c.h with the real commands, like DMPSX of the SDK did.

    cc1plus ... | tools/dmpsx.py | maspsx ...
"""

import re
import sys

COMMANDS = {
    0x007F: 0x4A180001,  # rtps
    0x00BF: 0x4A280030,  # rtpt
    0x01FF: 0x4A49E012,  # rtir
    0x023F: 0x4A41E012,  # rtir_sf0
    0x027F: 0x4A480012,  # rtv0tr
    0x033F: 0x4A498012,  # rtirtr
    0x0E3F: 0x4A780010,  # dpcs
    0x0F7F: 0x4AC8041E,  # ncs
    0x0FBF: 0x4AD80420,  # nct
    0x107F: 0x4B08041B,  # nccs
    0x10BF: 0x4B18043F,  # ncct
    0x117F: 0x4B400006,  # nclip
    0x11BF: 0x4B58002D,  # avsz3
    0x11FF: 0x4B68002E,  # avsz4
}


def command(m: re.Match) -> str:
    code = int(m[1], 16)
    if code & 0x3F != 0x3F or code > 0x1FFF:
        return m[0]
    if code not in COMMANDS:
        sys.exit(f"dmpsx.py: unknown GTE placeholder {code:#x}; add it to COMMANDS")
    return ("\tnop\n\tnop\n" if m[0].lstrip().startswith("nop") else "") + "\t.word\t0x%08X" % COMMANDS[code]


def add_delays(text: str) -> str:
    """The assembler of the SDK waits when the instruction after a mfc2 uses its register"""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        m = re.match(r"\s*mfc2\s+(\$\d+),\s*\$\d+$", line)
        if m is None:
            continue
        for following in lines[i + 1 :]:
            code = following.split("#")[0].strip()
            if code == "" or code.startswith("."):
                continue
            if re.search(re.escape(m[1]) + r"\b", code) and not code.endswith(":"):
                lines[i] += "\n\tnop"
            break
    return "\n".join(lines)


# the _b macros, such as gte_rtpt_b, do not wait first
text = re.sub(r"^[ \t]*(?:nop\s*;\s*nop\s*;\s*)?\.word\s+(0x[0-9a-f]{8})\b", command, sys.stdin.read(), flags=re.M)
sys.stdout.write(add_delays(text))
