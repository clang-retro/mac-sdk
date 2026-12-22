/* QD3DExtra/QD3DRenderer.h: the draw region calls of QuickDraw 3D.
   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Written for clang-retro from "3D Graphics Programming with QuickDraw 3D
   1.5.4" (Apple, 1997). Apple's QuickDraw 3D shared library exports these
   calls, but softqd3d (Quesa) does not implement them. Thus they are
   declared for PowerPC only. A program that calls them must link against
   Apple's library, not softqd3d. No Apple header text is reproduced. */
#ifndef QD3DEXTRA_RENDERER_H
#define QD3DEXTRA_RENDERER_H
#if TARGET_CPU_PPC
#ifdef __cplusplus
extern "C" {
#endif
#pragma options align=power

typedef struct TQ3XDrawRegionPrivate *TQ3XDrawRegion;

enum {
    kQ3XDrawRegionServicesNoneFlag = 0,
    kQ3XDrawRegionServicesClearFlag = 1 << 0,
    kQ3XDrawRegionServicesDontLockDDSurfaceFlag = 1 << 1
};
typedef TQ3Uns32 TQ3XDrawRegionServices;

typedef struct TQ3XColorDescriptor {
    TQ3Uns32 redShift;
    TQ3Uns32 redMask;
    TQ3Uns32 greenShift;
    TQ3Uns32 greenMask;
    TQ3Uns32 blueShift;
    TQ3Uns32 blueMask;
    TQ3Uns32 alphaShift;
    TQ3Uns32 alphaMask;
} TQ3XColorDescriptor;

typedef struct TQ3XDrawRegionDescriptor {
    TQ3Uns32 width;
    TQ3Uns32 height;
    TQ3Uns32 rowBytes;
    TQ3Uns32 pixelSize;
    TQ3XDevicePixelType pixelType;
    TQ3XColorDescriptor colorDescriptor;
    TQ3Endian bitOrder;
    TQ3Endian byteOrder;
    TQ3Bitmap *clipMask;
} TQ3XDrawRegionDescriptor;

typedef void (*TQ3XDrawRegionRendererPrivateDeleteMethod)(void *rendererPrivate);

TQ3Status Q3XDrawContext_GetDrawRegion(TQ3DrawContextObject drawContext, TQ3XDrawRegion *drawRegion);
TQ3Status Q3XDrawRegion_GetNextRegion(TQ3XDrawRegion drawRegion, TQ3XDrawRegion *nextDrawRegion);
TQ3Status Q3XDrawRegion_Start(TQ3XDrawRegion drawRegion, TQ3XDrawRegionServices services, TQ3XDrawRegionDescriptor **descriptor);
TQ3Status Q3XDrawRegion_StartAccessToImageBuffer(TQ3XDrawRegion drawRegion, TQ3XDrawRegionServices services, TQ3XDrawRegionDescriptor **descriptor, void **image);
TQ3Status Q3XDrawRegion_End(TQ3XDrawRegion drawRegion);
TQ3Status Q3XDrawRegion_IsActive(TQ3XDrawRegion drawRegion, TQ3Boolean *isActive);
TQ3Status Q3XDrawRegion_GetClipFlags(TQ3XDrawRegion drawRegion, TQ3XClipMaskState *clipMaskState);
TQ3Status Q3XDrawRegion_GetClipMask(TQ3XDrawRegion drawRegion, TQ3Bitmap **clipMask);
TQ3Status Q3XDrawRegion_GetClipRegion(TQ3XDrawRegion drawRegion, RgnHandle *rgnHandle);
TQ3Status Q3XDrawRegion_GetGDHandle(TQ3XDrawRegion drawRegion, GDHandle *gdHandle);
TQ3Status Q3XDrawRegion_GetDeviceOffsetX(TQ3XDrawRegion drawRegion, float *deviceOffsetX);
TQ3Status Q3XDrawRegion_GetDeviceOffsetY(TQ3XDrawRegion drawRegion, float *deviceOffsetY);
TQ3Status Q3XDrawRegion_GetDeviceScaleX(TQ3XDrawRegion drawRegion, float *deviceScaleX);
TQ3Status Q3XDrawRegion_GetDeviceScaleY(TQ3XDrawRegion drawRegion, float *deviceScaleY);
TQ3Status Q3XDrawRegion_GetDeviceTransform(TQ3XDrawRegion drawRegion, TQ3Matrix4x4 **deviceTransform);
TQ3Status Q3XDrawRegion_GetWindowOffsetX(TQ3XDrawRegion drawRegion, float *windowOffsetX);
TQ3Status Q3XDrawRegion_GetWindowOffsetY(TQ3XDrawRegion drawRegion, float *windowOffsetY);
TQ3Status Q3XDrawRegion_GetWindowScaleX(TQ3XDrawRegion drawRegion, float *windowScaleX);
TQ3Status Q3XDrawRegion_GetWindowScaleY(TQ3XDrawRegion drawRegion, float *windowScaleY);
TQ3Status Q3XDrawRegion_GetRendererPrivate(TQ3XDrawRegion drawRegion, void **rendererPrivate);
TQ3Status Q3XDrawRegion_SetRendererPrivate(TQ3XDrawRegion drawRegion, const void *rendererPrivate, TQ3XDrawRegionRendererPrivateDeleteMethod deleteMethod);

#pragma options align=reset
#ifdef __cplusplus
}
#endif
#endif
#endif
