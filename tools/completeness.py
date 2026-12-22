#!/usr/bin/env python3
"""Measure how much of the classic Mac OS API the SDK declares.

    python3 tools/completeness.py    # write docs/completeness.md,
                                     # docs/carbon-completeness.md and README.md

The reference is the set of names that Apple's stub libraries for
PowerPC export (Universal Interfaces 3.4.2, the last classic Mac OS
interfaces). tools/link/imports.json holds those names, one list for each
shared library. Libraries in EXCLUDED are not in the reference.

Private names (PRIVATE) are not in the reference.

A symbol is declared when the headers, compiled for PowerPC by clang
(CLANG, default clang), declare a function or variable with that name,
or define a function-like macro with that name. The tool writes
docs/completeness.md and the "Completeness:" line of README.md.

The Carbon score is separate: its reference is the names that the
fragments of CarbonLib export (CARBON), and a name counts when the
headers declare it with TARGET_API_MAC_CARBON=1. The tool writes
docs/carbon-completeness.md and the "Carbon completeness:" line of
README.md. The Carbon score does not change the classic score.
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
IMPORTS = os.path.join(HERE, "link", "imports.json")

# Libraries that are not part of the classic Toolbox API, with the reason.
EXCLUDED = {
    "Apple;Carbon;Multimedia": "Carbon (CarbonLib), a different API "
                               "([Carbon completeness](carbon-completeness.md))",
    "Apple;Carbon;Networking": "Carbon (CarbonLib), a different API "
                               "([Carbon completeness](carbon-completeness.md))",
    "CarbonLib": "Carbon (CarbonLib), a different API "
                 "([Carbon completeness](carbon-completeness.md))",
    "MathLib": "the C math library; the SDK uses its own C library (picolibc)",
}


# The fragments of CarbonLib (tools/link/carbon-fragments.py), the
# reference of the Carbon score.
CARBON = ["CarbonLib", "Apple;Carbon;Multimedia", "Apple;Carbon;Networking"]


# Names that are not part of the C API: names that end in "Priv" (private
# to Apple's software), names that start with "_" (internal symbols) and
# names that contain "__" (C++ member functions, which a C header cannot
# declare by name). They are not in the reference.
PRIVATE = re.compile(r"Priv$|^_|__")


def reference(libs=None):
    """Return {library: set of public symbol names} for the libraries in
    libs, or for all libraries but those in EXCLUDED."""
    imports = json.load(open(IMPORTS))
    return {lib: {n for n in set(d["func"]) | set(d["data"]) if not PRIVATE.search(n)}
            for lib, d in imports.items()
            if (lib in libs if libs else lib not in EXCLUDED)}


def declared_in(defines, include_carbon_only=True):
    """Return the names that the headers declare for PowerPC with defines.

    include_carbon_only: false to leave out the names that only the Carbon
    interfaces (include/mv/carbon/, include/CoreFoundation/,
    include/ImageCapture/ and include/DVComponentGlue/) declare."""
    clang = os.environ.get("CLANG", "clang")
    args = [clang, "--target=powerpc-apple-macos9", "-I" + os.path.join(ROOT, "include"),
            "-isystem", os.path.join(ROOT, "tests", "libc"),
            "-Wno-everything"] + defines + [os.path.join(ROOT, "tests", "all.c")]
    ast = json.loads(subprocess.run(args + ["-fsyntax-only", "-Xclang", "-ast-dump=json"],
                                    check=True, capture_output=True, text=True).stdout)
    names, where = set(), ""
    for n in ast["inner"]:
        # The syntax tree gives the file of a node only when it changes.
        loc = n.get("loc", {})
        where = (loc.get("file") or loc.get("spellingLoc", {}).get("file")
                 or loc.get("expansionLoc", {}).get("file") or where)
        if not include_carbon_only and re.search(r"[/\\](mv[/\\]carbon|CoreFoundation|ImageCapture|DVComponentGlue)[/\\]", where):
            continue
        if n.get("kind") in ("FunctionDecl", "VarDecl") and not n.get("isImplicit"):
            names.add(n["name"])
    macros = subprocess.run(args + ["-E", "-dM"], check=True,
                            capture_output=True, text=True).stdout
    names |= set(re.findall(r"^#define (\w+)\(", macros, re.M))
    return names


def declared():
    """Return the names that the headers declare for PowerPC, with the
    default settings, with TARGET_API_MAC_CARBON set, or with AltiVec
    (-maltivec) for the vecLib vector calls. The Carbon-only interfaces
    do not count: a classic program cannot call them."""
    return (declared_in([]) | declared_in(["-DTARGET_API_MAC_CARBON=1"], include_carbon_only=False)
            | declared_in(["-maltivec"]))


def set_readme_line(label, pct, page):
    """Write the line "label: pct% ([how we measure](page))" of README.md."""
    readme = os.path.join(ROOT, "README.md")
    text = open(readme).read()
    line = f"{label}: {pct}% ([how we measure]({page}))"
    text, n = re.subn(rf"^{label}: .*$", line, text, flags=re.M)
    if not n:
        sys.exit(f"completeness: README.md has no '{label}:' line")
    open(readme, "w").write(text)


def carbon_report():
    """Write docs/carbon-completeness.md and the "Carbon completeness"
    line of README.md."""
    # The math calls that CarbonLib exports (the names of MathLib) are not
    # in the reference: as in the classic score, the C library gives them.
    math = set().union(*reference(["MathLib"]).values())
    ref = {lib: names - math for lib, names in reference(CARBON).items()}
    have = declared_in(["-DTARGET_API_MAC_CARBON=1"])
    total = set().union(*ref.values())
    done = total & have
    pct = 100 * len(done) // len(total)
    out = ["# Carbon completeness", "",
           "Generated by `tools/completeness.py`. Do not edit.", "",
           f"**Carbon completeness: {pct}%.** With `TARGET_API_MAC_CARBON=1`, "
           f"the headers declare {len(done)} of the {len(total)} symbols that "
           "CarbonLib exports to Carbon applications.", "",
           "## How we measure", "",
           "1. The reference is the set of names that the CarbonLib stub "
           "library of Universal Interfaces 3.4.2 exports (CarbonLib 1.6). "
           "`tools/link/imports.json` has the names, one list for each code "
           "fragment of CarbonLib: `CarbonLib`, `Apple;Carbon;Multimedia` "
           "(QuickTime) and `Apple;Carbon;Networking` (Open Transport). As in "
           "the classic score, private names (`Priv` at the end, `_` at the "
           "start, `__` in the name) are not in the reference.", "",
           f"2. The {len(math & set().union(*reference(CARBON).values()))} math calls "
           "that CarbonLib exports (`acos`, `fabs`, `fegetround` and the other "
           "names of MathLib) are not in the reference. As in the classic "
           "score, the C library of the SDK (picolibc) gives them: include "
           "`<math.h>` and `<fenv.h>`. `<fp.h>` declares the MathLib calls that "
           "the C library does not have (`rinttol`, `roundtol`, `nextafterd` "
           "and the long double forms).", "",
           "3. A symbol is declared when the headers, compiled for PowerPC by "
           "clang with `TARGET_API_MAC_CARBON=1`, declare a function or a "
           "variable with that name, or define a function-like macro with "
           "that name.", "",
           "4. Carbon completeness is the number of declared symbols divided "
           "by the number of symbols in the reference, rounded down. This "
           "score does not change the classic score "
           "([Completeness](completeness.md)).", "",
           "## By fragment", "",
           "| Fragment | Exports | Declared | Completeness |",
           "|---|---:|---:|---:|"]
    for lib in CARBON:
        n = len(ref[lib] & have)
        out.append(f"| {lib} | {len(ref[lib])} | {n} | {100 * n // len(ref[lib])}% |")
    out += ["", "## Not declared yet", "",
            "CarbonLib exports these symbols, and the headers do not declare "
            "them for Carbon.", ""]
    for lib in CARBON:
        miss = sorted(ref[lib] - have)
        if miss:
            out += [f"### {lib} ({len(miss)})", "", ", ".join(f"`{n}`" for n in miss), ""]
    if not total - have:
        out += ["None.", ""]
    open(os.path.join(ROOT, "docs", "carbon-completeness.md"), "w").write("\n".join(out))
    set_readme_line("Carbon completeness", pct, "docs/carbon-completeness.md")
    print(f"completeness: Carbon {len(done)}/{len(total)} symbols declared ({pct}%)",
          file=sys.stderr)


def main():
    ref = reference()
    have = declared()
    total = set().union(*ref.values())
    done = total & have
    pct = 100 * len(done) // len(total)

    out = ["# Completeness", "",
           "Generated by `tools/completeness.py`. Do not edit.", "",
           f"**Completeness: {pct}%.** The headers declare {len(done)} of the "
           f"{len(total)} symbols that Apple's PowerPC stub libraries export to "
           "PowerPC applications.", "",
           "## How we measure", "",
           "1. The reference is the set of names that Apple's PowerPC stub "
           "libraries export. These libraries came with Universal Interfaces "
           "3.4.2, the last interfaces for classic Mac OS. An application links "
           "against them, so they hold only the public API. "
           "`tools/link/imports.json` has the names, one list for each shared "
           "library. The linker uses the same file. These names are not in the "
           "reference: names that end in `Priv` and names that start with `_` "
           "(private to Apple's software), and names that contain `__` (C++ "
           "member functions).",
           "",
           "3. A symbol is declared when the headers, compiled for PowerPC by "
           "clang, declare a function or a variable with that name, or define "
           "a function-like macro with that name. The tool compiles "
           "`tests/all.c`, which includes all of the headers, three times: with "
           "the default settings, with `TARGET_API_MAC_CARBON=1` and with "
           "`-maltivec` (the vecLib vector calls).",
           "",
           "3. Completeness is the number of declared symbols divided by the "
           "number of symbols in the reference. A name that two libraries "
           "export counts one time. The value is rounded down.", "",
           "The measurement counts names only. It does not examine the types of "
           "the arguments or the 68k code of each call; `tests/run.sh` and "
           "[Coverage](coverage.md) examine those.", "",
           "To measure again, run `python3 tools/completeness.py` with `CLANG` "
           "set to clang-retro's clang. The tool also writes the "
           "\"Completeness\" line of `README.md`. The check workflow makes sure "
           "that this page agrees with the headers.", "",
           "## Not in the reference", "",
           ] + [f"- {lib}: {why}." for lib, why in EXCLUDED.items()] + ["",
           "## By library", "",
           "| Library | Exports | Declared | Completeness |",
           "|---|---:|---:|---:|"]
    order = ["InterfaceLib"] + sorted((k for k in ref if k != "InterfaceLib"), key=str.lower)
    for lib in order:
        s = ref[lib]
        n = len(s & have)
        out.append(f"| {lib} | {len(s)} | {n} | {100 * n // len(s)}% |")
    out += ["", "## Not declared yet", "",
            "The libraries export these symbols, and the headers do not declare them.", ""]
    for lib in order:
        miss = sorted(ref[lib] - have)
        if miss:
            out += [f"### {lib} ({len(miss)})", "", ", ".join(f"`{n}`" for n in miss), ""]
    open(os.path.join(ROOT, "docs", "completeness.md"), "w").write("\n".join(out))

    set_readme_line("Completeness", pct, "docs/completeness.md")
    print(f"completeness: {len(done)}/{len(total)} symbols declared ({pct}%)", file=sys.stderr)
    carbon_report()


if __name__ == "__main__":
    main()
