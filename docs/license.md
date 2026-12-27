# License

Copyright (C) clang-retro contributors.

The clang-retro Mac SDK is free software under the Apache License v2.0
with LLVM Exceptions (`Apache-2.0 WITH LLVM-exception`), the license of
the LLVM Project. The full text is in [LICENSE](../LICENSE). If you
compile a program with the SDK and parts of the SDK go into the program,
the LLVM exception lets you distribute the program without the notices
that sections 4(a), 4(b) and 4(d) of the license ask for.

`defs/` comes from Multiversal Interfaces and stays under the MIT
license (`defs/COPYING.multiversal`); keep that notice with the headers
generated from it. In `defs/QuickTime.yaml`, only the few entries that
Multiversal has are MIT. The others were written for clang-retro from
Inside Macintosh and are under the license of the SDK.
`include/mv/QuickTime.h`, which is made from it, has both licences.

`include/Quesa/` comes from softqd3d (Quesa) and stays under the BSD
3-clause license (`include/Quesa/LICENSE`). The `include/QD3D*.h` files
that include it, and `include/QD3DExtra/`, are under the license of the
SDK.

`include/CoreFoundation/` comes from CF-368.28 of the Darwin sources
and stays under the Apple Public Source License 2.0
(`include/CoreFoundation/APSL-2.0.txt`). Each file tells what we
changed. `defs/MacErrors.yaml` holds the result codes of `MacErrors.h`
of the Darwin sources, also under the APSL 2.0. `defs/carbon/`,
`include/ImageCapture/` and `include/DVComponentGlue/` come from
clang-retro/macosx-sdk and are under the license of the SDK. The
`defs/carbon/` files whose first line names MIT also have items that
came from Multiversal Interfaces (MIT, `defs/COPYING.multiversal`).

Each contributor keeps the copyright in their own work and contributes
it under the same license; refer to [CONTRIBUTING.md](../CONTRIBUTING.md).
