#!/usr/bin/env python3
"""Print a C file that checks the size of every record whose definition
gives one (`size:` in defs/). tests/run.sh compiles it for both CPUs.

    python3 tests/defsizes.py [--carbon]

With --carbon, check the records of defs/carbon/ instead, for a Carbon
program on PowerPC (TARGET_API_MAC_CARBON=1)."""
import os
import sys

import yaml

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
print("#include <Multiverse.h>")
# The headers that Multiverse.h leaves out (tools/gen-headers.py
# STANDALONE).
for f in sorted(os.listdir(os.path.join(root, "include", "mv"))):
    if not f.endswith(".h"):
        continue
    if f'"mv/{f}"' not in open(os.path.join(root, "include", "Multiverse.h")).read():
        print(f'#include <mv/{f}>')
carbon = "--carbon" in sys.argv


def records(sub, wanted):
    """Give (name, size, file) for each record of defs/SUB with a size.

    wanted: a function of the item's api ("", "classic" or "carbon")
    that tells if the item is for this kind of program."""
    defs = os.path.join(root, "defs", sub)
    for f in sorted(os.listdir(defs)):
        if not f.endswith(".yaml") or f == "MPW.yaml":  # MPW.h is separate
            continue
        for it in yaml.safe_load(open(os.path.join(defs, f))) or []:
            if it.get("only-for") or it.get("not-for"):
                continue
            if not wanted(str(it.get("api", "")).lower()):
                continue
            for kind in ("struct", "union"):
                v = it.get(kind)
                if isinstance(v, dict) and v.get("name") and v.get("size"):
                    yield v["name"], v["size"], f


if carbon:
    # A Carbon program also has the items of defs/ marked api: carbon.
    found = list(records("carbon", lambda api: True)) + \
        list(records("", lambda api: api == "carbon"))
else:
    found = records("", lambda api: api != "carbon")
for name, size, f in found:
    print(f"_Static_assert(sizeof({name}) == {size}, \"{name} ({f})\");")
