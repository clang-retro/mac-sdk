/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * (frameworks/DVComponentGlue.framework/Headers/DeviceControl.h) for CarbonLib and for classic PowerPC programs on the classic
 * Mac OS (tools/import-frameworks.py). The calls that the library of the
 * program (CarbonLib, or the Mac OS 9 libraries) does not export are
 * unavailable.
 */
/*
 * DeviceControl.h: the Device Control component of DV devices. A
 * program sends AV/C commands (for example, play and stop) to a DV
 * camera or deck through it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QuickTime DV and FireWire documentation.
 */
#ifndef __DEVICECONTROL__
#define __DEVICECONTROL__

#include <Multiverse.h>
#include <Multiverse.h>

#if TARGET_API_MAC_CARBON || TARGET_RT_MAC_CFM
#ifndef __MV_FRAMEWORK_EXPORTS__
#define __MV_FRAMEWORK_EXPORTS__
#if TARGET_API_MAC_CARBON
#define __MV_CARBON_ONLY
#define __MV_CLASSIC_ONLY __attribute__((__unavailable__("CarbonLib does not export it")))
#else
#define __MV_CARBON_ONLY __attribute__((__unavailable__("Only CarbonLib exports it")))
#define __MV_CLASSIC_ONLY
#endif
#define __MV_NOT_EXPORTED __attribute__((__unavailable__("No library exports it")))
#endif


#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The function that gets the response to an AV/C command. */
typedef UInt32 (*DCResponseHandler)(UInt32 fwCommandObjectID, Ptr responseBuffer, UInt32 responseLength);

/* An AV/C command and the buffer for its response. */
struct DVCTransactionParams {
	Ptr commandBufferPtr;
	UInt32 commandLength;
	Ptr responseBufferPtr;
	UInt32 responseBufferSize;
	DCResponseHandler *responseHandler;
};
typedef struct DVCTransactionParams DVCTransactionParams;

/* Sends the AV/C command of params to the device and gets the response. */
extern ComponentResult DeviceControlDoAVCTransaction(ComponentInstance instance, DVCTransactionParams *params);

/* The selector of the component call. */
enum {
	kDeviceControlDoAVCTransactionSelect = 1
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* TARGET_API_MAC_CARBON || TARGET_RT_MAC_CFM */
#endif /* __DEVICECONTROL__ */
