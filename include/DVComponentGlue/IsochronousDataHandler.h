/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * (frameworks/DVComponentGlue.framework/Headers/IsochronousDataHandler.h) for CarbonLib and for classic PowerPC programs on the classic
 * Mac OS (tools/import-frameworks.py). The calls that the library of the
 * program (CarbonLib, or the Mac OS 9 libraries) does not export are
 * unavailable.
 */
/*
 * IsochronousDataHandler.h: the Isochronous Data Handler (IDH)
 * component. A program finds DV devices, opens one, and reads and
 * writes DV frames through it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QuickTime DV and FireWire documentation.
 *
 * The device list and the device configurations are QuickTime atom
 * containers with the kIDH...AtomType atoms.
 */
#ifndef __ISOCHRONOUSDATAHANDLER__
#define __ISOCHRONOUSDATAHANDLER__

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

/* The component type and subtypes. */
enum {
	kIDHComponentType = 'ihlr',
	kIDHSubtypeDV = 'dv  ',
	kIDHSubtypeFireWireConference = 'fwc '
};

/* The version of the interface. */
enum {
	kIDHInterfaceVersion1 = 1
};

/* The atom types of the device list and the device configurations. */
enum {
	kIDHDeviceListAtomType = 'dlst',
	kIDHDeviceAtomType = 'devc',
	kIDHIsochServiceAtomType = 'isoc',
	kIDHIsochModeAtomType = 'mode',
	kIDHDeviceIDType = 'dvid',
	kIDHDefaultIOType = 'dfio',
	kIDHIsochVersionAtomType = 'iver',
	kIDHUniqueIDType = 'unid',
	kIDHNameAtomType = 'name',
	kIDHUseCMPAtomType = 'ucmp',
	kIDHIsochMediaType = 'av  ',
	kIDHDataTypeAtomType = 'dtyp',
	kIDHDataSizeAtomType = 'dsiz',
	kIDHDataBufferSizeAtomType = 'dbuf',
	kIDHDataIntervalAtomType = 'intv',
	kIDHDataIODirectionAtomType = 'ddir',
	kIDHSoundMediaAtomType = 'soun',
	kIDHSoundTypeAtomType = 'type',
	kIDHSoundChannelCountAtomType = 'ccnt',
	kIDHSoundSampleSizeAtomType = 'ssiz',
	kIDHSoundSampleRateAtomType = 'srat',
	kIDHVideoMediaAtomType = 'vide',
	kIDHVideoDimensionsAtomType = 'dimn',
	kIDHVideoResolutionAtomType = 'resl',
	kIDHVideoRefreshRateAtomType = 'refr',
	kIDHVideoPixelTypeAtomType = 'pixl',
	kIDHVideoDecompressorAtomType = 'deco',
	kIDHVideoDecompressorTypeAtomType = 'dety',
	kIDHVideoDecompressorContinuousAtomType = 'cont',
	kIDHVideoDecompressorComponentAtomType = 'cmpt'
};

/* The directions of the data of a device. */
enum {
	kIDHDataTypeIsInput = 1,
	kIDHDataTypeIsOutput = 2,
	kIDHDataTypeIsInputAndOutput = 4
};

/* The permissions of IDHOpenDevice and IDHCloseDevice. */
enum {
	kIDHOpenForReadTransactions = 1,
	kIDHOpenForWriteTransactions = 2,
	kIDHOpenWithExclusiveAccess = 4,
	kIDHOpenWithHeldBuffers = 8,
	kIDHCloseForReadTransactions = 16,
	kIDHCloseForWriteTransactions = 32
};

/* The error codes. */
enum {
	kIDHErrDeviceDisconnected = -14101,
	kIDHErrInvalidDeviceID = -14102,
	kIDHErrDeviceInUse = -14104,
	kIDHErrDeviceNotOpened = -14105,
	kIDHErrDeviceBusy = -14106,
	kIDHErrDeviceReadError = -14107,
	kIDHErrDeviceWriteError = -14108,
	kIDHErrDeviceNotConfigured = -14109,
	kIDHErrDeviceList = -14110,
	kIDHErrCompletionPending = -14111,
	kIDHErrDeviceTimeout = -14112,
	kIDHErrInvalidIndex = -14113,
	kIDHErrDeviceCantRead = -14114,
	kIDHErrDeviceCantWrite = -14115,
	kIDHErrCallNotSupported = -14116
};

/* The identifier of a device. */
typedef UInt32 IDHDeviceID;

enum {
	kIDHInvalidDeviceID = 0,
	kIDHDeviceIDEveryDevice = -1
};

/* The DV formats (IDHSetFormat, IDHGetFormat). */
enum {
	kIDHDV_SD = 0,
	kIDHDV_SDL = 1,
	kIDHDV_HD = 2,
	kIDHDVCPro_25 = 30,
	kIDHDVCPro_50 = 29
};

/* The interval of the isochronous data. */
struct IDHIsochInterval {
	SInt32 duration;
	TimeScale scale;
};
typedef struct IDHIsochInterval IDHIsochInterval;

/* The FireWire node of the Macintosh. */
typedef struct OpaquePsuedoID *PsuedoID;

/* The status of a device (IDHGetDeviceStatus). */
struct IDHDeviceStatus {
	UInt32 version;
	Boolean physicallyConnected;
	Boolean readEnabled;
	Boolean writeEnabled;
	Boolean exclusiveAccess;
	UInt32 currentBandwidth;
	UInt32 currentChannel;
	PsuedoID localNodeID;
	SInt16 inputStandard;
	Boolean deviceActive;
};
typedef struct IDHDeviceStatus IDHDeviceStatus;

/* The events of notifications (a bit mask). */
typedef UInt32 IDHEvent;

enum {
	kIDHEventInvalid = 0,
	kIDHEventDeviceAdded = 1,
	kIDHEventDeviceRemoved = 2,
	kIDHEventDeviceChanged = 4,
	kIDHEventReadEnabled = 8,
	kIDHEventFrameDropped = 16,
	kIDHEventReadDisabled = 32,
	kIDHEventWriteEnabled = 64,
	kIDHEventReserved2 = 128,
	kIDHEventWriteDisabled = 256,
	kIDHEventEveryEvent = 0xFFFFFFFF
};

/* The identifier of a notification. */
typedef UInt32 IDHNotificationID;

/* The head of each event. */
struct IDHEventHeader {
	IDHDeviceID deviceID;
	IDHNotificationID notificationID;
	IDHEvent event;
};
typedef struct IDHEventHeader IDHEventHeader;

/* An event of any type. */
struct IDHGenericEvent {
	IDHEventHeader eventHeader;
	UInt32 pad[4];
};
typedef struct IDHGenericEvent IDHGenericEvent;

/* A device was added, removed or changed. */
struct IDHDeviceConnectionEvent {
	IDHEventHeader eventHeader;
};
typedef struct IDHDeviceConnectionEvent IDHDeviceConnectionEvent;

/* Reading or writing was enabled or disabled. */
struct IDHDeviceIOEnableEvent {
	IDHEventHeader eventHeader;
};
typedef struct IDHDeviceIOEnableEvent IDHDeviceIOEnableEvent;

/* The device dropped frames. */
struct IDHDeviceFrameDroppedEvent {
	IDHEventHeader eventHeader;
	UInt32 totalDropped;
	UInt32 newlyDropped;
};
typedef struct IDHDeviceFrameDroppedEvent IDHDeviceFrameDroppedEvent;

/* The function that gets the events and the completions of reads and writes. */
typedef OSStatus (*IDHNotificationProcPtr)(IDHGenericEvent *event, void *userData);
typedef IDHNotificationProcPtr IDHNotificationProc;
typedef IDHNotificationProcPtr IDHNotificationUPP;

/* The parameters of IDHRead and IDHWrite. */
struct IDHParameterBlock {
	UInt32 reserved1;
	UInt16 reserved2;
	void *buffer;
	ByteCount requestedCount;
	ByteCount actualCount;
	IDHNotificationUPP completionProc;
	void *refCon;
	OSErr result;
};
typedef struct IDHParameterBlock IDHParameterBlock;

/* A resolution in pixels. */
struct IDHResolution {
	UInt32 x;
	UInt32 y;
};
typedef struct IDHResolution IDHResolution;

/* A dimension. */
struct IDHDimension {
	Fixed x;
	Fixed y;
};
typedef struct IDHDimension IDHDimension;

/* Gets the list of devices (an atom container). */
extern ComponentResult IDHGetDeviceList(ComponentInstance idh, QTAtomContainer *deviceList);
/* Gets the configuration that the component uses. */
extern ComponentResult IDHGetDeviceConfiguration(ComponentInstance idh, QTAtomSpec *configurationID);
/* Selects a device and its configuration. */
extern ComponentResult IDHSetDeviceConfiguration(ComponentInstance idh, const QTAtomSpec *configurationID);
/* Gets the status of a device. */
extern ComponentResult IDHGetDeviceStatus(ComponentInstance idh, const QTAtomSpec *configurationID, IDHDeviceStatus *status);
/* Gets the clock component of the device. */
extern ComponentResult IDHGetDeviceClock(ComponentInstance idh, Component *clock);
/* Opens the device with the permissions (kIDHOpenFor...). */
extern ComponentResult IDHOpenDevice(ComponentInstance idh, UInt32 permissions);
/* Closes the device. */
extern ComponentResult IDHCloseDevice(ComponentInstance idh);
/* Reads a frame. With a completion function in pb the read is asynchronous. */
extern ComponentResult IDHRead(ComponentInstance idh, IDHParameterBlock *pb);
/* Writes a frame. With a completion function in pb the write is asynchronous. */
extern ComponentResult IDHWrite(ComponentInstance idh, IDHParameterBlock *pb);
/* Makes a notification for the events of deviceID. */
extern ComponentResult IDHNewNotification(ComponentInstance idh, IDHDeviceID deviceID, IDHNotificationUPP notificationProc, void *userData, IDHNotificationID *notificationID);
/* Requests one call of the notification for the events. */
extern ComponentResult IDHNotifyMeWhen(ComponentInstance idh, IDHNotificationID notificationID, IDHEvent events);
/* Stops a notification. */
extern ComponentResult IDHCancelNotification(ComponentInstance idh, IDHNotificationID notificationID);
/* Disposes of a notification. */
extern ComponentResult IDHDisposeNotification(ComponentInstance idh, IDHNotificationID notificationID);
/* Gives back a buffer that a read with held buffers returned. */
extern ComponentResult IDHReleaseBuffer(ComponentInstance idh, IDHParameterBlock *pb);
/* Cancels a read or a write that is not complete. */
extern ComponentResult IDHCancelPendingIO(ComponentInstance idh, IDHParameterBlock *pb);
/* Gets the Device Control component of the device. */
extern ComponentResult IDHGetDeviceControl(ComponentInstance idh, ComponentInstance *deviceControl);
/* Makes the device list again and gets it. */
extern ComponentResult IDHUpdateDeviceList(ComponentInstance idh, QTAtomContainer *deviceList);
/* Gets the time of the device. */
extern ComponentResult IDHGetDeviceTime(ComponentInstance idh, TimeRecord *deviceTime) __MV_NOT_EXPORTED;
/* Sets the DV format (kIDHDV_...). */
extern ComponentResult IDHSetFormat(ComponentInstance idh, UInt32 format) __MV_NOT_EXPORTED;
/* Gets the DV format (kIDHDV_...). */
extern ComponentResult IDHGetFormat(ComponentInstance idh, UInt32 *format) __MV_NOT_EXPORTED;

/* Makes a notification function. On Mac OS X it is the function pointer. */
extern IDHNotificationUPP NewIDHNotificationUPP(IDHNotificationProcPtr userRoutine) __MV_NOT_EXPORTED;
/* Disposes of a notification function. */
extern void DisposeIDHNotificationUPP(IDHNotificationUPP userUPP) __MV_NOT_EXPORTED;
/* Calls a notification function. */
extern OSStatus InvokeIDHNotificationUPP(IDHGenericEvent *event, void *userData, IDHNotificationUPP userUPP) __MV_NOT_EXPORTED;

/* The selectors of the component calls. */
enum {
	kIDHGetDeviceListSelect = 1,
	kIDHGetDeviceConfigurationSelect = 2,
	kIDHSetDeviceConfigurationSelect = 3,
	kIDHGetDeviceStatusSelect = 4,
	kIDHGetDeviceClockSelect = 5,
	kIDHOpenDeviceSelect = 6,
	kIDHCloseDeviceSelect = 7,
	kIDHReadSelect = 8,
	kIDHWriteSelect = 9,
	kIDHNewNotificationSelect = 10,
	kIDHNotifyMeWhenSelect = 11,
	kIDHCancelNotificationSelect = 12,
	kIDHDisposeNotificationSelect = 13,
	kIDHReleaseBufferSelect = 14,
	kIDHCancelPendingIOSelect = 15,
	kIDHGetDeviceControlSelect = 16,
	kIDHUpdateDeviceListSelect = 17,
	kIDHGetDeviceTimeSelect = 18,
	kIDHSetFormatSelect = 19,
	kIDHGetFormatSelect = 20
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* TARGET_API_MAC_CARBON || TARGET_RT_MAC_CFM */
#endif /* __ISOCHRONOUSDATAHANDLER__ */
