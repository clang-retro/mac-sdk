/* QD3DExtra/QD3DView.h: a view call of QuickDraw 3D 1.5.
   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Written for clang-retro from "3D Graphics Programming with QuickDraw 3D
   1.5.4" (Apple, 1997). Apple's QuickDraw 3D shared library exports these
   calls, but softqd3d (Quesa) does not implement them. Thus they are
   declared for PowerPC only. A program that calls them must link against
   Apple's library, not softqd3d. No Apple header text is reproduced. */
#ifndef QD3DEXTRA_VIEW_H
#define QD3DEXTRA_VIEW_H
#if TARGET_CPU_PPC
#ifdef __cplusplus
extern "C" {
#endif

TQ3Status Q3View_SubmitWriteData(TQ3ViewObject view, TQ3Size size, void *data, void *deleteData);

#ifdef __cplusplus
}
#endif
#endif
#endif
