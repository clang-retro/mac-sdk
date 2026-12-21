#!/bin/sh
# Build LLVM's C++ library (libc++.a and libc++abi.a) for 68k and PowerPC,
# compiled by clang over the C library of runtime/build-libc.sh and the
# unwinder of runtime/build-libunwind.sh.
#
#   CLANG=... LLVM_SRC=... runtime/build-libcxx.sh [OUT]
#
#   CLANG     clang-retro's clang (default: clang on the PATH); clang++,
#             llvm-ar, llvm-ranlib and llvm-nm are taken from the same
#             directory
#   LLVM_SRC  a clang-retro/llvm checkout (runtimes, libcxx, libcxxabi,
#             libunwind, cmake and llvm/cmake are read)
#   CPUS      the CPUs to build for (default: "m68k ppc")
#   WORK      the build directory (default: a temporary directory)
#   OUT       where the C library is, and where to put the C++ library
#             (default: lib/ in the SDK, where tools/macapp.py looks)
#
# It writes:
#   OUT/include/c++/v1/                   the headers
#   OUT/include/c++/v1/m68k-apple-macos/  __config_site for 68k
#   OUT/include/c++/v1/powerpc-apple-macos9/
#                                         __config_site for PowerPC
#   OUT/m68k/ and OUT/ppc/                libc++.a, libc++abi.a and
#                                         libunwind.a
#
# Needs cmake and ninja. docs/cxx.md tells more.
set -e
here=$(cd "$(dirname "$0")" && pwd)
sdk=$(dirname "$here")
: "${LLVM_SRC:?set LLVM_SRC to a clang-retro/llvm checkout}"
CLANG=${CLANG:-clang}
clang=$(command -v "$CLANG")
bindir=$(dirname "$clang")
CPUS=${CPUS:-m68k ppc}
out=${1:-$sdk/lib}
out=$(cd "$out" && pwd)
LLVM_SRC=$(cd "$LLVM_SRC" && pwd)
[ -f "$out/include/stdio.h" ] ||
  { echo "no C library in $out: run runtime/build-libc.sh first" >&2; exit 1; }
if [ -z "$WORK" ]; then
  WORK=$(mktemp -d "${TMPDIR:-/tmp}/maclibcxx.XXXXXX")
  trap 'rm -rf "$WORK"' EXIT
fi
mkdir -p "$WORK"
WORK=$(cd "$WORK" && pwd)
export CLANG LLVM_SRC CPUS WORK

# Both C++ libraries throw through the same unwinder.
sh "$here/build-libunwind.sh" "$out"

for cpu in $CPUS; do
  case $cpu in
  m68k) target=m68k-apple-macos flags="-mcpu=68000 -mcmodel=large" ;;
  ppc) target=powerpc-apple-macos9 flags="" ;;
  *) echo "unknown CPU $cpu" >&2; exit 1 ;;
  esac
  # Each function and object in its own section, so that the linkers
  # leave out what a program does not use. The C library's headers come
  # after libc++'s (CMake adds those with -I).
  flags="$flags -ffunction-sections -fdata-sections -isystem $out/include"
  # The library's own sources: the C library has clock_gettime with
  # CLOCK_MONOTONIC (runtime/libc), but does not say so with _POSIX_TIMERS,
  # which libc++ reads to select it. std::random_device uses arc4random
  # (picolibc), which gets its key from getentropy (runtime/libc), not
  # /dev/urandom, which classic Mac OS does not have. The sources do not
  # need the compiler's macro Macintosh, a name in <text_encoding>.
  srcflags="-D_POSIX_TIMERS=1 -UMacintosh -D_LIBCPP_USING_ARC4_RANDOM"
  # The C library has no __cxa_thread_atexit_impl, so libc++abi keeps its
  # own list of thread_local destructors for each thread.
  build=$WORK/libcxx-$cpu
  stage=$WORK/stage-$cpu
  rm -rf "$build" "$stage"
  cmake -G Ninja -S "$LLVM_SRC/runtimes" -B "$build" \
    -DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi" \
    -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_BUILD_TYPE=MinSizeRel \
    -DCMAKE_C_COMPILER="$bindir/clang" -DCMAKE_CXX_COMPILER="$bindir/clang++" \
    -DCMAKE_C_COMPILER_TARGET=$target -DCMAKE_CXX_COMPILER_TARGET=$target \
    -DCMAKE_C_FLAGS="$flags $srcflags" \
    -DCMAKE_CXX_FLAGS="$flags $srcflags -D_GNU_SOURCE" \
    -DCMAKE_AR="$bindir/llvm-ar" -DCMAKE_RANLIB="$bindir/llvm-ranlib" \
    -DCMAKE_NM="$bindir/llvm-nm" \
    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
    -DCMAKE_INSTALL_PREFIX="$stage" \
    -DLLVM_INCLUDE_TESTS=OFF -DLLVM_ENABLE_PER_TARGET_RUNTIME_DIR=OFF \
    -DRUNTIMES_USE_LIBC=picolibc \
    -DLIBCXX_ENABLE_SHARED=OFF -DLIBCXX_ENABLE_STATIC=ON \
    -DLIBCXX_ENABLE_EXCEPTIONS=ON -DLIBCXX_ENABLE_RTTI=ON \
    -DLIBCXX_ENABLE_THREADS=ON -DLIBCXX_HAS_PTHREAD_API=ON \
    -DLIBCXX_ENABLE_MONOTONIC_CLOCK=ON \
    -DLIBCXX_ENABLE_LOCALIZATION=ON -DLIBCXX_ENABLE_WIDE_CHARACTERS=ON \
    -DLIBCXX_ENABLE_UNICODE=ON -DLIBCXX_ENABLE_FILESYSTEM=ON \
    -DLIBCXX_ENABLE_RANDOM_DEVICE=ON \
    -DLIBCXX_ENABLE_TIME_ZONE_DATABASE=OFF \
    -DLIBCXX_ENABLE_EXPERIMENTAL_LIBRARY=ON \
    -DLIBCXX_INCLUDE_BENCHMARKS=OFF -DLIBCXX_INCLUDE_TESTS=OFF \
    -DLIBCXX_INCLUDE_DOCS=OFF \
    -DLIBCXX_CXX_ABI=libcxxabi -DLIBCXX_USE_COMPILER_RT=OFF \
    -DLIBCXX_ENABLE_STATIC_ABI_LIBRARY=OFF \
    -DLIBCXXABI_ENABLE_SHARED=OFF -DLIBCXXABI_ENABLE_STATIC=ON \
    -DLIBCXXABI_ENABLE_EXCEPTIONS=ON -DLIBCXXABI_ENABLE_THREADS=ON \
    -DLIBCXXABI_HAS_PTHREAD_API=ON \
    -DLIBCXXABI_HAS_CXA_THREAD_ATEXIT_IMPL=OFF \
    -DLIBCXXABI_NON_DEMANGLING_TERMINATE=ON \
    -DLIBCXXABI_USE_LLVM_UNWINDER=OFF -DLIBCXXABI_USE_COMPILER_RT=OFF \
    -DLIBCXXABI_INCLUDE_TESTS=OFF \
    >"$WORK/cmake-$cpu.log" 2>&1 || { tail -30 "$WORK/cmake-$cpu.log" >&2; exit 1; }
  ninja -C "$build" install-cxx install-cxxabi >"$WORK/build-$cpu.log" 2>&1 || {
    grep -E -A6 'error|FAILED' "$WORK/build-$cpu.log" | head -80 >&2; exit 1; }
  # The headers are the same for both targets but for __config_site,
  # which goes in a directory named after the target.
  mkdir -p "$out/include/c++/v1/$target"
  cp -R "$stage/include/c++/v1/." "$out/include/c++/v1/"
  mv "$out/include/c++/v1/__config_site" "$out/include/c++/v1/$target/__config_site"
  # The compilers for classic Mac OS define Macintosh, which is also the
  # name of an encoding in <text_encoding>. The header keeps the macro
  # out while it is read, and gives it back at its end.
  te=$out/include/c++/v1/text_encoding
  awk 'NR == 1 { print "#pragma push_macro(\"Macintosh\")"; print "#undef Macintosh" }
       { print }
       END { print "#pragma pop_macro(\"Macintosh\")" }' "$te" >"$te.new"
  mv "$te.new" "$te"
  cp "$stage/lib/libc++.a" "$stage/lib/libc++abi.a" "$out/$cpu/"
  echo "$cpu: $out/$cpu/libc++.a, libc++abi.a and libunwind.a"
done
