#!/bin/sh
# Build the C library for 68k and PowerPC: picolibc (stdio, stdlib,
# string, math, ...) and the Mac layer under it in runtime/libc/ (files
# over the File Manager, console output, malloc over the Memory Manager,
# time, startup and exit).
#
#   CLANG=... PICOLIBC_SRC=... runtime/build-libc.sh [OUT]
#
#   CLANG         clang-retro's clang (default: clang on the PATH); llvm-ar
#                 is taken from the same directory
#   PICOLIBC_SRC  a clang-retro/picolibc checkout
#   OUT           where to put include/ (picolibc's headers) and
#                 m68k/, ppc/ (libc.a, libmacos.a) and ppc-carbon/
#                 (libmacos.a for Carbon programs) (default: lib/ in
#                 the SDK, where tools/macapp.py looks)
#
# Needs meson and ninja. Build the runtime library (runtime/build.sh) too:
# picolibc calls the compiler's helpers.
set -e
here=$(cd "$(dirname "$0")" && pwd)
sdk=$(dirname "$here")
: "${PICOLIBC_SRC:?set PICOLIBC_SRC to a clang-retro/picolibc checkout}"
CLANG=${CLANG:-clang}
clang=$(command -v "$CLANG")
bindir=$(dirname "$clang")
out=${1:-$sdk/lib}
mkdir -p "$out"
out=$(cd "$out" && pwd)
work=$(mktemp -d "${TMPDIR:-/tmp}/maclibc.XXXXXX")
trap 'rm -rf "$work"' EXIT

# build_layer DIR DEFINES: compile runtime/libc/*.c into
# OUT/DIR/libmacos.a and runtime/libc/window/*.c into
# OUT/DIR/libmacconsole.a for $target, with the C preprocessor flags
# DEFINES. One archive member per file; each function and each variable
# has its own section, so the linkers keep only the ones that a program
# uses.
build_layer() {
  mkdir -p "$out/$1"
  for part in macos:libc macconsole:libc/window; do
    name=${part%%:*}
    obj="$work/$name-$1"
    mkdir -p "$obj"
    for f in "$here/${part#*:}"/*.c; do
      "$CLANG" --target=$target $mflags $2 -O2 -ffreestanding -ffunction-sections \
        -fdata-sections -Wall -Wextra -Werror \
        -isystem "$out/include" -I "$sdk/include" \
        -c "$f" -o "$obj/$(basename "$f" .c).o"
    done
    lib=$out/$1/lib$name.a
    rm -f "$lib"
    "$bindir/llvm-ar" rcs "$lib" "$obj"/*.o
  done
}

for cpu in m68k ppc; do
  case $cpu in
    m68k) target=m68k-apple-macos; family=m68k; cpuname=68000; flags="'-mcpu=68000', '-mcmodel=large', "
      mflags="-mcmodel=large" ;;
    ppc) target=powerpc-apple-macos9; family=powerpc; cpuname=ppc; flags=""; mflags="" ;;
  esac
  cat > "$work/cross-$cpu.txt" <<EOF
[binaries]
c = ['$clang', '--target=$target', $flags'-nostdlib']
ar = '$bindir/llvm-ar'
nm = '$bindir/llvm-nm'
strip = '$bindir/llvm-strip'

[host_machine]
system = 'none'
cpu_family = '$family'
cpu = '$cpuname'
endian = 'big'

[properties]
skip_sanity_check = true
EOF
  # No debug information: clang cannot write it for XCOFF yet.
  meson setup "$work/build-$cpu" "$PICOLIBC_SRC" \
    --cross-file "$work/cross-$cpu.txt" --prefix="$work/install-$cpu" \
    -Ddebug=false -Doptimization=s -Dmultilib=false -Dpicocrt=false \
    -Dsemihost=false -Dtests=false -Dsingle-thread=true \
    -Dthread-local-storage=false -Dspecsdir=none -Dposix-console=true \
    -Denable-malloc=false -Dnewlib-global-errno=true \
    >"$work/setup-$cpu.log" 2>&1 || { tail -20 "$work/setup-$cpu.log"; exit 1; }
  ninja -C "$work/build-$cpu" install >"$work/build-$cpu.log" 2>&1 ||
    { grep -E '^FAILED|error' "$work/build-$cpu.log" | head -20; exit 1; }
  mkdir -p "$out/$cpu"
  cp "$work/install-$cpu/lib/libc.a" "$out/$cpu/libc.a"
  # The headers are the same for both CPUs.
  # Keep the C++ library's headers (include/c++) that
  # build-libstdcxx.sh installed before.
  if [ $cpu = m68k ]; then
    if [ -d "$out/include/c++" ]; then
      mv "$out/include/c++" "$work/c++.keep"
    fi
    rm -rf "$out/include"
    cp -R "$work/install-$cpu/include" "$out/include"
    if [ -d "$work/c++.keep" ]; then
      mv "$work/c++.keep" "$out/include/c++"
    fi
    # The Mac layer's own headers (pthread.h, dlfcn.h, sys/utsname.h).
    cp -R "$here"/libc/include/. "$out/include/"
  fi

  # The Mac layer (libmacos.a) and the console window (libmacconsole.a,
  # which tools/macapp.py --console window links before libmacos.a in
  # place of its console file). On PowerPC they are built two times: for
  # classic programs (ppc/) and for Carbon programs (ppc-carbon/,
  # TARGET_API_MAC_CARBON=1), which may call only what CarbonLib exports.
  # Carbon programs use the C library (libc.a) of ppc/.
  build_layer "$cpu" ""
  if [ $cpu = ppc ]; then
    build_layer ppc-carbon "-DTARGET_API_MAC_CARBON=1"
  fi
  carbon=
  [ $cpu = ppc ] && carbon=" (and ppc-carbon/)"
  echo "$cpu: $out/$cpu/libc.a, libmacos.a and libmacconsole.a$carbon"
done
