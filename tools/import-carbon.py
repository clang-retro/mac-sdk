#!/usr/bin/env python3
"""Import the Carbon definitions of clang-retro/macosx-sdk into defs/carbon/.

    python3 tools/import-carbon.py MACOSX_SDK

MACOSX_SDK is a checkout of clang-retro/macosx-sdk. Its files
headers/carbon/FRAMEWORK/HEADER.own.yaml hold the Carbon definitions
that macosx-sdk wrote from the published documentation (Apache-2.0 WITH
LLVM-exception). They have the format of defs/, with short forms
(proto, callback, variable, include) that macosx-sdk's
tools/gen-carbon.py reads. This tool writes each of them as
defs/carbon/HEADER.yaml in the long form, with only the parts that a
Carbon program on CarbonLib can use:

  - a function or a variable only if CarbonLib exports it,
  - no item with an "if" condition that does not hold for the Mac OS X
    release of CarbonLib (10.2, see carbonlib_if),
  - no item that the classic definitions (defs/*.yaml) already declare,
  - no item that uses a name that nothing declares.

gen-headers.py makes the headers from defs/carbon/ for Carbon programs
only. Do not edit the files in defs/carbon/; change the definitions in
macosx-sdk and run the tool again.
"""
import importlib.util
import json
import os
import re
import subprocess
import sys

import yaml

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT = os.path.join(ROOT, "defs", "carbon")

# The C words that are not names of declarations.
KEYWORDS = {"const", "volatile", "struct", "union", "enum", "void", "char", "short",
            "int", "long", "signed", "unsigned", "float", "double", "sizeof", "true",
            "false", "bool", "uint8_t", "uint16_t", "uint32_t", "uint64_t", "int8_t",
            "int16_t", "int32_t", "int64_t", "size_t", "va_list", "NULL"}


def load_module(name, path):
    """Load the Python file PATH as the module NAME and give it."""
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def carbon_exports():
    """Give the names that the fragments of CarbonLib export."""
    libs = json.load(open(os.path.join(HERE, "link", "imports.json")))
    return {n for lib, v in libs.items() if lib.startswith(("CarbonLib", "Apple;Carbon"))
            for kind in ("func", "data") for n in v.get(kind, [])}


def classic_names(gen):
    """Give the names that defs/*.yaml declare for Carbon programs, and
    the names of the incomplete struct types among them.

    gen: the gen-headers.py module."""
    names, forward, defined = set(), set(), set()
    for f in sorted(os.listdir(os.path.join(ROOT, "defs"))):
        if not f.endswith(".yaml"):
            continue
        h = gen.Header(os.path.join(ROOT, "defs", f))
        names |= h.carbon_names()
        for item in h.items:
            kind, v = gen.main_elem(item)
            if kind == "funptr" and v.get("callconv") != "C":
                # gen-headers.py declares the UPP calls that CarbonLib exports
                # (for a TVector callback, New and Dispose are macros).
                base = re.sub(r"(ProcPtr|UPP)$", "", v["name"])
                names |= {f"{verb}{base}UPP" for verb in ("New", "Dispose", "Invoke")}
            if kind == "typedef" and v["type"] == "struct " + v["name"]:
                forward.add(v["name"])
            elif kind in ("struct", "union") and v.get("members") is not None:
                defined.add(v["name"])
    return names, forward - defined


def cf_names():
    """Give the names that include/CoreFoundation/CoreFoundation.h declares.

    The tool reads them from clang's syntax tree (CLANG, default clang)."""
    clang = os.environ.get("CLANG", "clang")
    args = [clang, "--target=powerpc-apple-macos9", "-I" + os.path.join(ROOT, "include"),
            "-isystem", os.path.join(ROOT, "tests", "libc"), "-x", "c", "-"]
    src = "#include <CoreFoundation/CoreFoundation.h>\n"
    tree = json.loads(subprocess.run(args + ["-fsyntax-only", "-Xclang", "-ast-dump=json"],
                                     input=src, check=True, capture_output=True,
                                     text=True).stdout)
    names = set()

    def walk(node):
        if node.get("name") and node.get("kind") in (
                "TypedefDecl", "FunctionDecl", "VarDecl", "EnumConstantDecl", "RecordDecl"):
            names.add(node["name"])
        for sub in node.get("inner", []) if node.get("kind") != "FunctionDecl" else []:
            walk(sub)
    walk(tree)
    macros = subprocess.run(args + ["-E", "-dM"], input=src, check=True,
                            capture_output=True, text=True).stdout
    return names | set(re.findall(r"^#define (\w+)", macros, re.M))


# Definitions for CarbonLib exports that macosx-sdk does not have, in its
# short form, by header. They were written from the published
# documentation of the interface.
EXTRA = {
    # CarbonLib 1.3 and later. It gives the number of variables of a call
    # frame of the script debugger.
    "ASDebugging": [
        {"proto": "OSAError OSADebuggerCountVariables(ComponentInstance scriptingComponent, "
                  "OSADebugCallFrameRef inCallFrame, long *outVariableCount)"},
    ],
    # The MathLib calls of fp.h that the C library does not have. The
    # long double forms take the 128-bit long double of MathLib; here,
    # long double is double, so they are the double forms.
    "fp": [
        {"proto": "double nextafterd(double x, double y)"},
        {"proto": "long rinttol(double x)"},
        {"proto": "long roundtol(double round)"},
        {"define": {"name": "rinttoll(x)", "value": "rinttol(x)"}},
        {"define": {"name": "roundtoll(x)", "value": "roundtol(x)"}},
        {"define": {"name": "relationl(x, y)", "value": "relation(x, y)"}},
        {"define": {"name": "num2decl(f, x, d)", "value": "num2dec(f, x, d)"}},
        {"define": {"name": "dec2numl(d)", "value": "dec2num(d)"}},
    ],
    # The long double calls of Math64 take the 128-bit long double of
    # MathLib. Here, long double is double: a C conversion does the work.
    "Math64": [
        {"define": {"name": "SInt64ToLongDouble(value)", "value": "((long double)(SInt64)(value))"}},
        {"define": {"name": "UInt64ToLongDouble(value)", "value": "((long double)(UInt64)(value))"}},
        {"define": {"name": "LongDoubleToSInt64(value)", "value": "((SInt64)(long double)(value))"}},
        {"define": {"name": "LongDoubleToUInt64(value)", "value": "((UInt64)(long double)(value))"}},
    ],
}

# The Mac OS X release whose interface CarbonLib has (AvailabilityMacros.h).
CARBONLIB_RELEASE = 1020


def carbonlib_if(cond):
    """Tell if the "if" condition COND of a macosx-sdk item holds for
    CarbonLib: MAC_OS_X_VERSION_MAX_ALLOWED is 10.2 and __LP64__ is not
    defined. A condition that uses other names does not hold."""
    if cond is None:
        return True
    expr = str(cond).replace("MAC_OS_X_VERSION_MAX_ALLOWED", str(CARBONLIB_RELEASE))
    expr = expr.replace("__LP64__", "0").replace("&&", " and ").replace("||", " or ")
    expr = re.sub(r"!(?!=)", " not ", expr)
    if re.search(r"[A-Za-z_]\w*", re.sub(r"\b(and|or|not)\b", "", expr)):
        return False
    return bool(eval(expr, {"__builtins__": {}}))


class Item:
    """One definition of a header: what it declares and what it needs."""

    def __init__(self, header, kind, body, words):
        """Read the long-form item KIND: BODY of HEADER.

        words: the function that gives the names that a C text uses."""
        self.header, self.kind, self.body = header, kind, body
        self.names, self.needs, self.by_value = set(), set(), set()
        if body.get("name"):
            self.names.add(body["name"])
        if kind == "enum":
            self.names |= {v["name"] for v in body["values"]}
            for v in body["values"]:
                self.needs |= words(v.get("value", ""))
        elif kind in ("typedef", "variable"):
            self.needs |= words(body["type"])
        elif kind == "define":
            # A macro with arguments needs its arguments from the caller.
            params = set(re.findall(r"\w+", body["name"].partition("(")[2]))
            self.needs |= words(body.get("value", "")) - params
        elif kind in ("struct", "union"):
            self.needs |= self.member_words(body.get("members") or [], words)
            # The types of the members that are not pointers or arrays.
            # (or arrays of them).
            self.by_value = {re.sub(r"\s*\[.*$", "", m["type"])
                             for m in body.get("members") or []
                             if re.fullmatch(r"\w+\s*(\[.*\])?", m.get("type", ""))}
        elif kind in ("function", "funptr"):
            self.needs |= words(body.get("return") or "void")
            for a in body.get("args") or []:
                self.needs |= words(a["type"])
        if kind == "funptr":
            base = re.sub(r"(ProcPtr|UPP)$", "", body["name"])
            self.names |= {base + "ProcPtr", base + "UPP", "New" + base + "UPP",
                           "Dispose" + base + "UPP", "Invoke" + base + "UPP"}
        self.needs -= self.names | KEYWORDS

    @classmethod
    def member_words(cls, members, words):
        """Give the names that the types of struct MEMBERS use."""
        out = set()
        for m in members:
            out |= words(m.get("type", ""))
            out |= cls.member_words(m.get("struct") or m.get("union") or [], words)
        return out


def read_items(sdk, carbon):
    """Read the HEADER.own.yaml files of the macosx-sdk checkout SDK.

    carbon: macosx-sdk's gen-carbon.py module (for its short forms).
    Give a list of (header, items) in the order of the files."""
    base = os.path.join(sdk, "headers", "carbon")
    out = []
    for fw in sorted(os.listdir(base)):
        for f in sorted(os.listdir(os.path.join(base, fw))):
            if not f.endswith(".yaml"):
                continue
            # HEADER.own.yaml, HEADER.yaml and HEADER.PART.yaml all go to
            # defs/carbon/HEADER.yaml.
            header = f.split(".")[0]
            items = []
            for raw in yaml.safe_load(open(os.path.join(base, fw, f))) or []:
                if not isinstance(raw, dict) or not carbonlib_if(raw.get("if")):
                    continue
                kind, body = carbon.normalize(raw)
                if kind in ("include", "verbatim") or not isinstance(body, dict):
                    continue
                body = {k: v for k, v in body.items() if k not in ("if", "upp_if")}
                if kind == "funptr" and not re.search(r"(ProcPtr|UPP)$", body["name"]):
                    # macosx-sdk gives a callback with another name as a
                    # plain C function pointer type, with no UPP.
                    body["callconv"] = "C"
                items.append(Item(header, kind, body, carbon.words))
            out.append((header, f"{fw}/{f}", items))
    for header, raws in EXTRA.items():
        items = [Item(header, *carbon.normalize(raw), carbon.words) for raw in raws]
        out.append((header, "tools/import-carbon.py", items))
    return out


def select(files, exports, known, incomplete):
    """Choose the items to keep.

    files: the (header, source, items) list from read_items.
    exports: the names that CarbonLib exports.
    known: the names that the classic headers and Core Foundation declare.
    incomplete: the incomplete struct types of the classic headers. A
    struct that holds one of them (not a pointer to it) cannot stay.

    An item stays if it declares something new, if CarbonLib exports it
    (functions and variables), and if every name that it needs is known
    or declared by an item that stays. Give the set of the ids of the
    items that stay."""
    items = [i for _, _, its in files for i in its]
    keep, first = {}, set()
    for i in items:
        if i.kind == "enum":
            # Keep the enum values that the classic headers do not have.
            values, prev, kept_prev = [], None, True
            for v in i.body["values"]:
                keep_v = v["name"] not in known | first
                if keep_v:
                    if "value" not in v and prev is not None and not kept_prev:
                        # Its value follows a value that another header
                        # declares: give it in full.
                        v = dict(v, value=f"{prev} + 1")
                    values.append(v)
                prev, kept_prev = v["name"], keep_v
            i.body = dict(i.body, values=values)
            i.names = {v["name"] for v in i.body["values"]} | (
                {i.body["name"]} if i.body.get("name") else set())
            if not i.body["values"]:
                continue
        elif i.kind == "funptr" and i.names & (known | first) and upp_calls(i, exports, known | first):
            # The UPP type is known, but not its UPP calls: declare only them.
            calls = upp_calls(i, exports, known | first)
            base = re.sub(r"(ProcPtr|UPP)$", "", i.body["name"])
            types = {t: base + t not in known | first for t in ("ProcPtr", "UPP")}
            i.kind = "uppcalls"
            # The item's own name differs from every C name, so that no
            # other definition replaces it.
            i.body = dict(i.body, name=base + "UPPCalls", callback=base, calls=calls,
                          procptr=types["ProcPtr"], upp=types["UPP"])
            i.body.pop("callconv", None)
            i.names = set(calls) | {base + t for t, new in types.items() if new}
        elif i.names & (known | first) or i.by_value & incomplete:
            continue
        if i.kind in ("function", "variable") and i.body["name"] not in exports:
            continue
        first |= i.names
        keep[id(i)] = i
    # Drop the items that need a name that no item declares, until none do.
    while True:
        have = known | {n for i in keep.values() for n in i.names}
        bad = [k for k, i in keep.items() if not i.needs <= have]
        if not bad:
            break
        for k in bad:
            del keep[k]
    return live(keep.values(), exports)


def upp_calls(item, exports, known):
    """Give the UPP calls of the callback ITEM that CarbonLib exports and
    that no definition in KNOWN declares, in the order New, Dispose, Invoke."""
    if item.body.get("callconv") == "C":
        return []
    base = re.sub(r"(ProcPtr|UPP)$", "", item.body["name"])
    return [c for c in (f"{verb}{base}UPP" for verb in ("New", "Dispose", "Invoke"))
            if c in exports and c not in known]


def live(items, exports):
    """Give the ids of the ITEMS that a Carbon program can use.

    The roots are the functions and variables, and the callbacks whose
    UPP calls CarbonLib exports. A header with a root keeps all of its
    items. An item of another header stays only if a kept item needs one
    of its names. Thus the headers of Mac OS X only (with no call in
    CarbonLib) give nothing."""
    items = list(items)
    byname = {n: i for i in items for n in i.names}

    def root(i):
        if i.kind in ("function", "variable", "uppcalls"):
            return True
        return i.kind == "funptr" and bool(i.names & exports)
    headers = {i.header for i in items if root(i)}
    todo = [i for i in items if i.header in headers]
    out = {}
    while todo:
        i = todo.pop()
        if id(i) in out:
            continue
        out[id(i)] = i
        todo += [byname[n] for n in i.needs if n in byname]
    return set(out)


def dump(header, sources, items):
    """Write defs/carbon/HEADER.yaml with ITEMS, imported from SOURCES."""
    path = os.path.join(OUT, header + ".yaml")
    # A HEADER.yaml of macosx-sdk comes from defs/ of this repository and
    # from Multiversal Interfaces (MIT); a HEADER.own.yaml was written
    # from the published documentation.
    mit = any(s.endswith(".yaml") and not s.endswith(".own.yaml") for s in sources)
    spdx = ("MIT AND " if mit else "") + "Apache-2.0 WITH LLVM-exception"
    with open(path, "w", encoding="utf-8") as f:
        f.write(f"# SPDX-License-Identifier: {spdx}\n"
                "# Imported by tools/import-carbon.py from clang-retro/macosx-sdk\n")
        for s in sources:
            f.write(f"# {s} (EXTRA)\n" if s.startswith("tools/") else f"# headers/carbon/{s}\n")
        if mit:
            f.write("# (the HEADER.yaml files come from Multiversal Interfaces, see\n"
                    "# defs/COPYING.multiversal).\n")
        f.write("# Do not edit: change macosx-sdk and import again.\n")
        yaml.safe_dump([{i.kind: i.body} for i in items], f, sort_keys=False,
                       default_flow_style=None, width=100)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.strip().splitlines()[2].strip())
    sdk = sys.argv[1]
    gen = load_module("gen_headers", os.path.join(HERE, "gen-headers.py"))
    carbon = load_module("gen_carbon", os.path.join(sdk, "tools", "gen-carbon.py"))
    files = read_items(sdk, carbon)
    classic, incomplete = classic_names(gen)
    keep = select(files, carbon_exports(), classic | cf_names(), incomplete)
    os.makedirs(OUT, exist_ok=True)
    for f in os.listdir(OUT):
        if f.endswith(".yaml"):
            os.remove(os.path.join(OUT, f))
    count = 0
    headers = {}
    for header, source, items in files:
        items = [i for i in items if id(i) in keep]
        if items:
            srcs, its = headers.setdefault(header, ([], []))
            srcs.append(source)
            its += items
    for header, (sources, items) in headers.items():
        # The types first, as gen-carbon.py of macosx-sdk writes them:
        # a function may use a type that the file gives later.
        items.sort(key=lambda i: i.kind in ("function", "variable", "uppcalls"))
        dump(header, sources, items)
        count += sum(i.kind in ("function", "uppcalls") for i in items)
    print(f"import-carbon: {count} functions", file=sys.stderr)


if __name__ == "__main__":
    main()
