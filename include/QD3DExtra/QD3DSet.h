/* QD3DExtra/QD3DSet.h: the custom attribute and element calls of
   QuickDraw 3D 1.5.
   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Written for clang-retro from "3D Graphics Programming with QuickDraw 3D
   1.5.4" (Apple, 1997). Apple's QuickDraw 3D shared library exports these
   calls, but softqd3d (Quesa) does not implement them. Thus they are
   declared for PowerPC only. A program that calls them must link against
   Apple's library, not softqd3d. No Apple header text is reproduced. */
#ifndef QD3DEXTRA_SET_H
#define QD3DEXTRA_SET_H
#if TARGET_CPU_PPC
#ifdef __cplusplus
extern "C" {
#endif

typedef struct TQ3ObjectClassPrivate *TQ3ObjectClass;

TQ3ObjectClass Q3AttributeClass_Register(TQ3AttributeType attributeType, const char *creatorName, TQ3Uns32 sizeOfElement, TQ3XMetaHandler metaHandler);
TQ3ObjectClass Q3ElementClass_Register(TQ3ElementType elementType, const char *name, TQ3Uns32 sizeOfElement, TQ3XMetaHandler metaHandler);
TQ3Status Q3ElementType_GetElementSize(TQ3ElementType elementType, TQ3Uns32 *sizeOfElement);

#ifdef __cplusplus
}
#endif
#endif
#endif
