/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * (frameworks/Carbon.framework/Frameworks/ImageCapture.framework/Headers/ICADevice.h) for CarbonLib on the classic Mac OS (tools/import-frameworks.py).
 * The calls that CarbonLib does not export are unavailable.
 */
/*
 * ICADevice.h: the Image Capture interface for device modules: the
 * calls that add and remove the objects and the properties of a camera
 * or a scanner.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture documentation.
 *
 * Each function takes a parameter block and a completion function.
 * With a NULL completion function the call is synchronous.
 */
#ifndef __ICADEVICE__
#define __ICADEVICE__

#include <ImageCapture/ICAApplication.h>

#if TARGET_API_MAC_CARBON

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The head of each parameter block of a device module. */
typedef struct ICDHeader ICDHeader;

/* The function that Image Capture calls when an asynchronous call ends. */
typedef void (*ICDCompletion)(ICDHeader *pb);

struct ICDHeader {
	OSErr err;
	UInt32 refcon;
};

/* Add an object below parentObject. Image Capture sets object. */
struct ICD_NewObjectPB {
	ICDHeader header;
	ICAObject parentObject;
	ICAObjectInfo objectInfo;
	ICAObject object;
};
typedef struct ICD_NewObjectPB ICD_NewObjectPB;

/* Remove an object. */
struct ICD_DisposeObjectPB {
	ICDHeader header;
	ICAObject object;
};
typedef struct ICD_DisposeObjectPB ICD_DisposeObjectPB;

/* Add a property to an object. Image Capture sets property. */
struct ICD_NewPropertyPB {
	ICDHeader header;
	ICAObject object;
	ICAPropertyInfo propertyInfo;
	ICAProperty property;
};
typedef struct ICD_NewPropertyPB ICD_NewPropertyPB;

/* Remove a property. */
struct ICD_DisposePropertyPB {
	ICDHeader header;
	ICAProperty property;
};
typedef struct ICD_DisposePropertyPB ICD_DisposePropertyPB;

#pragma options align=reset

/* Adds an object to the object tree of the device. */
extern OSErr ICDNewObject(ICD_NewObjectPB *pb, ICDCompletion completion);

/* Removes an object from the object tree of the device. */
extern OSErr ICDDisposeObject(ICD_DisposeObjectPB *pb, ICDCompletion completion);

/* Adds a property to an object. */
extern OSErr ICDNewProperty(ICD_NewPropertyPB *pb, ICDCompletion completion);

/* Removes a property from an object. */
extern OSErr ICDDisposeProperty(ICD_DisposePropertyPB *pb, ICDCompletion completion);

#ifdef __cplusplus
}
#endif

#endif /* TARGET_API_MAC_CARBON */
#endif /* __ICADEVICE__ */
