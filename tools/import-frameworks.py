#!/usr/bin/env python3
"""Copy the Carbon framework headers of clang-retro/macosx-sdk that
CarbonLib needs, and that are C headers there, into include/.

    python3 tools/import-frameworks.py MACOSX_SDK

MACOSX_SDK is a checkout of clang-retro/macosx-sdk. These headers of its
frameworks/ directory were written from the published documentation of
the interface (Apache-2.0 WITH LLVM-exception):

  - ImageCapture (Image Capture: cameras and scanners), from
    frameworks/Carbon.framework/Frameworks/ImageCapture.framework,
  - DVComponentGlue (the Isochronous Data Handler and the Device Control
    components of QuickTime for FireWire video), from
    frameworks/DVComponentGlue.framework.

The tool copies them to include/FRAMEWORK/ and changes their #include
lines for this SDK (see INCLUDES). The Image Capture headers declare
their interface only for Carbon programs (TARGET_API_MAC_CARBON). The
DVComponentGlue headers declare it for Carbon programs and for classic
PowerPC programs (TARGET_RT_MAC_CFM), and the tool also writes
include/IsochronousDataHandler.h and include/DeviceControl.h for them. A
call that the headers declare but the library of the program does not
export becomes unavailable, so that the compiler reports its use. Do not edit the copied files; change
this tool and run it again.
"""
import json
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# The frameworks: (name, directory in macosx-sdk, headers, classic).
# classic: true when classic PowerPC programs can also use the interface.
# The DVComponentGlue calls are in IsochronousDataHandlerLib on Mac OS 9,
# and their types are QuickTime types. Image Capture needs Core
# Foundation, which classic programs do not have.
FRAMEWORKS = [
    ("ImageCapture", "frameworks/Carbon.framework/Frameworks/ImageCapture.framework/Headers",
     ["ImageCapture", "ICAApplication", "ICADevice", "ICACamera"], False),
    ("DVComponentGlue", "frameworks/DVComponentGlue.framework/Headers",
     ["IsochronousDataHandler", "DeviceControl"], True),
]

# The #include lines of Mac OS X and the lines that replace them.
INCLUDES = {
    "#include <CoreServices/CoreServices.h>": "#include <Multiverse.h>",
    "#include <Carbon/Carbon.h>": "#include <Multiverse.h>",
    "#include <QuickTime/QuickTime.h>": "#include <Multiverse.h>",
}

# The changes for the classic Mac OS: (header, old, new). The QuickTime 5
# and 6 reference ("Inside QuickTime: API Reference", 2002) ends
# IDHDeviceStatus at deviceActive (24 bytes). Mac OS X 10.2 added
# inputFormat and outputFormats, which the Mac OS 9 libraries and
# CarbonLib do not fill.
EDITS = [
    ("IsochronousDataHandler", "\tBoolean deviceActive;\n\tUInt8 inputFormat;\n\tUInt32 outputFormats;\n",
     "\tBoolean deviceActive;\n"),
]

NOTICE = """\
/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * ({src}) for CarbonLib on the classic Mac OS (tools/import-frameworks.py).
 * The calls that CarbonLib does not export are unavailable.
 */
"""

UNAVAILABLE = "__attribute__((__unavailable__(\"CarbonLib does not export it\")))"

NOTICE_CLASSIC = """\
/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * ({src}) for CarbonLib and for classic PowerPC programs on the classic
 * Mac OS (tools/import-frameworks.py). The calls that the library of the
 * program (CarbonLib, or the Mac OS 9 libraries) does not export are
 * unavailable.
 */
"""

# The attributes of a call in a header for both kinds of program, from
# the libraries that export it.
CLASSIC_MACROS = """\
#ifndef __MV_FRAMEWORK_EXPORTS__
#define __MV_FRAMEWORK_EXPORTS__
#if TARGET_API_MAC_CARBON
#define __MV_CARBON_ONLY
#define __MV_CLASSIC_ONLY __attribute__((__unavailable__("CarbonLib does not export it")))
#else
#define __MV_CARBON_ONLY __attribute__((__unavailable__("Only CarbonLib exports it")))
#define __MV_CLASSIC_ONLY
#endif
#define __MV_NOT_EXPORTED __attribute__((__unavailable__("No library exports it")))
#endif
"""


def exports(carbon):
    """Give the names that the fragments of CarbonLib export (carbon
    true), or that the other libraries export (carbon false)."""
    libs = json.load(open(os.path.join(HERE, "link", "imports.json")))
    return {n for lib, v in libs.items()
            if lib.startswith(("CarbonLib", "Apple;Carbon")) == carbon
            for kind in ("func", "data") for n in v.get(kind, [])}


def carbon_exports():
    """Give the names that the fragments of CarbonLib export."""
    return exports(True)


def mark_both(text, carbon, classic):
    """Give each extern function the attribute that makes it unavailable
    to the programs whose library does not export it.

    text: the text of a header.
    carbon: the names that CarbonLib exports.
    classic: the names that the other libraries export.
    Return the changed text and the number of calls that classic programs
    cannot use."""
    marked = []

    def repl(m):
        name = m.group(2)
        if name in carbon and name in classic:
            return m.group(0)
        if name not in classic:
            marked.append(name)
        attr = ("__MV_CARBON_ONLY" if name in carbon else
                "__MV_CLASSIC_ONLY" if name in classic else "__MV_NOT_EXPORTED")
        return f"{m.group(1)} {attr};"
    text = re.sub(r"^(extern\b[^;{]*?\b(\w+)\s*\([^;{]*\))\s*;", repl, text, flags=re.M | re.S)
    return text, len(marked)


def mark_unavailable(text, exports):
    """Make the extern functions that CarbonLib does not export unavailable.

    text: the text of a header.
    exports: the names that CarbonLib exports.
    Return the changed text and the number of calls that it marked."""
    marked = []

    def repl(m):
        name = m.group(2)
        if name in exports:
            return m.group(0)
        marked.append(name)
        return f"{m.group(1)} {UNAVAILABLE};"
    text = re.sub(r"^(extern\b[^;{]*?\b(\w+)\s*\([^;{]*\))\s*;", repl, text, flags=re.M | re.S)
    return text, len(marked)


def convert(text, exports, classic=None):
    """Change the text of a header for this SDK. Give the text and the
    number of calls that it marked as unavailable.

    classic: None for an interface of Carbon programs only, or the names
    that the Mac OS 9 libraries export, for an interface that classic
    PowerPC programs can also use."""
    for old, new in INCLUDES.items():
        text = text.replace(old, new)
    if classic is None:
        text, marked = mark_unavailable(text, exports)
        cond = "TARGET_API_MAC_CARBON"
    else:
        text, marked = mark_both(text, exports, classic)
        cond = "TARGET_API_MAC_CARBON || TARGET_RT_MAC_CFM"
    # Put the interface in a block after the #include lines that follow
    # the include guard.
    lines = text.split("\n")
    last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
    end = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
    lines.insert(end, f"#endif /* {cond} */")
    lines.insert(last + 1, f"\n#if {cond}" + ("" if classic is None else "\n" + CLASSIC_MACROS))
    return "\n".join(lines), marked


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.strip().splitlines()[3].strip())
    sdk = sys.argv[1]
    exports = carbon_exports()
    classic_exports = globals()["exports"](False)
    marked = 0
    for name, src, headers, classic in FRAMEWORKS:
        out = os.path.join(ROOT, "include", name)
        if os.path.isdir(out):
            shutil.rmtree(out)
        os.makedirs(out)
        for h in headers:
            path = os.path.join(src, h + ".h")
            text = open(os.path.join(sdk, path), encoding="utf-8").read()
            for hdr, old, new in EDITS:
                if hdr == h:
                    if old not in text:
                        sys.exit(f"import-frameworks: {h}.h no longer has the text of an edit")
                    text = text.replace(old, new)
            text, n = convert(text, exports,
                              classic_exports if classic else None)
            marked += n
            with open(os.path.join(out, h + ".h"), "w", encoding="utf-8") as f:
                f.write((NOTICE_CLASSIC if classic else NOTICE).format(src=path) + text)
            if classic:
                # Classic programs include the header by its own name, as
                # with Apple's Universal Interfaces.
                with open(os.path.join(ROOT, "include", h + ".h"), "w", encoding="utf-8") as f:
                    f.write(f"/* {h}.h: written by tools/import-frameworks.py. */\n"
                            f'#include "{name}/{h}.h"\n')
    print(f"import-frameworks: {sum(len(f[2]) for f in FRAMEWORKS)} headers, "
          f"{marked} calls that the program's library does not export", file=sys.stderr)


if __name__ == "__main__":
    main()
