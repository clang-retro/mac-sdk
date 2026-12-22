#!/usr/bin/env python3
"""Copy the Core Foundation headers that CarbonLib needs into include/.

    python3 tools/import-cf.py MACOSX_SDK

MACOSX_SDK is a checkout of clang-retro/macosx-sdk. Its directory
frameworks/CoreFoundation.framework/Headers holds CF-368.28 of the Darwin
sources, under the Apple Public Source License 2.0 (APSL), with the
changes of macosx-sdk.

CarbonLib exports the Core Foundation calls of Mac OS X 10.2 and before.
The tool copies the headers that declare them to include/CoreFoundation/,
and changes them for the classic Mac OS (see EDITS). It also copies the
text of the APSL (LICENSES/APSL-2.0.txt of macosx-sdk) to
include/CoreFoundation/APSL-2.0.txt. A call that the
headers declare but CarbonLib does not export becomes unavailable, so
that the compiler reports its use. Do not edit the files in
include/CoreFoundation/; change this tool and run it again.
"""
import json
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT = os.path.join(ROOT, "include", "CoreFoundation")

# The headers to copy. CoreFoundation.h is written by this tool.
HEADERS = [
    "CFBase", "CFArray", "CFBag", "CFBinaryHeap", "CFBundle", "CFByteOrder",
    "CFCharacterSet", "CFData", "CFDate", "CFDictionary", "CFNumber",
    "CFPlugIn", "CFPlugInCOM", "CFPreferences", "CFPropertyList", "CFRunLoop",
    "CFSet", "CFString", "CFStringEncodingExt", "CFTimeZone", "CFTree",
    "CFURL", "CFURLAccess", "CFUUID", "CFXMLNode", "CFXMLParser",
]

# The changes for the classic Mac OS: (header or None for all, old, new).
# The property keys of CFURLAccess: the name that CarbonLib exports and
# the newer name of Mac OS X 10.1 and later.
URL_KEYS = [("kCFFileURLExists", "kCFURLFileExists"), ("kCFFileURLDirectoryContents", "kCFURLFileDirectoryContents"), ("kCFFileURLSize", "kCFURLFileLength"), ("kCFFileURLLastModificationTime", "kCFURLFileLastModificationTime"), ("kCFFileURLPOSIXMode", "kCFURLFilePOSIXMode"), ("kCFHTTPURLStatusCode", "kCFURLHTTPStatusCode"), ("kCFHTTPURLStatusLine", "kCFURLHTTPStatusLine")]

EDITS = [
    # The Mac types come from the SDK's MacTypes.
    ("CFBase", "    #if defined(__MACH__)\n        #include <CarbonCore/MacTypes.h>\n    #endif\n",
     '#include "../mv/MacTypes.h"\n'),
    ("CFBase", "#if !defined(__MACTYPES__)\n", "#if !defined(__MACTYPES__) && !defined(__MV_MACTYPES__)\n"),
    # The mark of the calls that CarbonLib does not export.
    ("CFBase", "#if !defined(CF_EXPORT)\n    #define CF_EXPORT extern\n#endif\n",
     "#if !defined(CF_EXPORT)\n    #define CF_EXPORT extern\n#endif\n"
     "#define CF_NOT_IN_CARBONLIB __attribute__((__unavailable__(\"CarbonLib does not export it\")))\n"),
    # The headers of Mac OS X 10.5 and later that CarbonLib does not have.
    ("CFBundle", "#include <CoreFoundation/CFError.h>\n", ""),
    ("CFString", "#include <CoreFoundation/CFLocale.h>\n", ""),
    ("CFPropertyList", "#include <CoreFoundation/CFStream.h>\n",
     "typedef struct __CFReadStream *CFReadStreamRef;\n"
     "typedef struct __CFWriteStream *CFWriteStreamRef;\n"),
    # A version 1 run loop source has no port on the classic Mac OS.
    ("CFRunLoop", "    HANDLE\t(*getPort)(void *info);", "    void *\t(*getPort)(void *info);"),
    # Constant strings come from CarbonLib, not from the compiler.
    ("CFString", "#ifdef __CONSTANT_CFSTRINGS__\n", "#if defined(__CONSTANT_CFSTRINGS__) && !TARGET_RT_MAC_CFM\n"),
    # CarbonLib has the FSRef calls of CFURL, not only Mac OS X.
    ("CFURL", "#if defined(__MACH__)\nstruct FSRef;", "#if defined(__MACH__) || TARGET_RT_MAC_CFM\nstruct FSRef;"),
    # CarbonLib exports the property keys of CFURLAccess by their older
    # names. Declare them, and give the newer names as macros for them.
    ("CFURLAccess", "\n#if defined(__cplusplus)\n}\n#endif\n\n#endif /* !__COREFOUNDATION_CFURLACCESS__ */",
     "\n#if TARGET_RT_MAC_CFM\n" + "".join(
         f"CF_EXPORT\nconst CFStringRef {old};\n#define {new} {old}\n" for old, new in URL_KEYS) +
     "#endif\n\n#if defined(__cplusplus)\n}\n#endif\n\n#endif /* !__COREFOUNDATION_CFURLACCESS__ */"),
]

NOTICE = """\
/*
 * clang-retro mac-sdk changed this file for CarbonLib on the classic
 * Mac OS (tools/import-cf.py). The calls that CarbonLib does not export
 * are unavailable. The original file is CF-368.28/{name} of the Darwin
 * sources, with the changes of clang-retro macosx-sdk.
 */
"""


def carbon_exports():
    """Give the names that the CarbonLib fragment exports."""
    libs = json.load(open(os.path.join(HERE, "link", "imports.json")))
    lib = libs["CarbonLib"]
    return set(lib.get("func", [])) | set(lib.get("data", []))


def mark_unavailable(text, exports):
    """Make the CF_EXPORT declarations that CarbonLib does not export unavailable.

    text: the text of a header.
    exports: the names that CarbonLib exports.

    A declaration starts with CF_EXPORT and ends at the first ';'. Its
    name is the word before the first '(' (a function) or the last word
    (a variable). Return the changed text and the names that it marked."""
    marked = []

    def repl(m):
        body = m.group(1)
        f = re.search(r"(\w+)\s*\(", body)
        name = f.group(1) if f else re.findall(r"\w+", body)[-1]
        if name in exports or "{" in body:
            return m.group(0)
        marked.append(name)
        return f"CF_EXPORT{body} CF_NOT_IN_CARBONLIB;"
    text = re.sub(r"CF_EXPORT(\b[^;{]*);", repl, text)
    return text, marked


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.strip().splitlines()[2].strip())
    sdk = sys.argv[1]
    src = os.path.join(sdk, "frameworks", "CoreFoundation.framework", "Headers")
    exports = carbon_exports()
    if os.path.isdir(OUT):
        shutil.rmtree(OUT)
    os.makedirs(OUT)
    shutil.copy(os.path.join(sdk, "LICENSES", "APSL-2.0.txt"), OUT)
    unavailable = 0
    for name in HEADERS:
        text = open(os.path.join(src, name + ".h"), encoding="latin-1").read()
        for hdr, old, new in EDITS:
            if hdr == name:
                if old not in text:
                    sys.exit(f"import-cf: {name}.h does not have {old!r}")
                text = text.replace(old, new)
        text, marked = mark_unavailable(text, exports)
        unavailable += len(marked)
        with open(os.path.join(OUT, name + ".h"), "w", encoding="latin-1") as f:
            f.write(NOTICE.format(name=name + ".h") + text)
    with open(os.path.join(OUT, "CoreFoundation.h"), "w") as f:
        f.write("/* CoreFoundation.h: the Core Foundation headers of CarbonLib.\n"
                "   Generated by tools/import-cf.py. */\n"
                "#ifndef __COREFOUNDATION_COREFOUNDATION__\n"
                "#define __COREFOUNDATION_COREFOUNDATION__ 1\n\n"
                "#include <stdarg.h>\n#include <stddef.h>\n#include <stdint.h>\n"
                "#include <stdbool.h>\n")
        for name in HEADERS:
            f.write(f"#include <CoreFoundation/{name}.h>\n")
        f.write("\n#endif\n")
    print(f"import-cf: {len(HEADERS)} headers, {unavailable} calls that "
          "CarbonLib does not export", file=sys.stderr)


if __name__ == "__main__":
    main()
