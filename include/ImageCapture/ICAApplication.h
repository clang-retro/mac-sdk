/*
 * clang-retro mac-sdk copied this file from clang-retro macosx-sdk
 * (frameworks/Carbon.framework/Frameworks/ImageCapture.framework/Headers/ICAApplication.h) for CarbonLib on the classic Mac OS (tools/import-frameworks.py).
 * The calls that CarbonLib does not export are unavailable.
 */
/*
 * ICAApplication.h: the Image Capture interface for programs: find
 * cameras and scanners, read their objects and properties, download
 * files and scan.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture documentation.
 *
 * Each function takes a parameter block and a completion function.
 * With a NULL completion function the call is synchronous.
 */
#ifndef __ICAAPPLICATION__
#define __ICAAPPLICATION__

#include <AvailabilityMacros.h>
#include <Multiverse.h>

#if TARGET_API_MAC_CARBON

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The result codes. */
enum {
	kICACommunicationErr = -9900,
	kICADeviceNotFoundErr = -9901,
	kICADeviceNotOpenErr = -9902,
	kICAFileCorruptedErr = -9903,
	kICAIOPendingErr = -9904,
	kICAInvalidObjectErr = -9905,
	kICAInvalidPropertyErr = -9906,
	kICAIndexOutOfRangeErr = -9907,
	kICAPropertyTypeNotFoundErr = -9908,
	kICACannotYieldDevice = -9909,
	kICADataTypeNotFoundErr = -9910,
	kICADeviceMemoryAllocationErr = -9911,
	kICADeviceInternalErr = -9912,
	kICADeviceInvalidParamErr = -9913,
	kICADeviceAlreadyOpenErr = -9914,
	kICADeviceLocationIDNotFoundErr = -9915,
	kICADeviceGUIDNotFoundErr = -9916,
	kICADeviceIOServicePathNotFoundErr = -9917
};

/*
 * The objects, properties, connections, event data and scanner sessions
 * of Image Capture. Up to Mac OS X 10.4 they are opaque pointers. From
 * Mac OS X 10.5 they are 32-bit numbers. Both have the same size on
 * PowerPC and i386.
 */
#if MAC_OS_X_VERSION_MAX_ALLOWED < MAC_OS_X_VERSION_10_5
typedef struct OpaqueICAObject *ICAObject;
typedef struct OpaqueICAProperty *ICAProperty;
typedef struct OpaqueICAConnectionID *ICAConnectionID;
typedef struct OpaqueICAEventDataCookie *ICAEventDataCookie;
typedef struct OpaqueICAScannerSessionID *ICAScannerSessionID;
#else
typedef UInt32 ICAObject;
typedef UInt32 ICAProperty;
typedef UInt32 ICAConnectionID;
typedef UInt32 ICAEventDataCookie;
typedef UInt32 ICAScannerSessionID;
#endif

/* The types and subtypes of objects. */
enum {
	kICADevice = 'icdv',
	kICADeviceCamera = 'cmra',
	kICADeviceScanner = 'scan',
	kICADeviceMFP = 'mfp ',
	kICADevicePhone = 'phon',
	kICADevicePDA = 'pda ',
	kICADeviceOther = 'doth',
	kICAList = 'objl',
	kICADirectory = 'dire',
	kICAFile = 'file',
	kICAFileImage = 'imag',
	kICAFileMovie = 'moov',
	kICAFileAudio = 'audo',
	kICAFileFirmware = 'firm',
	kICAFileOther = 'othe'
};

/* The property types of objects. The image property types are the TIFF
   and EXIF tag numbers in hexadecimal. */
enum {
	kICAProperty = 'prop',
	kICAPropertyImageWidth = '0100',
	kICAPropertyImageHeight = '0101',
	kICAPropertyImageBitDepth = '0102',
	kICAPropertyImageDPI = '011A',
	kICAPropertyImageExposureTime = '829A',
	kICAPropertyImageFNumber = '829D',
	kICAPropertyImageDateOriginal = '9003',
	kICAPropertyImageDateDigitized = '9004',
	kICAPropertyImageShutterSpeed = '9201',
	kICAPropertyImageAperture = '9202',
	kICAPropertyImageFlash = '9209',
	kICAPropertyColorSpace = 'A001',
	kICAPropertyImageFilename = 'ifil',
	kICAPropertyImageSize = 'isiz',
	kICAPropertyImageData = 'idat',
	kICAPropertyImageThumbnail = 'thum',
	kICAPropertyColorSyncProfile = 'prof'
};

/* The messages that all devices accept. */
enum {
	kICAMessageConnect = 'open',
	kICAMessageDisconnect = 'clos',
	kICAMessageReset = 'rese',
	kICAMessageCheckDevice = 'chkd',
	kICAMessageCameraReadClock = 'rclk',
	kICAMessageGetLastButtonPressed = 'btn?'
};

/* The data types of properties. */
enum {
	kICATypeUInt16 = 'ui16',
	kICATypeUInt32 = 'ui32',
	kICATypeUInt64 = 'ui64',
	kICATypeSInt16 = 'si16',
	kICATypeSInt32 = 'si32',
	kICATypeSInt64 = 'si64',
	kICATypeFixed = 'sing',
	kICATypeBoolean = 'bool',
	kICATypeString = 'TEXT',
	kICATypeData = 'data',
	kICATypeThumbnail = 'thum'
};

/* The access flags of a property (dataFlags). */
enum {
	kICAFlagReadWriteAccess = 1,
	kICAFlagReadAccess = 2
};

/* The event types of event notifications. */
enum {
	kICAEventCancelTransaction = 'ecnt',
	kICAEventObjectAdded = 'eoba',
	kICAEventObjectRemoved = 'eobr',
	kICAEventStoreAdded = 'esta',
	kICAEventStoreRemoved = 'estr',
	kICAEventDeviceAdded = 'edea',
	kICAEventDeviceRemoved = 'eder',
	kICAEventDevicePropChanged = 'edpc',
	kICAEventObjectInfoChanged = 'eoic',
	kICAEventDeviceInfoChanged = 'edic',
	kICAEventRequestObjectTransfer = 'erot',
	kICAEventStoreFull = 'estf',
	kICAEventDeviceReset = 'edvr',
	kICAEventStorageInfoChanged = 'esic',
	kICAEventCaptureComplete = 'ecpc',
	kICAEventUnreportedStatus = 'eurs'
};

/* The start byte and the size that read all the data of a property. */
enum {
	kICAStartAtBeginning = 0,
	kICAEntireLength = -1
};

/* The flags of ICADownloadFile. */
enum {
	kDeleteAfterDownload = 1,
	kCreateCustomIcon = 2,
	kAddMetaDataToFinderComment = 4,
	kAdjustCreationDate = 8,
	kSetFileTypeAndCreator = 16,
	kRotateImage = 64,
	kDontEmbedColorSyncProfile = 128
};

/* The extended event notification and its event data. */
enum {
	kExtendedNotificationPB = 'extd',
	kMessageGetEventData = 'mged',
	kEventClassPTPStandard = 'PTPs',
	kEventClassPTPVendor = 'PTPv'
};

/* The buttons of a scanner or a multifunction device. */
enum {
	kICAButtonScan = 'scan',
	kICAButtonCopy = 'copy',
	kICAButtonEMail = 'mail',
	kICAButtonWeb = 'web '
};

/* The type and the subtype of an object. */
struct ICAObjectInfo {
	OSType objectType;
	OSType objectSubtype;
};
typedef struct ICAObjectInfo ICAObjectInfo;

/* The type, data type, size and flags of a property. */
struct ICAPropertyInfo {
	OSType propertyType;
	OSType dataType;
	UInt32 dataSize;
	UInt32 dataFlags;
};
typedef struct ICAPropertyInfo ICAPropertyInfo;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
/* The result of an Image Capture function (Mac OS X 10.5 and later). */
typedef OSErr ICAError;
#endif

/*
 * The head of each parameter block: the result and a value of the caller.
 * From Mac OS X 10.5 the value of the caller is an unsigned long.
 */
struct ICAHeader {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
	ICAError err;
	unsigned long refcon;
#else
	OSErr err;
	UInt32 refcon;
#endif
};
typedef struct ICAHeader ICAHeader;

/* The function that Image Capture calls when an asynchronous call ends. */
typedef void (*ICACompletion)(ICAHeader *pb);

/* A message to an object. */
struct ICAMessage {
	OSType messageType;
	UInt32 startByte;
	void *dataPtr;
	UInt32 dataSize;
	OSType dataType;
};
typedef struct ICAMessage ICAMessage;

/* A thumbnail: the size in pixels and the RGB data (3 bytes for each pixel). */
struct ICAThumbnail {
	UInt32 width;
	UInt32 height;
	UInt32 dataSize;
	UInt8 data[1];
};
typedef struct ICAThumbnail ICAThumbnail;

/* The version of the parameter blocks. */
enum {
	kICAPBVersion = 0x00010000
};

/* The parameter blocks of objects. */
struct ICAGetDeviceListPB {
	ICAHeader header;
	ICAObject object;
};
typedef struct ICAGetDeviceListPB ICAGetDeviceListPB;

struct ICAGetObjectInfoPB {
	ICAHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
};
typedef struct ICAGetObjectInfoPB ICAGetObjectInfoPB;

struct ICAGetParentOfObjectPB {
	ICAHeader header;
	ICAObject object;
	ICAObject parentObject;
	ICAObjectInfo parentInfo;
};
typedef struct ICAGetParentOfObjectPB ICAGetParentOfObjectPB;

struct ICAGetRootOfObjectPB {
	ICAHeader header;
	ICAObject object;
	ICAObject rootObject;
	ICAObjectInfo rootInfo;
};
typedef struct ICAGetRootOfObjectPB ICAGetRootOfObjectPB;

struct ICAGetObjectRefConPB {
	ICAHeader header;
	ICAObject object;
	UInt32 objectRefCon;
};
typedef struct ICAGetObjectRefConPB ICAGetObjectRefConPB;

struct ICASetObjectRefConPB {
	ICAHeader header;
	ICAObject object;
	UInt32 objectRefCon;
};
typedef struct ICASetObjectRefConPB ICASetObjectRefConPB;

struct ICAGetChildCountPB {
	ICAHeader header;
	ICAObject object;
	UInt32 count;
};
typedef struct ICAGetChildCountPB ICAGetChildCountPB;

struct ICAGetNthChildPB {
	ICAHeader header;
	ICAObject parentObject;
	UInt32 index;
	ICAObject childObject;
	ICAObjectInfo childInfo;
};
typedef struct ICAGetNthChildPB ICAGetNthChildPB;

struct ICAGetPropertyCountPB {
	ICAHeader header;
	ICAObject object;
	UInt32 count;
};
typedef struct ICAGetPropertyCountPB ICAGetPropertyCountPB;

struct ICAGetNthPropertyPB {
	ICAHeader header;
	ICAObject object;
	UInt32 index;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
};
typedef struct ICAGetNthPropertyPB ICAGetNthPropertyPB;

struct ICAGetPropertyByTypePB {
	ICAHeader header;
	ICAObject object;
	OSType propertyType;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
};
typedef struct ICAGetPropertyByTypePB ICAGetPropertyByTypePB;

/* The parameter blocks of properties. */
struct ICAGetPropertyInfoPB {
	ICAHeader header;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
};
typedef struct ICAGetPropertyInfoPB ICAGetPropertyInfoPB;

struct ICAGetPropertyDataPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 startByte;
	UInt32 requestedSize;
	void *dataPtr;
	UInt32 actualSize;
	OSType dataType;
};
typedef struct ICAGetPropertyDataPB ICAGetPropertyDataPB;

struct ICASetPropertyDataPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 startByte;
	void *dataPtr;
	UInt32 dataSize;
	OSType dataType;
};
typedef struct ICASetPropertyDataPB ICASetPropertyDataPB;

struct ICAGetParentOfPropertyPB {
	ICAHeader header;
	ICAProperty property;
	ICAObject parentObject;
	ICAObjectInfo parentInfo;
};
typedef struct ICAGetParentOfPropertyPB ICAGetParentOfPropertyPB;

struct ICAGetRootOfPropertyPB {
	ICAHeader header;
	ICAProperty property;
	ICAObject rootObject;
	ICAObjectInfo rootInfo;
};
typedef struct ICAGetRootOfPropertyPB ICAGetRootOfPropertyPB;

struct ICAGetPropertyRefConPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 propertyRefCon;
};
typedef struct ICAGetPropertyRefConPB ICAGetPropertyRefConPB;

struct ICASetPropertyRefConPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 propertyRefCon;
};
typedef struct ICASetPropertyRefConPB ICASetPropertyRefConPB;

/* Messages and event notifications. */
struct ICAObjectSendMessagePB {
	ICAHeader header;
	ICAObject object;
	ICAMessage message;
	UInt32 result;
};
typedef struct ICAObjectSendMessagePB ICAObjectSendMessagePB;

struct ICARegisterEventNotificationPB {
	ICAHeader header;
	ICAObject object;
#if MAC_OS_X_VERSION_MAX_ALLOWED < MAC_OS_X_VERSION_10_5
	OSType notifyType;
#else
	OSType eventType;
#endif
	ICACompletion notifyProc;
};
typedef struct ICARegisterEventNotificationPB ICARegisterEventNotificationPB;

/*
 * The extended form of ICARegisterEventNotificationPB. Set extd to
 * kExtendedNotificationPB. Image Capture fills in the event fields when
 * it calls notifyProc.
 */
struct ICAExtendedRegisterEventNotificationPB {
	ICAHeader header;
	ICAObject object;
	OSType extd;
	ICACompletion notifyProc;
	UInt32 rawEventType;
	OSType eventType;
	OSType eventClass;
	UInt32 eventDataSize;
	ICAEventDataCookie eventDataCookie;
	ICAObject deviceObject;
};
typedef struct ICAExtendedRegisterEventNotificationPB ICAExtendedRegisterEventNotificationPB;

/* Download a file to a folder (Mac OS X 10.1 and later). */
struct ICADownloadFilePB {
	ICAHeader header;
	ICAObject object;
	FSRef *dirFSRef;
	UInt32 flags;
	OSType fileType;
	OSType fileCreator;
	Fixed rotationAngle;
	FSRef *fileFSRef;
};
typedef struct ICADownloadFilePB ICADownloadFilePB;

/* The properties of an object as a dictionary (Mac OS X 10.1 and later). */
struct ICACopyObjectPropertyDictionaryPB {
	ICAHeader header;
	ICAObject object;
	CFDictionaryRef *theDict;
};
typedef struct ICACopyObjectPropertyDictionaryPB ICACopyObjectPropertyDictionaryPB;

/* Scanner sessions (Mac OS X 10.2 and later). */
struct ICAScannerOpenSessionPB {
	ICAHeader header;
	ICAObject object;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerOpenSessionPB ICAScannerOpenSessionPB;

struct ICAScannerCloseSessionPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerCloseSessionPB ICAScannerCloseSessionPB;

struct ICAScannerInitializePB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerInitializePB ICAScannerInitializePB;

struct ICAScannerGetParametersPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
	CFMutableDictionaryRef theDict;
};
typedef struct ICAScannerGetParametersPB ICAScannerGetParametersPB;

struct ICAScannerSetParametersPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
	CFMutableDictionaryRef theDict;
};
typedef struct ICAScannerSetParametersPB ICAScannerSetParametersPB;

struct ICAScannerStatusPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
	UInt32 status;
};
typedef struct ICAScannerStatusPB ICAScannerStatusPB;

struct ICAScannerStartPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerStartPB ICAScannerStartPB;


/* Thumbnails and imports (Mac OS X 10.3 and later). */
enum {
	kICAThumbnailFormatICA = 'ica ',
	kICAThumbnailFormatJPEG = 'jpeg',
	kICAThumbnailFormatTIFF = 'tiff',
	kICAThumbnailFormatPNG = 'png '
};

struct ICACopyObjectThumbnailPB {
	ICAHeader header;
	ICAObject object;
	OSType thumbnailFormat;
	CFDataRef *thumbnailData;
};
typedef struct ICACopyObjectThumbnailPB ICACopyObjectThumbnailPB;

/* The function that selects the images that ICAImportImage shows. */
typedef Boolean (*ICAImportFilterProc)(CFDictionaryRef imageInfo, UInt32 refcon);

enum {
	kICAAllowMultipleImages = 0x00000001,
	kICADownloadAndReturnPathArray = 0x00000002
};

struct ICAImportImagePB {
	ICAHeader header;
#if MAC_OS_X_VERSION_MAX_ALLOWED < MAC_OS_X_VERSION_10_5
	ICAObject deviceObject;
#else
	OSType deviceType;
#endif
	UInt32 flags;
	CFArrayRef supportedFileTypes;
	ICAImportFilterProc filterProc;
	CFArrayRef *importedImages;
};
typedef struct ICAImportImagePB ICAImportImagePB;

/* Device sessions, uploads and device modules (Mac OS X 10.4 and later). */
/* The session of ICAOpenSession (Mac OS X 10.5 and later; UInt32 before). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
typedef UInt32 ICASessionID;
#endif

/* The message that asks a device to let another program use it. */
enum {
	kICAMessageDeviceYield = 'yiel'
};

/* The device lists of ICAGetDeviceList (object field). */
enum {
	kICANetworkDeviceList = 'netw',
	kICAManualConnectDeviceList = 'manc'
};

/* The flags of ICAUploadFile. */
enum {
	kICAUploadFileAsIs = 0x00000000,
	kICAUploadFileScaleToFit = 0x00000001
};

struct ICAOpenSessionPB {
	ICAHeader header;
	ICAObject deviceObject;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
	ICASessionID sessionID;
#else
	UInt32 sessionID;
#endif
};
typedef struct ICAOpenSessionPB ICAOpenSessionPB;

struct ICACloseSessionPB {
	ICAHeader header;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
	ICASessionID sessionID;
#else
	UInt32 sessionID;
#endif
};
typedef struct ICACloseSessionPB ICACloseSessionPB;

struct ICAUploadFilePB {
	ICAHeader header;
	ICAObject parentObject;
	FSRef *fileFSRef;
	UInt32 flags;
};
typedef struct ICAUploadFilePB ICAUploadFilePB;

struct ICALoadDeviceModulePB {
	ICAHeader header;
	CFDictionaryRef paramDictionary;
};
typedef struct ICALoadDeviceModulePB ICALoadDeviceModulePB;

struct ICAUnloadDeviceModulePB {
	ICAHeader header;
	ICAObject deviceObject;
};
typedef struct ICAUnloadDeviceModulePB ICAUnloadDeviceModulePB;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
/* Event notifications with a dictionary (Mac OS X 10.5 and later). */
typedef void (*ICANotification)(CFStringRef notificationType, CFDictionaryRef notificationDictionary);

struct ICARegisterForEventNotificationPB {
	ICAHeader header;
	ICAObject objectOfInterest;
	CFArrayRef eventsOfInterest;
	ICANotification notificationProc;
	CFDictionaryRef options;
};
typedef struct ICARegisterForEventNotificationPB ICARegisterForEventNotificationPB;

/* The parameter block of ICASendNotification: the notification and the reply. */
struct ICASendNotificationPB {
	ICAHeader header;
	CFMutableDictionaryRef notificationDictionary;
	UInt32 replyCode;
};
typedef struct ICASendNotificationPB ICASendNotificationPB;

/* The parameter block of ICACopyObjectData: a range of the data of an object. */
struct ICACopyObjectDataPB {
	ICAHeader header;
	ICAObject object;
	size_t startByte;
	size_t requestedSize;
	CFDataRef *data;
};
typedef struct ICACopyObjectDataPB ICACopyObjectDataPB;
#endif

#pragma options align=reset

/* Objects. */
extern OSErr ICAGetDeviceList(ICAGetDeviceListPB *pb, ICACompletion completion);
extern OSErr ICAGetObjectInfo(ICAGetObjectInfoPB *pb, ICACompletion completion);
extern OSErr ICAGetParentOfObject(ICAGetParentOfObjectPB *pb, ICACompletion completion);
extern OSErr ICAGetRootOfObject(ICAGetRootOfObjectPB *pb, ICACompletion completion);
extern OSErr ICAGetObjectRefCon(ICAGetObjectRefConPB *pb, ICACompletion completion);
extern OSErr ICASetObjectRefCon(ICASetObjectRefConPB *pb, ICACompletion completion);
extern OSErr ICAGetChildCount(ICAGetChildCountPB *pb, ICACompletion completion);
extern OSErr ICAGetNthChild(ICAGetNthChildPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyCount(ICAGetPropertyCountPB *pb, ICACompletion completion);
extern OSErr ICAGetNthProperty(ICAGetNthPropertyPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyByType(ICAGetPropertyByTypePB *pb, ICACompletion completion);

/* Properties. */
extern OSErr ICAGetPropertyInfo(ICAGetPropertyInfoPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyData(ICAGetPropertyDataPB *pb, ICACompletion completion);
extern OSErr ICASetPropertyData(ICASetPropertyDataPB *pb, ICACompletion completion);
extern OSErr ICAGetParentOfProperty(ICAGetParentOfPropertyPB *pb, ICACompletion completion);
extern OSErr ICAGetRootOfProperty(ICAGetRootOfPropertyPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyRefCon(ICAGetPropertyRefConPB *pb, ICACompletion completion);
extern OSErr ICASetPropertyRefCon(ICASetPropertyRefConPB *pb, ICACompletion completion);

/* Messages and events. */
extern OSErr ICAObjectSendMessage(ICAObjectSendMessagePB *pb, ICACompletion completion);
extern OSErr ICARegisterEventNotification(ICARegisterEventNotificationPB *pb, ICACompletion completion);

/* Files and dictionaries. */
extern OSErr ICADownloadFile(ICADownloadFilePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSErr ICACopyObjectPropertyDictionary(ICACopyObjectPropertyDictionaryPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Scanners. */
extern OSErr ICAScannerOpenSession(ICAScannerOpenSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerCloseSession(ICAScannerCloseSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerInitialize(ICAScannerInitializePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerGetParameters(ICAScannerGetParametersPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerSetParameters(ICAScannerSetParametersPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerStatus(ICAScannerStatusPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerStart(ICAScannerStartPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Thumbnails and imports. */
extern OSErr ICACopyObjectThumbnail(ICACopyObjectThumbnailPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSErr ICAImportImage(ICAImportImagePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Sessions, uploads and device modules. */
extern OSErr ICAOpenSession(ICAOpenSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICACloseSession(ICACloseSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICAUploadFile(ICAUploadFilePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICALoadDeviceModule(ICALoadDeviceModulePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICAUnloadDeviceModule(ICAUnloadDeviceModulePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The keys of the dictionaries of devices, objects and downloads. */
extern const CFStringRef kICAAddMetaDataToFinderCommentKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAAdjustCreationDateKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAAudioCodecsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICABIPVersionKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICABluetoothAddressKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICABluetoothTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICACreateCustomIconKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeleteAfterDownloadKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeviceDatabaseKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeviceModulePathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeviceNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADirPathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADisplayNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADontEmbedColorSyncProfileKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFileCreatorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFileTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFileUTTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFireWireGUIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFireWireTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIOServicePathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPAddressKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPGUIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPPortKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIconFilePathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAInstancesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAKeywordsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAManualConnectDeviceRefKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaFormatsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaHeightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaMaxDurationKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaSizesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaWidthKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAModelNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAOBEXVersionKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAOrientationKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAOverwriteKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAPhysicalTransportsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAPictureFolderKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAProtocolKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASCSITransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASaveAsFilenameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASavedFilenameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAScreenHeightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAScreenWidthKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASoundFolderKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAStarRatingKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASupportedFeaturesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASupportingSoftwaresKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATCPIPTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATWAINDSPathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATWAINTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATelephoneNetworksKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATransportTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAUSBLocationIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAUSBTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAVendorNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAVideoCodecsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAVideoFolderKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAWMCVersionKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
extern OSErr ICARegisterForEventNotification(ICARegisterForEventNotificationPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The device types, device properties and notifications of Mac OS X 10.5. */
extern const CFStringRef kICADevicePropArtist AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropBatteryLevel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropBurstInterval AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropBurstNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropCaptureDelay AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropCompressionSetting AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropContrast AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropCopyrightInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropDateTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropDigitalZoom AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropEffectMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureBiasCompensation AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureMeteringMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureProgramMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFlashMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocalLength AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocusDistance AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocusMeteringMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocusMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFunctionalMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropImageSize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropRGBGain AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropSharpness AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropStillCaptureMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropTimelapseInterval AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropTimelapseNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropUndefined AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropUploadURL AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropWhiteBalance AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceTypeCamera AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceTypeScanner AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationBatteryLevelKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassPTPStandard AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassPTPVendor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassProprietary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDataKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDataSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceBrowserDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceInfoDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceListICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationExtdEventTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageBytesPerRowKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageDataKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageDataSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageHeightKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageNumberOfRowsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageStartRowKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageWidthKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationNumerOfImagesRemainingKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationPercentDownloadedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationRawEventKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationScannerButtonTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationScannerDocumentNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationSubTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationSubTypeWarmUpDone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationSubTypeWarmUpStarted AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeCaptureComplete AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceAdded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceBrowserContentChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceConnectionFailed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceConnectionProgress AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceInfoChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDevicePairingFailed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDevicePropertyChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceStatusError AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceStatusInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceWasReset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDownloadProgressStatus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeNetworkSettingChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeObjectAdded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeObjectInfoChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeObjectRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeProprietary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeRequestObjectTransfer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScanProgressStatus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerButtonPressed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerPageDone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerScanDone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerSessionClosed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStartTWAIN_UI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoppedTWAIN_UI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreAdded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreFull AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreInfoChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeTWAINSessionClosed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeTWAINSessionOpened AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeTransactionCanceled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeUnreportedStatus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeWebServerURLChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationVendorErrorCodeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Show the device browser with the options OPTIONS. */
extern ICAError ICAShowDeviceBrowser(CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Send a notification to the Image Capture extension. */
extern ICAError ICASendNotification(ICASendNotificationPB *pb) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Send a notification and wait for the reply. */
extern ICAError ICASendNotificationAndWaitForReply(ICASendNotificationPB *pb) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Copy a range of the data of an object. */
extern ICAError ICACopyObjectData(ICACopyObjectDataPB *params, ICACompletion completionProc) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The dictionary keys of the objects, devices, data and notifications of Mac OS X 10.5. */
extern const CFStringRef kICABonjourServiceNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICABonjourServiceTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICABonjourTXTRecordKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICACreationDateStringKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADataPropertyKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADataSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADataTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceBrowserDeviceRefKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceCapabilitiesKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceIconPathKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceSharedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceUsedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceWebSharedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicesArrayKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAErrorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAExecutableArchitectureKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICALockStatusKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAMediaDurationInSecondsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAModificationDateStringKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDataCookieKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDataIsBigEndianKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAObjectNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICARawKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICARefconKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICARemoteDeviceKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAThumbnailPropertyKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAThumbnailSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAUSBProductIDKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICAUSBVendorIDKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kMetaDataDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_6
/* The device name key and the scanner notifications of Mac OS X 10.6. */
extern const CFStringRef kICANotificationSubTypeDocumentLoaded AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kICANotificationSubTypeDocumentNotLoaded AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kICANotificationSubTypePerformOverviewScan AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerOverviewOverlayAvailable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kICAUserAssignedDeviceNameKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* TARGET_API_MAC_CARBON */
#endif /* __ICAAPPLICATION__ */
