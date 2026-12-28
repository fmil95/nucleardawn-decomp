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
    0x027F: 0x4A480012,  # rtv0tr
    0x033F: 0x4A498012,  # rtirtr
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
    return "\tnop\n\tnop\n\t.word\t0x%08X" % COMMANDS[code]


sys.stdout.write(re.sub(r"^\s*nop\s*;\s*nop\s*;\s*\.word\s+(0x[0-9a-f]+)", command, sys.stdin.read(), flags=re.M))
