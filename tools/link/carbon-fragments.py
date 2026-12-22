#!/usr/bin/env python3
"""Put the CarbonLib names of imports.json into the fragments of CarbonLib.

    python3 carbon-fragments.py imports.json CARBONLIB

The CarbonLib file holds more than one code fragment, each with its own
name: "CarbonLib", "Apple;Carbon;Multimedia" (QuickTime),
"Apple;Carbon;Networking" (Open Transport) and "QuickTimeLib". A
program imports each name from the fragment that exports it. The
CarbonLib stub library of Universal Interfaces 3.4.2 gives the names
(CarbonLib 1.6), but not their fragments.

CARBONLIB is a CarbonLib file whose resource fork is in CARBONLIB:rsrc
or CARBONLIB/..namedfork/rsrc, for example
/System/Library/CFMSupport/CarbonLib of Mac OS X 10.4. The script reads
the fragment of each name from it, and writes imports.json again with
one entry for each fragment. It keeps the names of imports.json: a
newer CarbonLib exports more names, which CarbonLib 1.6 does not have.
A name that CARBONLIB does not export stays in "CarbonLib".

The output keeps only names; no code or data of CarbonLib is used.
"""
import importlib.util
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

# The fragments of CarbonLib that a program can import from, the main
# fragment first. Programs do not import QuickTimeLib from CarbonLib.
FRAGMENTS = ["CarbonLib", "Apple;Carbon;Multimedia", "Apple;Carbon;Networking"]


def load_exports_module():
    """Load macos-exports.py, which reads 'cfrg' resources and PEF files."""
    spec = importlib.util.spec_from_file_location(
        "macos_exports", os.path.join(HERE, "macos-exports.py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def fragment_of_names(path):
    """Return {name: fragment} for the fragments in FRAGMENTS of the
    CarbonLib file at path."""
    me = load_exports_module()
    data = open(path, "rb").read()
    rsrc = me.read_fork(path)
    where = {}
    for cfrg in me.resources(rsrc, b"cfrg").values():
        for name, usage, loc, offset, length in me.cfrg_members(cfrg):
            # Only import libraries (usage 0) in the data fork (loc 1).
            if usage != 0 or loc != 1 or name not in FRAGMENTS:
                continue
            pef = data[offset:offset + length] if length else data[offset:]
            for sym, _cls in me.pef_exports(pef):
                where.setdefault(sym, name)
    if not where:
        sys.exit(f"carbon-fragments: {path} has no CarbonLib fragments")
    return where


def main():
    """Read imports.json and CarbonLib, and write imports.json again."""
    out, carbonlib = sys.argv[1:3]
    libs = json.load(open(out, encoding="utf-8"))
    where = fragment_of_names(carbonlib)

    # Collect every name of the CarbonLib entries, whatever their key.
    names = {"func": set(), "data": set()}
    for lib in [n for n in libs if n in FRAGMENTS]:
        entry = libs.pop(lib)
        for kind in names:
            names[kind] |= set(entry[kind])

    # Put each name in the fragment that exports it.
    for frag in FRAGMENTS:
        libs[frag] = {"func": [], "data": [], "weak": True}
    for kind, group in names.items():
        for n in sorted(group):
            libs[where.get(n, "CarbonLib")][kind].append(n)

    with open(out, "w", encoding="utf-8") as f:
        json.dump(libs, f, separators=(",", ":"), sort_keys=True)
    for frag in FRAGMENTS:
        print(f"{frag}: {len(libs[frag]['func']) + len(libs[frag]['data'])} names",
              file=sys.stderr)


if __name__ == "__main__":
    main()
