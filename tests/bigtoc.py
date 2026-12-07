#!/usr/bin/env python3
"""Print a C file with a TOC that is larger than 32 KiB, for tests/run.sh.

The file defines 12000 global ints and a function, bigtoc_sum, that adds
them up. Each global needs its own TOC entry (4 bytes), so the TOC is
about 48 KiB. tests/bigtoc.cpp calls bigtoc_sum and checks the result,
and throws a C++ exception through it. Thus the test checks that
peflink.py moves the TOC anchor (r2) into the TOC, and that the
function descriptors and the exception information agree with it.

Copyright (C) clang-retro contributors.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""
N = 12000


def main():
    """Print the C file."""
    print("/* Made by tests/bigtoc.py. */")
    for i in range(N):
        print(f"int bigtoc_g{i} = {i};")
    print("int bigtoc_sum(int (*check)(int));")
    print("int bigtoc_sum(int (*check)(int))\n{\n  int s = 0;")
    for i in range(N):
        print(f"  s += bigtoc_g{i};")
    print("  return check(s);\n}")
    print(f"const int bigtoc_expect = {sum(range(N))};")


if __name__ == "__main__":
    main()
