#!/bin/sh
# Build LLVM's unwinder (libunwind.a) for 68k and PowerPC. Both C++
# libraries use it: libstdc++ (runtime/build-libstdcxx.sh) and libc++
# (runtime/build-libcxx.sh).
#
#   CLANG=... LLVM_SRC=... runtime/build-libunwind.sh [OUT]
#
#   CLANG     clang-retro's clang (default: clang on the PATH); clang++ and
#             llvm-ar are taken from the same directory
#   LLVM_SRC  a clang-retro/llvm checkout (only libunwind is read)
#   CPUS      the CPUs to build for (default: "m68k ppc")
#   WORK      the build directory (default: a temporary directory)
#   OUT       where the C library is, and where to put libunwind.a
#             (default: lib/ in the SDK)
#
# It writes OUT/m68k/libunwind.a and OUT/ppc/libunwind.a.
#
# The unwinder reads the DWARF call frame information on 68k (the
# .eh_frame between __eh_frame_start and __eh_frame_end of codelink.py),
# and the traceback tables at the end of each function on PowerPC. It has
# no threads. docs/cxx.md tells more.
set -e
here=$(cd "$(dirname "$0")" && pwd)
sdk=$(dirname "$here")
: "${LLVM_SRC:?set LLVM_SRC to a clang-retro/llvm checkout}"
CLANG=${CLANG:-clang}
bindir=$(dirname "$(command -v "$CLANG")")
CPUS=${CPUS:-m68k ppc}
out=${1:-$sdk/lib}
out=$(cd "$out" && pwd)
LLVM_SRC=$(cd "$LLVM_SRC" && pwd)
[ -f "$out/include/stdio.h" ] ||
  { echo "no C library in $out: run runtime/build-libc.sh first" >&2; exit 1; }
if [ -z "$WORK" ]; then
  WORK=$(mktemp -d "${TMPDIR:-/tmp}/macunwind.XXXXXX")
  trap 'rm -rf "$WORK"' EXIT
fi
mkdir -p "$WORK"

for cpu in $CPUS; do
  case $cpu in
  m68k) target=m68k-apple-macos flags="-mcpu=68000 -mcmodel=large" ;;
  ppc) target=powerpc-apple-macos9 flags="" ;;
  *) echo "unknown CPU $cpu" >&2; exit 1 ;;
  esac
  mkdir -p "$out/$cpu"
  uw=$WORK/unwind-$cpu
  rm -rf "$uw"
  mkdir -p "$uw"
  uwflags="--target=$target $flags -ffunction-sections -fdata-sections -O2
    -isystem $out/include -I$LLVM_SRC/libunwind/include
    -D_LIBUNWIND_HAS_NO_THREADS -D_LIBUNWIND_IS_NATIVE_ONLY -DNDEBUG
    -funwind-tables"
  [ $cpu = m68k ] && uwflags="$uwflags -D_LIBUNWIND_IS_BAREMETAL"
  for f in libunwind.cpp UnwindLevel1.c UnwindLevel1-gcc-ext.c \
           Unwind_AIXExtras.cpp UnwindRegistersSave.S UnwindRegistersRestore.S; do
    case $f in
    *.cpp) cc="$bindir/clang++ -std=c++17 -fno-exceptions -fno-rtti -nostdinc++" ;;
    *.c) cc="$bindir/clang -std=c99" ;;
    # clang's assembler does not take the XCOFF directives of these files;
    # runtime/unwind/xcoff-ppc.c has their two functions.
    *.S) [ $cpu = ppc ] && continue; cc="$bindir/clang" ;;
    esac
    $cc $uwflags -c "$LLVM_SRC/libunwind/src/$f" -o "$uw/${f%.*}.o"
  done
  if [ $cpu = ppc ]; then
    "$bindir/clang" $uwflags -Wall -Wextra -Werror \
      -c "$here/unwind/xcoff-ppc.c" -o "$uw/xcoff-ppc.o"
  fi
  rm -f "$out/$cpu/libunwind.a"
  "$bindir/llvm-ar" rcs "$out/$cpu/libunwind.a" "$uw"/*.o
  echo "$cpu: $out/$cpu/libunwind.a"
done
