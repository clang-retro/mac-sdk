/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * (frameworks/Carbon.framework/Frameworks/ImageCapture.framework/Headers/ICACamera.h) for CarbonLib on the classic Mac OS (tools/import-frameworks.py).
 * The calls that CarbonLib does not export are unavailable.
 */
/*
 * ICACamera.h: the property types, the storage values and the messages
 * of digital cameras for Image Capture.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture and PTP (ISO 15740)
 * documentation.
 */
#ifndef __ICACAMERA__
#define __ICACAMERA__

#include <ImageCapture/ICAApplication.h>

#if TARGET_API_MAC_CARBON

/* The camera properties. The values are the PTP device property codes
   in hexadecimal. */
enum {
	kICAPropertyCameraBatteryLevel = '5001',
	kICAPropertyCameraFunctionalMode = '5002',
	kICAPropertyCameraImageSize = '5003',
	kICAPropertyCameraCompressionSetting = '5004',
	kICAPropertyCameraWhiteBalance = '5005',
	kICAPropertyCameraRGBGain = '5006',
	kICAPropertyCameraFNumber = '5007',
	kICAPropertyCameraFocalLength = '5008',
	kICAPropertyCameraFocusDistance = '5009',
	kICAPropertyCameraFocusMode = '500A',
	kICAPropertyCameraExposureMeteringMode = '500B',
	kICAPropertyCameraFlashMode = '500C',
	kICAPropertyCameraExposureTime = '500D',
	kICAPropertyCameraExposureProgramMode = '500E',
	kICAPropertyCameraExposureIndex = '500F',
	kICAPropertyCameraExposureBiasCompensation = '5010',
	kICAPropertyCameraDateTime = '5011',
	kICAPropertyCameraCaptureDelay = '5012',
	kICAPropertyCameraStillCaptureMode = '5013',
	kICAPropertyCameraContrast = '5014',
	kICAPropertyCameraSharpness = '5015',
	kICAPropertyCameraDigitalZoom = '5016',
	kICAPropertyCameraEffectMode = '5017',
	kICAPropertyCameraBurstNumber = '5018',
	kICAPropertyCameraBurstInterval = '5019',
	kICAPropertyCameraTimelapseNumber = '501A',
	kICAPropertyCameraTimelapseInterval = '501B',
	kICAPropertyCameraFocusMeteringMode = '501C'
};

/* The properties of the storage of a camera. */
enum {
	kICAPropertyCameraStorageType = 'stor',
	kICAPropertyCameraFilesystemType = 'fsys',
	kICAPropertyCameraAccessCapability = 'acap',
	kICAPropertyCameraMaxCapacity = 'maxc',
	kICAPropertyCameraFreeSpaceInBytes = 'fres',
	kICAPropertyCameraFreeSpaceInImages = 'frei',
	kICAPropertyCameraStorageDescription = 'stod',
	kICAPropertyCameraVolumeLabel = 'voll'
};

/* Other camera properties. */
enum {
	kICAPropertyCameraIcon = 'icon',
	kICAPropertyCameraSupportedMessages = 'msgs'
};

/* The values of kICAPropertyCameraStorageType. */
enum {
	kICAStorageFixedROM = 1,
	kICAStorageRemovableROM = 2,
	kICAStorageFixedRAM = 3,
	kICAStorageRemovableRAM = 4
};

/* The values of kICAPropertyCameraFilesystemType. */
enum {
	kICAFileystemGenericFlat = 1,
	kICAFileystemGenericHierarchical = 2,
	kICAFileystemDCF = 3
};

/* The values of kICAPropertyCameraAccessCapability. */
enum {
	kICAAccessReadWrite = 0,
	kICAAccessReadOnly = 1,
	kICAAccessReadOnlyWithObjectDeletion = 2
};

/* The messages that a camera accepts. */
enum {
	kICAMessageCameraCaptureNewImage = 'ccni',
	kICAMessageCameraDeleteOne = 'del1',
	kICAMessageCameraDeleteAll = 'dela',
	kICAMessageCameraSyncClock = 'sclk',
	kICAMessageCameraUploadData = 'load'
};

#endif /* TARGET_API_MAC_CARBON */
#endif /* __ICACAMERA__ */
