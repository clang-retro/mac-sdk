#!/usr/bin/env python3
"""Measure how much of the classic Mac OS API the SDK declares.

    python3 tools/completeness.py                # write docs/completeness.md and README.md
    python3 tools/completeness.py --image ISO    # first list data/toolbox-exports.tsv again

The reference is the set of symbols that the Toolbox libraries export to
PowerPC applications:

- data/interfacelib-exports.txt: InterfaceLib in the Mac OS ROM.
- data/toolbox-exports.tsv: the other Toolbox libraries of Mac OS 9.2.1
  (LIBRARIES below), listed from the Mac OS 9.2.1 CD with --image.
- data/opengl-exports.json: OpenGLLibrary and OpenGLUtility.

A symbol is declared when the headers, compiled for PowerPC by clang
(CLANG, default clang), declare a function or variable with that name,
or define a function-like macro with that name. Private exports
(PRIVATE below) are not in the reference. The tool writes
docs/completeness.md and the "Completeness:" line of README.md.
"""
import json
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
DATA = os.path.join(ROOT, "data")
TSV = os.path.join(DATA, "toolbox-exports.tsv")

# The Mac OS 9.2.1 fragments that applications link against, and the
# library name that this SDK uses for each. Fragments not here are left
# out of the reference (see the "Not in the reference" text below).
LIBRARIES = {
    "AppearanceLib": "AppearanceLib",
    "AppleGuideGlueLib": "AppleGuideGlueLib",
    "AppleScriptLib": "AppleScriptLib",
    "ATSUnicodeLib": "ATSUnicodeLib",
    "CollectionsLib": "CollectionsLib",
    "ControlsLib": "ControlsLib",
    "DisplayLib": "DisplayLib",
    "DragLib": "DragLib",
    "FoldersLib": "FoldersLib",
    "FontManager": "FontManager",
    "HIDLib": "HIDLib",
    "HTMLRenderingLib": "HTMLRenderingLib",
    "ICAp;InternetConfigLib": "InternetConfigLib",
    "IconServicesLib": "IconServicesLib",
    "LocalesLib": "LocalesLib",
    "MacDialogsLib": "MacDialogsLib",
    "MenusLib": "MenusLib",
    "NavigationLib": "NavigationLib",
    "NSLPPCLib": "NSLPPCLib",
    "ObjectSupportLib": "ObjectSupportLib",
    "OTATalkClientLib": "OTATalkClientLib",
    "OTClientLib": "OTClientLib",
    "OTClientUtilLib": "OTClientUtilLib",
    "OTInetClientLib": "OTInetClientLib",
    "OTUtilityLib": "OTUtilityLib",
    "PowerMgrLib": "PowerMgrLib",
    "QuickTimeLib": "QuickTimeLib",
    "TelephoneLib": "TelephoneLib",
    "TextCommon": "TextCommon",
    "TextEncodingConverter": "TextEncodingConverter",
    "ThreadsLib": "ThreadsLib",
    "Translation": "TranslationLib",
    "UnicodeConverter": "UnicodeConverter",
    "UnicodeUtilitiesLib": "UnicodeUtilitiesLib",
    "URLAccessLib": "URLAccessLib",
    "vecLib": "vecLib",
    "WindowsLib": "WindowsLib",
}


def write_tsv(image):
    """List the exports of LIBRARIES on the Mac OS 9.2.1 CD image into TSV."""
    sys.path.insert(0, HERE)
    import libexports
    with tempfile.TemporaryFile("w+", encoding="utf-8") as tmp:
        libexports.scan(image, tmp, only=":System Folder:")
        tmp.seek(0)
        libs = {}
        for line in tmp:
            path, _t, _o, frag, _u, _c, name = line.rstrip("\n").split("\t")
            # CarbonLib has its own copies of some fragments; they are Carbon.
            if frag in LIBRARIES and not path.endswith(":CarbonLib"):
                libs.setdefault(LIBRARIES[frag], set()).add(name)
    with open(TSV, "w") as f:
        f.write("# Symbols that the Mac OS 9.2.1 Toolbox libraries export to PowerPC\n"
                "# applications, listed from the PEF export tables on the Mac OS 9.2.1\n"
                "# CD by tools/completeness.py --image. Only the names are here.\n"
                "# library\tsymbol\n")
        for lib in sorted(libs, key=str.lower):
            for n in sorted(libs[lib]):
                f.write(f"{lib}\t{n}\n")


def reference():
    """Return {library: set of symbol names} for the whole reference."""
    ref = {"InterfaceLib": {l.strip() for l in open(os.path.join(DATA, "interfacelib-exports.txt"))
                            if l.strip() and not l.startswith("#")}}
    for line in open(TSV):
        if line.strip() and not line.startswith("#"):
            lib, name = line.rstrip("\n").split("\t")
            ref.setdefault(lib, set()).add(name)
    gl = json.load(open(os.path.join(DATA, "opengl-exports.json")))
    for lib, d in gl.items():
        ref[lib] = set(d.get("func", [])) | set(d.get("data", []))
    return {lib: {n for n in s if not PRIVATE.search(n)} for lib, s in ref.items()}


# Exports that are private to Apple's own software: names that end in
# "Priv", Blue Box (Classic environment) calls and names that start with
# an underscore. They are not in the reference.
PRIVATE = re.compile(r"Priv$|^BB_|^_")


def declared_in(defines):
    """Return the names that the headers declare for PowerPC with defines."""
    clang = os.environ.get("CLANG", "clang")
    args = [clang, "--target=powerpc-apple-macos9", "-I" + os.path.join(ROOT, "include"),
            "-Wno-everything"] + defines + [os.path.join(ROOT, "tests", "all.c")]
    ast = json.loads(subprocess.run(args + ["-fsyntax-only", "-Xclang", "-ast-dump=json"],
                                    check=True, capture_output=True, text=True).stdout)
    names = {n["name"] for n in ast["inner"]
             if n.get("kind") in ("FunctionDecl", "VarDecl") and not n.get("isImplicit")}
    macros = subprocess.run(args + ["-E", "-dM"], check=True,
                            capture_output=True, text=True).stdout
    names |= set(re.findall(r"^#define (\w+)\(", macros, re.M))
    return names


def declared():
    """Return the names that the headers declare for PowerPC, with the
    default settings or with TARGET_API_MAC_CARBON set."""
    return declared_in([]) | declared_in(["-DTARGET_API_MAC_CARBON=1"])


def main():
    if "--image" in sys.argv:
        write_tsv(sys.argv[sys.argv.index("--image") + 1])
    ref = reference()
    have = declared()
    total = set().union(*ref.values())
    done = total & have
    pct = 100 * len(done) // len(total)

    out = ["# Completeness", "",
           "Generated by `tools/completeness.py`. Do not edit.", "",
           f"**Completeness: {pct}%.** The headers declare {len(done)} of the "
           f"{len(total)} symbols that the Mac OS Toolbox libraries export to "
           "PowerPC applications.", "",
           "## How we measure", "",
           "1. The reference is the set of symbols that the Toolbox libraries "
           "export to PowerPC applications. These are the names that an "
           "application can import. The names come from three files:",
           "    - `data/interfacelib-exports.txt`: InterfaceLib in the Mac OS ROM "
           "(Power Macintosh G3). `tools/coverage.py --rom` lists it.",
           "    - `data/toolbox-exports.tsv`: the other Toolbox libraries of "
           "Mac OS 9.2.1. `tools/completeness.py --image` lists it from the "
           "PEF export tables on the Mac OS 9.2.1 CD.",
           "    - `data/opengl-exports.json`: OpenGLLibrary and OpenGLUtility.",
           "",
           "    The reference does not include private exports: names that end "
           "in `Priv`, Blue Box calls (`BB_`) and names that start with `_`. "
           "Some other exports are also private, but the tool cannot "
           "identify them. Thus the value is a little lower than the true "
           "value for the public API.",
           "",
           "2. A symbol is declared when the headers, compiled for PowerPC by "
           "clang, declare a function or a variable with that name, or define "
           "a function-like macro with that name. The tool compiles "
           "`tests/all.c`, which includes all of the headers, two times: with "
           "the default settings and with `TARGET_API_MAC_CARBON=1`.",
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
           "These parts of Mac OS 9.2.1 are not in the reference:", "",
           "- CarbonLib and the Carbon libraries (Core Foundation, Data Browser, "
           "Carbon Events). Carbon is a different API.",
           "- StdCLib and MathLib. The SDK uses its own C library "
           "(picolibc). Refer to [POSIX functions](posix.md).",
           "- The libraries that make up the Toolbox internally (such as "
           "NQD, MemoryMgr and ToolboxUtils). InterfaceLib exports their "
           "public calls.",
           "- Device drivers, driver plug-ins and the Open Transport kernel "
           "libraries. Applications do not link against them.",
           "- Libraries that are not on the Mac OS 9.2.1 CD in a form that the "
           "tool can read, such as the Sound Manager 3.x, Speech, Keychain, "
           "Multiprocessing, Control Strip, Color Picker, QuickDraw 3D, "
           "DrawSprocket and InputSprocket libraries.", "",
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

    readme = os.path.join(ROOT, "README.md")
    text = open(readme).read()
    line = f"Completeness: {pct}% ([how we measure](docs/completeness.md))"
    text, n = re.subn(r"^Completeness: .*$", line, text, flags=re.M)
    if not n:
        sys.exit("completeness: README.md has no 'Completeness:' line")
    open(readme, "w").write(text)
    print(f"completeness: {len(done)}/{len(total)} symbols declared ({pct}%)", file=sys.stderr)


if __name__ == "__main__":
    main()
