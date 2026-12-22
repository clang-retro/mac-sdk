/* QD3DExtra/QD3DStorage.h: the UNIX storage calls of QuickDraw 3D, which
   the Mac OS library also exports.
   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Written for clang-retro from "3D Graphics Programming with QuickDraw 3D
   1.5.4" (Apple, 1997). Apple's QuickDraw 3D shared library exports these
   calls, but softqd3d (Quesa) does not implement them. Thus they are
   declared for PowerPC only. A program that calls them must link against
   Apple's library, not softqd3d. No Apple header text is reproduced. */
#ifndef QD3DEXTRA_STORAGE_H
#define QD3DEXTRA_STORAGE_H
#if TARGET_CPU_PPC
#ifdef __cplusplus
extern "C" {
#endif

TQ3StorageObject Q3UnixStorage_New(FILE *stdFile);
TQ3Status Q3UnixStorage_Set(TQ3StorageObject storage, FILE *stdFile);
TQ3Status Q3UnixStorage_Get(TQ3StorageObject storage, FILE **stdFile);
TQ3ObjectType Q3UnixStorage_GetType(TQ3StorageObject storage);
TQ3StorageObject Q3UnixPathStorage_New(const char *pathName);
TQ3Status Q3UnixPathStorage_Set(TQ3StorageObject storage, const char *pathName);
TQ3Status Q3UnixPathStorage_Get(TQ3StorageObject storage, char *pathName);

#ifdef __cplusplus
}
#endif
#endif
#endif
