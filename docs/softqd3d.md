# QuickDraw 3D (softqd3d)

Programs can use QuickDraw 3D through
[softqd3d](https://github.com/clang-retro/softqd3d). softqd3d is the
clang-retro fork of Quesa, the open-source implementation of the
QuickDraw 3D API. It builds with this SDK, for PowerPC and for 68k.

## Summary

| Item | Value |
| --- | --- |
| Source | <https://github.com/clang-retro/softqd3d>, branch `classic` (Quesa commit `883c9a0d`, July 2007, and the clang-retro changes) |
| License | BSD 3-clause (Quesa's license) |
| Build script | `Development/Projects/Classic/build.sh SYSROOT OUT [ppc|68k]` in softqd3d |
| Library | `OUT/ppc/libsoftqd3d.a`, `OUT/m68k/libsoftqd3d.a` |
| Headers | In the SDK: `include/QD3D*.h` and `include/Quesa/`. The build also writes them to `OUT/include/`. |
| PowerPC | Draws with Apple OpenGL through AGL (Mac OS 8.6 to 9.2.2) |
| 68k | Draws with [softgl](https://github.com/clang-retro/softgl) through its AGL calls. A 68000 without an FPU is sufficient. |

## Build

`SYSROOT` is the classic Mac OS sysroot of the toolchain, or this source
tree. For this source tree, set `LIB` to the directory of the libraries
(`runtime/build.sh`, `runtime/build-libc.sh` and a C++ library):

```sh
git clone -b classic https://github.com/clang-retro/softqd3d
CLANG=/path/to/clang LIB=/path/to/lib \
  softqd3d/Development/Projects/Classic/build.sh /path/to/mac-sdk out
```

The documents of softqd3d (`docs/build.md`) tell how to link a program
for each CPU, and list the changes from Quesa.

## Build a program

- Compile at least one source file as C++. `macapp.py` links the C++
  library only for a program that has C++ sources.
- Include `QD3D.h`, `QD3DGeometry.h` and the other QuickDraw 3D names,
  or the `Quesa*.h` names.
- Each header sets the QuickDraw 3D alignment (`#pragma options align=power`)
  for its own structures, and restores the previous alignment at its end.

## Headers in the SDK

The SDK has the QuickDraw 3D headers, so a program compiles without a
softqd3d build. To link it, the program needs `libsoftqd3d.a`.

| File | Contents |
| --- | --- |
| `include/Quesa/` | The headers of softqd3d (`SDK/Includes/Quesa/`), and `LICENSE`, the BSD license of Quesa |
| `include/QD3D*.h` | The 22 names of the QuickDraw 3D 1.6 headers. Each one includes `Multiverse.h` and the Quesa header with the same contents. |

The headers include `<stdio.h>`, `<inttypes.h>`, `<math.h>` and
`<float.h>`. The C library of the sysroot gives them. `tests/all.c`
compiles without a C library, so `tests/libc/` has small stand-ins for
the first three.

`include/QD3DExtra/` has our own declarations of 31 calls that Apple's
QuickDraw 3D library exports and softqd3d does not have: the draw region
calls (`Q3XDrawRegion_Start`, ...), the UNIX storage calls, the custom
attribute and element class calls, and `Q3View_SubmitWriteData`. We
wrote them from "3D Graphics Programming with QuickDraw 3D 1.5.4". The
matching `QD3D*.h` header includes them after the Quesa header. They are
declared for PowerPC only. A program that calls them must link against
Apple's library on the Mac, because softqd3d does not have them.

There are no headers for `QD3DAcceleration.h` (the RAVE driver API) and
`QD3DWinViewer.h` (Windows only).

`QD3DRenderer.h` and `RAVE.h` can be in the same program. When `RAVE.h`
comes first, `QD3DRenderer.h` uses the RAVE constants of `RAVE.h`.

Do not edit the files in `include/Quesa/`. Change them in softqd3d, and
then copy them again:

```sh
python3 tools/import-qd3d.py /path/to/softqd3d
```

## Test

`tests/run.sh` builds softqd3d for PowerPC and runs its test
(`tests/classic/qd3dtest.cpp`) in `tools/simppc.py` when `SOFTQD3D_SRC`
names a softqd3d checkout (with `LLVM_SRC` and `PICOLIBC_SRC`). The fake
OpenGL of `tools/fakegl.py` does the drawing. The GitHub workflow gets
the `classic` branch and runs the test. The 68k test runs in the CI of
softqd3d.
