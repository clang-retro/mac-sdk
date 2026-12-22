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
lines for this SDK (see INCLUDES). Each header declares its interface
only for Carbon programs (TARGET_API_MAC_CARBON). A call that the
headers declare but CarbonLib does not export becomes unavailable, so
that the compiler reports its use. Do not edit the copied files; change
this tool and run it again.
"""
import json
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# The frameworks: (name, directory in macosx-sdk, headers).
FRAMEWORKS = [
    ("ImageCapture", "frameworks/Carbon.framework/Frameworks/ImageCapture.framework/Headers",
     ["ImageCapture", "ICAApplication", "ICADevice", "ICACamera"]),
    ("DVComponentGlue", "frameworks/DVComponentGlue.framework/Headers",
     ["IsochronousDataHandler", "DeviceControl"]),
]

# The #include lines of Mac OS X and the lines that replace them.
INCLUDES = {
    "#include <CoreServices/CoreServices.h>": "#include <Multiverse.h>",
    "#include <Carbon/Carbon.h>": "#include <Multiverse.h>",
    "#include <QuickTime/QuickTime.h>": "#include <Multiverse.h>",
}

NOTICE = """\
/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * ({src}) for CarbonLib on the classic Mac OS (tools/import-frameworks.py).
 * The calls that CarbonLib does not export are unavailable.
 */
"""

UNAVAILABLE = "__attribute__((__unavailable__(\"CarbonLib does not export it\")))"


def carbon_exports():
    """Give the names that the fragments of CarbonLib export."""
    libs = json.load(open(os.path.join(HERE, "link", "imports.json")))
    return {n for lib, v in libs.items() if lib.startswith(("CarbonLib", "Apple;Carbon"))
            for kind in ("func", "data") for n in v.get(kind, [])}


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


def convert(text, exports):
    """Change the text of a header for this SDK. Give the text and the
    number of calls that it marked as unavailable."""
    for old, new in INCLUDES.items():
        text = text.replace(old, new)
    text, marked = mark_unavailable(text, exports)
    # The interface is for Carbon programs only: put it in a block after
    # the #include lines that follow the include guard.
    lines = text.split("\n")
    last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
    end = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
    lines.insert(end, "#endif /* TARGET_API_MAC_CARBON */")
    lines.insert(last + 1, "\n#if TARGET_API_MAC_CARBON")
    return "\n".join(lines), marked


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.strip().splitlines()[3].strip())
    sdk = sys.argv[1]
    exports = carbon_exports()
    marked = 0
    for name, src, headers in FRAMEWORKS:
        out = os.path.join(ROOT, "include", name)
        if os.path.isdir(out):
            shutil.rmtree(out)
        os.makedirs(out)
        for h in headers:
            path = os.path.join(src, h + ".h")
            text, n = convert(open(os.path.join(sdk, path), encoding="utf-8").read(), exports)
            marked += n
            with open(os.path.join(out, h + ".h"), "w", encoding="utf-8") as f:
                f.write(NOTICE.format(src=path) + text)
    print(f"import-frameworks: {sum(len(h) for _, _, h in FRAMEWORKS)} headers, "
          f"{marked} calls that CarbonLib does not export", file=sys.stderr)


if __name__ == "__main__":
    main()
