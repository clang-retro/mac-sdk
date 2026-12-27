# Mac OS 8, Mac OS 9 and QuickTime

## Mac OS 8

The Mac OS 8 Toolbox is declared too: the Appearance Manager
(`<Appearance.h>`), the Control Manager's embedding, keyboard focus and
control data calls with the Appearance control definitions
(`<Controls.h>`, `<ControlDefinitions.h>`), the Menu, Dialog and Window
Manager additions (menu command IDs, `MenuEvent`, `StandardAlert`,
`AutoSizeDialog`, window collapsing), the Collection Manager
(`<Collections.h>`), the Contextual Menu Manager
(`<ContextualMenu.h>`) and the calls that show and hide the Control
Strip (`<ControlStrip.h>`).

- What Mac OS 8.0 and 8.1 ran on 68k Macs has its trap and selector,
  read from the 68k glue in 8.1's AppearanceLib and 9.2.1's
  CollectionsLib (`data/trapinfo-os8.json`). The Contextual Menu Manager
  is trap 0xAA72 with selectors 1 to 4, as the Contextual Menu Extension
  installs it.
- Mac OS 8.5 dropped 68k Macs, so its new calls (Appearance Manager 1.1,
  Window Manager 2.0's `CreateNewWindow`, window proxies and properties,
  the 32-bit control values, ...) are declared for PowerPC only. On 68k
  they are left out, so a call to one fails to compile.
- The bevel button, image well, tab and disclosure triangle accessors
  are inline calls to `GetControlData` and `SetControlData` on 68k.

`examples/appearance.c` draws with the theme, builds a hierarchy of
Appearance controls and uses a Collection and menu command IDs. Built
fat, it runs on Mac OS 8.1 on both a 68k Mac (QEMU's `q800`) and a
Power Mac (SheepShaver). Appearance 1.0.1 in 8.1 has no auto-toggling
check boxes or radio buttons (`kControlCheckBoxAutoToggleProc` draws
an ordinary check box), so the example toggles its check box itself.

## Mac OS 9

The calls new in Mac OS 8.5 to 9.2 are declared too: the HFS Plus API
(`FSRef`, Unicode names, forks, catalog iterators and bulk calls),
Icon Services, Folder Manager 9 (folder descriptors and routing), Power
Manager 2, Sound Manager 3.x (sound converters, output info), Display
Manager 2, anti-aliased text, the VM and resource-file additions, the
Thread Manager (`<Threads.h>`), Multiprocessing Services
(`<Multiprocessing.h>`), the Text Encoding and Unicode Converters
(`<TextCommon.h>`, `<TextEncodingConverter.h>`, `<UnicodeConverter.h>`),
URL Access (`<URLAccess.h>`) and the Keychain Manager (`<Keychain.h>`).
These are declared too: the Font Manager font and font family
iterators (`<Fonts.h>`), the UTC date and time calls
(`<DateTimeUtils.h>`), the Locale utilities (`<MacLocales.h>`), the
Unicode utilities for key translation, collation and text breaks
(`<UnicodeUtilities.h>`), window proxy drags and the Object Support
Library (`CreateObjSpecifier` and the other descriptor calls).
The HTML Rendering Library (`<HTMLRendering.h>`) and the Speech
Recognition Manager (`<SpeechRecognition.h>`) are declared for PowerPC
only.
The Open Scripting Architecture (`<OSA.h>`, `<OSAComp.h>`,
`<OSAGeneric.h>`) and the AppleScript component (`<AppleScript.h>`) are
declared for both processors. These calls are component calls. On 68k
they use `_ComponentDispatch` with the selectors from Inside Macintosh:
Interapplication Communication. On PowerPC they link to
`AppleScriptLib`. The handler, property, terminology and debugger calls
of AppleScript 1.1 and later are not declared yet.
Game Sprockets (`<DrawSprocket.h>`, `<InputSprocket.h>`,
`<NetSprocket.h>`, `<SoundSprocket.h>`) are declared for PowerPC only,
from Inside Macintosh: Apple Game Sprockets Guide (1996). Their
structures use PowerPC alignment. Some notes:

- `<NetSprocket.h>` includes Open Transport, and `<SoundSprocket.h>`
  uses QuickDraw 3D types. Multiverse.h does not include these two
  headers.
- `<SoundSprocket.h>` declares `TQ3Point3D`, `TQ3Vector3D`,
  `TQ3Matrix4x4` and `TQ3CameraPlacement` without their fields. Include
  Quesa's `<QD3D.h>` and `<QD3DCamera.h>` to get the fields (see
  QuickDraw 3D).
- Some calls have the names of the shipped libraries, not the names in
  the 1996 book: `SSpConfigureSpeakerSetup`, `NSpGame_Dispose`,
  `NSpProtocol_New`, `NSpProtocol_Dispose`, `NSpProtocolList_New`,
  `NSpProtocolList_Dispose`, `NSpGroup_New` and `NSpGroup_Dispose`.
  The book's `DSpContext_SetScale`, `DSpContext_GetScale`, the overlay
  calls and `DSpAltBuffer_RebuildTransparencyMask` are not in the
  libraries, so they are not declared.
- Some calls came after the 1996 book. The source for these calls is
  the Game Sprockets 1.7 reference books for DrawSprocket, InputSprocket
  and NetSprocket (1999). The headers declare `DSpGetVersion`,
  `DSpBlit_Faster`, `DSpBlit_Fastest` (with `DSpBlitInfo`),
  `DSpContext_Queue`, `DSpContext_Switch`, `ISpStartup`, `ISpShutdown`,
  `ISpTickle`, `ISpUptime`, `NSpGetVersion`, `NSpMessage_SendTo` and
  others. The 1.7 books do not document `ISpDevice_New`,
  `ISpElement_New` and the other driver calls of InputSprocket. These
  calls are not declared.
- The SoundSprocket `3f` and `fv` calls (`SSpListener_SetPosition3f`,
  `SSpSource_GetVelocityfv`, ...) come from "Game Sprockets Reference
  (Legacy)" (Apple, Mac OS X Reference Library).
- The 1.7 book has `typedef DSpBlitInfo DSpBlitInfoPtr;`. This is an
  error: `DSpBlitInfoPtr` is a pointer to `DSpBlitInfo`.
- NetSprocket 1.7 adds the `playerName` field to `NSpPlayerLeftMessage`
  (68 bytes).

JManager 2.0 (`<JManager.h>`) is declared for PowerPC only, from Inside
Macintosh: Programming With JManager. The calls and the callbacks use
the C calling convention. These calls are not declared:

- The calls that the books do not document (`JMDrawFrameInPort`,
  `JMFrameFocus`, `JMGetTextLengthInBytes`).

The JManager 2.1 calls are declared too, from "JManager 2.1" (1998):
applet pages (`JMNewAppletPage`, `JMNewAWTContextInPage`, ...), the
text calls (`JMGetTextLength`, `JMGetTextBytes`, `JMCopyTextRef`, ...),
`JMGetSessionProperty`, `JMRegisterLibrary`, `JMGetMRJRuntimeVersion`
and the frame and menu calls. Some calls use JNI or JRI types. These
types come from the Java headers (`<jni.h>`, `<jri.h>`), which are not
part of this SDK. Thus the header declares these calls only when the
program includes `<jni.h>` or `<jri.h>` before `<JManager.h>`. `tests/all.c`
includes small stand-ins for these two headers (in `tests/libc/`), so
the tests compile these calls and the completeness count includes
them.

`JMFrameCallbacks` has the eight fields of JManager 2.1 (32 bytes).
Universal Interfaces 3.4 adds more fields, which the books do not
document. Set `fVersion` to `kJMVersion`.

The Telephone Manager (`<Telephones.h>`) is declared for PowerPC only,
from Inside Macintosh: Telephony (1996). The book does not give the 68k
dispatch code, so the calls are not declared for 68k. A local check
against Apple's Universal Interfaces 3.2 header found two errors in the
book, and we corrected them: `TELHSSetDTMF` takes a `TELHandle`, and
the last parameter of `TELSetupItem` is a pointer (`long *magicCookie`).

The ColorSync Manager (`<CMApplication.h>`) is declared for PowerPC
only, from Managing Color With ColorSync (1998, ColorSync 2.5 and 2.6).
The book does not give the 68k dispatch code, so the calls are not
declared for 68k. The book does not give the base types of `CMError`,
`CMMatchFlag`, `CMMatchOption` and `CMBitmapColorSpace`. We use `long`
for the first three and `unsigned long` for the last. The version 1.0
profile (`CMProfile`) is declared without fields. A local check against
Apple's Universal Interfaces 3.2 header found these errors in the book,
and we corrected them:

- `cmRGBA32Space` is `cm32_8ColorPacking + cmRGBASpace`. The book
  adds `cmAlphaFirstPacking` too, which gives the value of
  `cmARGB32Space`.
- The bitmap type is `CMBitmap`. Some prototypes in the book spell it
  `CMBitMap`.
- `CMWorldRef`, `CMMatchRef` and `CMProfileSearchRef` are typedefs. The
  book omits the word `typedef`.
- The 2.5 profile header (`CM2Header`) has a `creator` field and
  44 reserved bytes, as the reference chapter shows. The summary chapter
  shows the older form with 48 reserved bytes. The size is the same.

Technote 1160, "ColorSync 2.6" (1999), gives the calls that the book
does not have: `CMGetProfileDescriptions`, `CMSetProfileDescriptions`,
`NCWConcatColorWorld`, `NCWNewLinkProfile`, `NCMUnflattenProfile`,
`CMIterateCMMInfo` and the image calls of the ColorSync scripting
plug-in (`CMValidImage`, `CMMatchImage`, ...). `<CMScriptingPlugin.h>`
includes the same declarations. A local check against Universal
Interfaces 3.4 found two errors in the technote, and we corrected them:

- `CMMInfo` has no `CMMIcons` field (888 bytes).
- The profile specification structure is `NCMConcatProfileSpec`. The
  technote spells it `NCWConcatProfileSpec` once.

Apple Guide (`<AppleGuide.h>`) is declared for PowerPC only, from
Inside Macintosh: Apple Guide Complete (1996). The book does not give
the 68k dispatch code. A local check against Apple's Universal
Interfaces 3.2 header found these errors in the book, and we corrected
them:

- The function names are `AGFileGetHelpMenuBalloonText` and
  `AGFileGetSelectorCount`. The book shows `AGFileGetHelpBalloonText`
  and `AGFileGetDBSelectorCount`.
- The calls use the Pascal calling convention, and the handler calls
  take a `CoachReplyUPP` or a `ContextReplyUPP`.
- `AGFileGetIndDB` takes an `AGFileDBType` and an `AGFileFSSpecType *`.
- The constant names are `kAGDBTypeBitAny` and
  `kAGErrMissingContextObject`.

The book does not document `AGGetSystemDB`, so it is not declared. A
later check against Universal Interfaces 3.4 found one more error:
`AGFileIsMixin` takes only the file specification. The book adds a menu
name parameter.

ATSUI (`<ATSUnicode.h>`) is declared for PowerPC only, from Inside
Macintosh: Apple Type Services for Unicode Imaging Reference (1999,
ATSUI 1.1). A local check against Apple's Universal Interfaces 3.2
header (ATSUI 1.0) found no differences in the 85 calls and the
constants that the two have in common. We corrected these errors in the
book:

- The book spells some type names `Uint16` and `typdef`. Some
  declarations do not have a semicolon.
- The style comparison constants are `kATSUStyleUnequal` and
  `kATSUStyleContains`.
- `ATSTrapezoid` also has a typedef, because the calls use the name
  without `struct`.
- `kATSRadiansFactor` is the integer 1144.
- `kATSUEndAlignment` and `kATSUCenterAlignment` use the values of
  `fract1` and `fract1 / 2`, because no header declares `fract1`.

A later check against Universal Interfaces 3.4 (ATSUI 2.0) found these
differences, and we changed the header:

- `ATSUCursorMovementType` and `ATSUHeapSpec` are `UInt16`. The book
  shows `int` and `UInt32`. On PowerPC the value goes in a register,
  thus the two forms are compatible.
- `kATSLineNoSpecialJustification` is 0x10 and
  `kATSLineLastNoJustification` is 0x20, as the book shows.

The values of `kATSUMaxStyleTag` and `kATSLineAppleReserved` are
different in ATSUI 2.0. The header keeps the ATSUI 1.1 values.

The 15 calls, the constants and the memory callbacks that ATSUI 1.1
adds are written from the book only. The glyph calls of later ATSUI
versions (`ATSUGetGlyphInfo`, `ATSUGlyphGetCubicPaths`, ...) are not in
the book, so they are not declared.

The Multilingual Text Engine (`<MacTextEditor.h>`, the Textension
library) is declared for PowerPC only, from Apple's MLTE documentation
(preliminary draft of 19 October 1999, MLTE 1.0). We compared the
declarations with Apple's Universal Interfaces 3.4 headers on a local
computer. The check found one error: `TXNGetIndexedRunInfoFromRange`
returns the data type of the run and fills an array of
`TXNTypeAttributes`, as the MLTE 1.1 document (May 2000) tells in its
text. The prototype in the two documents returns a `Collection`. These
declarations come from the document only:

- The document does not declare `TXNFrameType`. We use `UInt32`, as
  for the other MLTE option types.
- The document does not give the fields of `TXNMatchTextRecord`, so the
  structure is declared without fields. Use a pointer to it.
- The document does not give the parameters of the find callback, so
  `TXNFindUPP` is a `UniversalProcPtr`.
- We corrected these errors in the document: the action key type is
  `TXNActionKey` (the calls use this name), `kTXNUndoLastAction` is
  spelled correctly, a comma is added after `kTXNPasteAction`, and
  `kTXNMovieFile` is `'MooV'`, the QuickTime movie file type.

The MLTE 1.1 document (preliminary draft of 12 May 2000) gives three
more calls: `TXNGetLineCount`, `TXNGetLineMetrics` and
`TXNDrawUnicodeTextBox`. It also gives the text box options
(`TXNTextBoxOptionsData`) and the `kTXNFlattenMoviesTag` and
`kTXNDoFontSubstitution` control tags. These are declared from that
document. A local check against Universal Interfaces 3.4 found no
differences. The calls of later MLTE versions (`TXNPointToOffset`,
`TXNOffsetToPoint`, `TXNSetViewRect`, ...) are not in the document, so
they are not declared.

FontSync (`<FontSync.h>`) is declared for PowerPC only, from Apple's
FontSync API documentation (preliminary draft of 15 October 1999,
FontSync 1.0). The document uses the Interfacer `.i` syntax
and does not mark the calls as Pascal, so they use the C calling
convention. On PowerPC the two conventions are the same. We made these
changes to the document:

- The opaque types `FNSFontReference` and `FNSFontProfile` are pointers
  to `struct OpaqueFNSFontReference` and `struct OpaqueFNSFontProfile`.
- `FNSMatchOptions`, `FNSObjectVersion` and `FNSFeatureFlags` are
  `UInt32`. The document does not declare `FNSFeatureFlags`.
- `FNSReferenceCreateFromFamily` takes an `FMFontFamily`. The document
  spells it `FNFontFamily`.
- `FNSReferenceMatchFamilies` returns `FMFontFamilyInstance` values, as
  the description of the call says. The prototype in the document uses
  `FMFontSpecification`, which no Font Manager header declares.

A local check against Apple's Universal Interfaces 3.4 header found
these errors, and we corrected them:

- `FNSReferenceCreateFromFamily` and `FNSReferenceGetFamilyInfo` use
  the 16-bit `FMFontStyle`. The document uses the 8-bit `Style`.
- `FNSSysInfo` uses PowerPC alignment, so its size is 28 bytes, not 26.

Internet Config (`<InternetConfig.h>`) is declared for PowerPC only,
from the Internet Config 2.0.2 Programmer's Kit (1998). Its authors,
Peter N. Lewis and Quinn, placed the kit in the public domain, so we can
use its C header as a source. A local check against Apple's Universal
Interfaces 3.2 and 3.4 headers found no differences in the 100 calls
and the constants, apart from the version and selector count of
Internet Config 2.5. Some differences from the kit:

- The preference key names (`kICRealName`, `kICEmail`, ...) are Pascal
  strings. The kit writes them as `"\p..."`, which needs the
  `-fpascal-strings` option. We write the length byte as an octal
  escape (`"\010RealName"`), so no compiler option is necessary.
- `ICFileSpec` contains an `AliasRecord`. We added the public part of
  `AliasRecord` (`userType` and `aliasSize`) to `<Aliases.h>`.
- The calls of Internet Config 2.5 and later (`ICGetVersion`,
  `ICGetDefaultPref`, the GURL event calls) are not in the kit, so they
  are not declared.

The USB Services Library and the USB Manager (`<USB.h>`) are declared
for PowerPC only, from the Mac OS USB DDK API Reference (preliminary
working draft, revision 26, December 1999, USB software 1.4). The calls
use the C calling convention. `USBPB` is the version 1.1 parameter
block, which has the `usb` union for control, isochronous and hub
transactions. We compared the declarations with Apple's Universal
Interfaces 3.4 header on a local computer, and we corrected these
errors in the document:

- `USBDeviceDescriptor` is 18 bytes, as the USB specification tells.
  The document adds a `descEnd` field.
- `kNotifySystemSleepRevoke` is 4, and `kNotifySystemSleepWakeUp` is 3.
  The document gives 3 for the revoke message, but it also tells that
  these messages are the sleep selectors of the Power Manager
  (Inside Macintosh: Devices).
- The class constants are `kUSBCommClass` and `kUSBVendorSpecificClass`.
  The document spells them `kUSBCOMMClass` and `kUSBVenderSpecificClass`.
- `HostToUSBLong` and `USBToHostLong` return `UInt32`. `USBIsocRead`
  takes a `USBPB *`, and `USBExpertInstallDeviceDriver` takes a
  descriptor pointer and a hub reference as two parameters.
- `USBDriverMessage` is 8 bits.

The document does not give the base types of `USBDriverDescVersion`,
`USBDriverLoadingOptions` and `USBDriverNotification`. We use `UInt32`.
It does not give the parameters of `USBDriverNotificationCallbackPtr`,
so that type is a `ProcPtr`.

Two more calls come from revision 24v4 of the same document (August
1999):

- `USBAddShimFromDisk` takes an `FSSpec *` and returns `OSStatus`.
  Mac OS USB 1.3 and later export it from `USBFamilyExpertLib`.
- `USBClosePipeByReference` is an old call that Apple tells you not to
  use. The document gives no prototype. We use the same prototype as
  the other pipe calls: one `USBReference` parameter and an `OSStatus`
  result.

No document that we found describes the hub driver calls
(`USBHubAddDevice`, ...), `USBExpertSetDevicePowerStatus`,
`USBConfigureADBShim`, `USBReferenceToRegEntry` and
`USBSAbortQueuesByReference`, so they are not declared.

The HID Library (`<HID.h>`) is declared for PowerPC only, from
chapters 4 and 7 of the same USB document. It has the 19 calls of HID
Library 1.x, the capability structures and the version 2 HID device
dispatch table (`HIDDeviceDispatchTable`). The document does not give
the base types of `HIDUsage` and `HIDReportType`, so we use `UInt32`.
`HIDPreparsedDataRef` and `HIDDeviceConnectionRef` are opaque pointers.
`HIDOpenDeviceProcPtr` returns the connection through a pointer. A
local check against Universal Interfaces 3.4 found no differences in
the calls and the structures. Universal Interfaces 3.4 has the version 3
dispatch table, which adds two entries, and does not have
`kHIDGetInfo_GetIndexedString`. The header keeps the version 2 form of
the document.

The calls of HID Library 2 (`HIDGetCapabilities`, `HIDInitReport`, ...)
are not in the USB document. We wrote them from the documentation
comments of `IOHIDDescriptorParser.h` in Apple's open-source Darwin
releases, which describe the same calls. In `HIDButtonCapabilities` and
`HIDValueCapabilities`, Mac OS has a reserved field where Darwin has
`startBit`. The size is the same. A local check against Universal
Interfaces 3.4 found no differences. `HIDGetHIDLibVersion` is not
declared, because no document gives it.

- Mac OS 9 still runs 68k applications in its emulator, and the
  PowerPC glue in 9.2.1's InterfaceLib and its other libraries still
  calls a 68k trap for many of these. Those calls have that trap and
  selector on 68k (`data/trapinfo-os9.json`; `tools/retrap.py` attaches
  them to definitions that had none). The high-level HFS Plus calls
  (`FSOpenFork`, `FSGetCatalogInfo`, ...) are inline glue that fills in
  a parameter block and calls the `PB...Sync` trap, as 9.2.1's glue
  does.
- The Thread Manager is trap 0xABF2 on 68k (System 7.5 and later, or
  the Thread Manager extension). Its callbacks are plain function
  pointers on PowerPC too, as in Apple's headers, not routine
  descriptors.
- Multiprocessing Services, the converters, URL Access and the Keychain
  live in PowerPC-only libraries, so they are declared for PowerPC
  only. On 68k a call to one fails to compile.

`examples/macos9.c` runs three cooperative threads, reads the System
Folder's Unicode name with `FSFindFolder` and `FSGetCatalogInfo`, plots
its icon with Icon Services and checks anti-aliased text on both CPUs,
and on PowerPC sums numbers in a preemptive MP task and converts Mac
Roman text to UTF-8 with the Text Encoding Converter. Built fat, it runs
on Mac OS 9.2.1 (QEMU's `mac99`) as PowerPC code, and its 68k build runs
there in the 68k emulator.

## QuickTime

`<Movies.h>`, `<ImageCompression.h>`, `<QuickTimeComponents.h>`,
`<MediaHandler.h>`, `<ImageCodec.h>` and `<MoviesFormat.h>` declare the
QuickTime 1.5 API: the Movie Toolbox, the Image Compression Manager, the
movie controller, sequence grabber, standard compression, video
digitizer, media handler and codec component calls (662 calls), with
QuickTime's own 68k code (`0xAAAA` for the Movie Toolbox, `0xAAA3` for
the Image Compression Manager, `_ComponentDispatch` for components). On
PowerPC they import from QuickTimeLib. Some 1992 names were renamed or
became macros before QuickTimeLib shipped (`SetImageDescriptionExtension`,
`MCGetMovie`, ...); those link on 68k only. `<MoviesFormat.h>` has no
declarations: the movie file atom records are not in the documentation
that the definitions are written from.

`examples/quicktime.c` lists the installed compressors, draws 30 frames
in a GWorld, compresses them with the Animation compressor into a new
movie file, opens the file again and plays it in a loop under the
standard movie controller. Its 68k build runs on System 7.1 with
QuickTime 1.5 (QEMU's `q800`), and built fat it runs as PowerPC code on
Mac OS 9.2.1 with QuickTime 5.

### QuickTime 3 and 4

The calls that QuickTime 3 and 4 added are declared for PowerPC only
(931 calls). They come from the QuickTime 4 API Reference (Apple,
1999), on the December 1999 Developer CD. They include the Movie Toolbox
additions, graphics importers and exporters, data handlers, sprites and
wired actions, video effects, the QuickTime Music Architecture,
QuickTime VR (`<QuickTimeVR.h>`) and QuickTime Streaming
(`<QuickTimeStreaming.h>`). On PowerPC they import from QuickTimeLib,
QuickTimeVRLib and QTStreamLib. The reference does not give the 68k
selectors, so these calls are not declared for 68k.

The reference uses some types that it does not define. The definitions
declare them as follows:

- Component types (`MusicComponent`, `NoteAllocator`, `TunePlayer`,
  `RTPReassembler`, and others) are `ComponentInstance`.
- References (`QTVRInstance`, `Sprite`, `SpriteWorld`, `SGOutput`,
  `QTTweener`, the RTP packet references, and others) are pointers to
  structures without fields.
- Callbacks with no documented parameters (`DataHCompletionUPP`,
  `ICMMemoryDisposedUPP`, `DoMCActionUPP`, and others) are
  `UniversalProcPtr`. When the reference gives the parameters, the
  header also declares the `ProcPtr` type.

We compared the declarations with Apple's QuickTime 3 headers on a
local computer. Nothing from those headers is in this SDK. The check
found these errors in the reference, and we corrected them:

- `QTVRGetBackBufferSettings`, `QTVRGetBackBufferMemInfo` and
  `QTVRSetBackBufferPrefs` use a 32-bit `geometry`, not 16-bit.
- `TuneSetPartMix` takes its volume, balance and mix flags as values,
  not as pointers.
- `NASetInstrumentNumber` takes a `long` instrument number.
- `ImageCodecSetTimeCode`, `VideoMediaGetStatistics` and
  `VideoMediaResetStatistics` return `ComponentResult`.

The reference gives an older layout for these structures:
`CDSequenceDataSource`, `EffectsFrameParams`, `ICMFrameTimeRecord`,
`ImageSubCodecDecompressCapabilities`, `ImageSubCodecDecompressRecord`,
`InstCompInfo` and `TCTextOptions`. Thus the header declares them
without fields. The calls that use pointers to them are declared.

### QuickTime 5

`<QuickTime5.h>` declares the calls that QuickTime 4.1 and 5 add, from
the QuickTime 5 API Reference (2001). This includes the streaming
presentation, stream, sourcer and statistics calls (QTStreamLib), the
XML parser calls, the 64-bit file and media calls, and new movie,
media handler, data handler and codec calls. They are for PowerPC only.

The reference uses some types that it does not define. The definitions
declare them as follows:

- `QTSSourcer` and `GraphicImageMovieImportComponent` are
  `ComponentInstance`. `CodecComponentHandle` is a `Handle`.
- The callbacks of the XML parser, `MoviePrePrerollCompleteUPP`,
  `ICMFlushUPP` and the streaming dialog and notification callbacks are
  `UniversalProcPtr`.
- `QTSPresParams`, `QTSSourcerInitParams` and `QTSExportParams` are
  structures without fields. Use a pointer to them.

We compared the declarations with Apple's Universal Interfaces 3.4
headers on a local computer. The check found no differences in the
calls. The reference gives an older layout for
`QTScheduledBandwidthRecord`, without the `prerollDuration` field. Thus
the header declares it without fields. The calls that use pointers to it
are declared.

The reference gives the prototypes of `QTVRGetViewParameter` and
`QTVRSetViewParameter`, but not what they do. They are declared.

The reference does not document `DataHGetInfo`, `RTPMPGetSettings` and
`RTPMPSetSettings`, so they are not declared.

<figure markdown>
![QuickTime on Mac OS 9](images/quicktime-macos9-ppc.png)
<figcaption>A QuickTime movie on Mac OS 9 (PowerPC).</figcaption>
</figure>

## QuickDraw 3D RAVE

`<RAVE.h>` declares QuickDraw 3D RAVE 1.1, the low-level 3D drawing
engine interface. The source is the chapter "QuickDraw 3D RAVE" of
"3D Graphics Programming with QuickDraw 3D 1.5.4" (1997). The header
has the constants, the Mac OS device and clip structures, the method
types, the draw context structure, the `QASetInt`, `QADrawTriGouraud`
and other draw context macros, and 20 calls. The calls are in the
QuickDraw 3D Accelerator library. They are for PowerPC only and use the
C calling convention. The structures use PowerPC alignment.
`<RAVESystem.h>` includes the same declarations. `<Multiverse.h>` does
not include them, because Quesa declares some of the same constants.
Include `<RAVE.h>` to use RAVE.

The book does not give a definition of `TQAError`. The header declares
it as an enumeration of the result codes (`kQANoErr` to
`kQADisplayModeUnsupported`).

We compared the declarations with Apple's Universal Interfaces 3.4
headers on a local computer. The calls, the structures and the constant
values are the same, with these differences from RAVE 1.6:

- `TQADrawContext` has the 24 methods of RAVE 1.1 (104 bytes). RAVE 1.6
  adds more methods at the end (148 bytes). An application gets the
  draw context from `QADrawContextNew`, so the smaller structure is
  safe for RAVE 1.1 calls.
- `kQAGestalt_NumSelectors` is 9, as in the book. RAVE 1.6 has 17
  selectors.
- The RAVE 1.6 calls (`QAInit`, `QAExit`, `QAAccessTexture`,
  `QABigMemoryNew`, `QARegisterEngineWithRefCon`, ...) are not in the
  book, so they are not declared.


The RAVE 1.6 calls `QARegisterEngineWithRefCon`,
`QAGetCurrentEngineRefCon`, `QAAccessTexture`, `QAAccessTextureEnd`,
`QAAccessBitmap` and `QAAccessBitmapEnd` come from "RAVE 1.6
Specification" (QuickDraw 3D 1.6 SDK). The specification does not
define `TQAPixelBuffer`, so it is an incomplete record. The other RAVE
1.6 calls (`QAInit`, `QAExit`, `QABigMemoryNew`, the draw notification
calls, ...) are not in the specification, so they are not declared.
## Sound components

`<Sound.h>` declares the calls that a sound component and an audio
component supply, from Inside Macintosh: Sound, chapters 5 and 6:

- The sound component calls (`SoundComponentInitOutputDevice`,
  `SoundComponentSetOutput`, `SoundComponentAddSource`,
  `SoundComponentGetInfo`, `SoundComponentPlaySourceBuffer`, ...), the
  selectors, the information selectors (`siSampleRate`, `siVolume`,
  ...), the flags, `SoundParamBlock`, `SoundInfoList` and
  `CompressionInfo`.
- The audio component calls (`AudioGetVolume`, `AudioSetMute`,
  `AudioGetInfo`, ...), the selectors, the channel and mute values and
  `AudioInfo`.

These calls are component calls. On 68k each call is a
`_ComponentDispatch` trap with the selector and the parameter size. On
PowerPC the calls are in `SoundLib`.

`CompressionInfoPtr` is now a pointer to `CompressionInfo`, not a
`Ptr`. `kClassicSubType` is `'clas'`, as in the book. Some names in the
book are not in Universal Interfaces 3.4, which uses other names for
them (for example `kSoundHardwareType` is `kSoundOutputDeviceType`).
The header declares both names. The book does not document
`AudioGetBass`, `AudioSetBass`, `AudioGetTreble`, `AudioSetTreble`,
`AudioGetOutputDevice` and `AudioMuteOnEvent`, so they are not
declared.

## Control Strip

`<ControlStrip.h>` declares `SBIsControlStripVisible` and
`SBShowHideControlStrip` for both processors (trap 0xAAF2). It also
declares the module messages (`sdevInitModule`, ...), the feature and
result bits, the bar graph directions, `ControlStripModuleProcPtr` and
12 utility calls for modules (`SBLoadPreferences`, `SBTrackSlider`,
`SBDrawBarGraph`, ...). The source is Technote OS 06, "Control Strip
Modules". The technote does not give the 68k selectors of the utility
calls, so they are declared for PowerPC only (`ControlStripLib`). The
technote spells one call `SBTrackpopupMenu`. The library exports it as
`SBTrackPopupMenu`, and the header uses that name. The technote does
not document the font and hot key calls of Control Strip 1.4
(`SBGetControlStripFontID`, `SBSetShowHideHotKey`, ...), so they are
not declared.

## Translation Manager

`<Translation.h>` and `<TranslationExtensions.h>` declare the
Translation Manager types, constants, result codes and the six calls in
Inside Macintosh: More Macintosh Toolbox, chapter 7:

- `GetFileTypesThatAppCanNativelyOpen`, `ExtendFileTypeList`,
  `CanDocBeOpened` and `TranslateFile` for applications.
- `SetTranslationAdvertisement` and `UpdateTranslationProgress` for
  translation extensions.

The book gives the selectors of `_TranslationDispatch` but not its trap
number. Thus the calls are for PowerPC only (the `Translation` shared
library). The `Do...` routines in the book are routines that a
translation extension writes, so the header does not declare them.

`<Gestalt.h>` has the `gestaltTranslationAttr` ('xlat') and
`gestaltScrapMgrAttr` ('scra') selectors and the bits that tell if the
Standard File Package, the Edition Manager and the Scrap Manager can
translate.

## Color Picker

`<ColorPicker.h>` declares `PickColor` (Color Picker 2.0) and
`NPickColor` (Color Picker 2.1), the parameter blocks `ColorPickerInfo`
and `NColorPickerInfo`, `PMColor`, `NPMColor`, the placement and flag
constants and the callback types. The sources are Advanced Color
Imaging Reference, chapter 2, and Technote 1100, "Color Picker 2.1".
The documents do not give the 68k selectors, so the two calls are for
PowerPC only (`ColorPickerLib`). Technote 1100 removes most other
Color Picker 2.0 calls, so the header does not declare them.

- Advanced Color Imaging Reference calls the Edit menu structure
  `MenuItemInfo`. The header calls it `PickerMenuItemInfo`.
- The flag constants have the `kColorPicker` prefix. The names in the
  book (`DialogIsMoveable`, ...) are available when `OLDROUTINENAMES`
  is 1.
- Technote 1100 does not give the value of
  `kColorPickerCallColorProcLive`. The header uses 512, the next free
  bit.

## QuickDraw GX

`<GXMath.h>`, `<GXTypes.h>`, `<GXErrors.h>`, `<GXEnvironment.h>`,
`<GXGraphics.h>`, `<GXLayout.h>` and `<GXFonts.h>` declare QuickDraw GX
1.0. The sources are the QuickDraw GX books of Inside Macintosh (1994):
"Objects", "Graphics", "Typography" and "Environment and Utilities".
All the headers include `<Multiverse.h>`, so you can include any one.

- The calls are for PowerPC only (`QuickDrawGXLib`). The books do not
  give the 68k trap words.
- Each chapter summary and each reference section give a prototype.
  When the two are different, the headers use the reference section.
  Examples: `GXNewColorProfile` takes a size and a pointer to the
  profile data. `gxLineIsDisplayOnly` is 1. `gxTrailerTypeOpcode` is
  0x3F.
- The compression constants (`gxNoCompression` to `gxOmitCompression`)
  are the 2-bit values 0 to 3, as the stream format chapter tells. Shift
  them left by `gxCompressionShift` to get the opcode bits.
- The book gives -27988 for `invalid_font_scaler_context`. This is an
  error in the table. The header uses -27898, the value between its
  neighbors.
- `GXGetValidationError` returns `long`, and `GXNewShapeVector` returns
  `gxShape`, as the sample code in the books shows.
- `gxAnyNumber` is 1. The books use it as the length of arrays that can
  have any length.
- `GXFlattenFont` takes a pointer to `struct scalerStream`. The books
  do not describe this structure.
- The records use 68k alignment.
- The books do not document 11 `QuickDrawGXLib` exports from later
  versions, for example `GXGetShapeClipType` and
  `GXSetGraphicsPollingHandler`. The headers do not declare them.

## Edition Manager

`FormatType` is a 32-bit value (`OSType`), as in Inside Macintosh:
Interapplication Communication. Before, it was an array of four
characters. C passes an array as a pointer, so calls such as
`ReadEdition(edition, 'TEXT', ...)` did not compile and did not agree
with the system ABI. `<Editions.h>` is now available.

## Native drivers

`<DriverServices.h>`, `<NameRegistry.h>` and `<Devices.h>` declare the
Driver Services Library, the Name Registry and the Driver Loader
Library. The source is "Designing PCI Cards and Drivers for Power
Macintosh Computers" (Apple, 1995-1999), chapters 8 to 11. A native
('ndrv') driver and its expert use these calls. They use the C calling
convention and are for PowerPC only.

`defs/DriverLoader.yaml` has the Driver Loader calls, the DoDriverIO
parameter types (`IOCommandContents`, `IOCommandCode`, `IOCommandKind`
and the driver information structures) and four Driver Services calls
that use types from other headers.

The book does not give the base types of `UnitNumber`, `DriverFlags`,
`DriverOpenCount`, `DriverRefNum`, `PBVersion`, `TaskID`, `AreaID`,
`SoftwareInterruptID` and `InterruptSetOptions`, and it does not define
`DriverEntryPointPtr` and `SoftwareInterruptHandler`. The definitions
use the types that a local check against Apple's Universal Interfaces
3.4 headers found. The IDs are `KernelID`.

The local check also found these errors in the book. The header follows
Universal Interfaces 3.4:

- `ChangeInterruptSetOptions` takes `InterruptSetOptions`, not a pointer.
- `IOCommandIsComplete` returns `OSErr`, not `OSStatus`.
- `RegistryEntryDelete` takes a pointer to the `RegEntryID`.
- `RegistryEntryIDCopy` and `RegistryPropertyIterateDispose` return
  `OSStatus`, not `void`.
- `DriverInitInfo`, `DriverFinalInfo` and `FileBasedDriverRecord` use
  68k alignment (18, 18 and 110 bytes).

The headers also declare these calls from the same book:

- `<PCI.h>`: the Expansion Bus Manager I/O space calls
  (`ExpMgrIORead...`, `ExpMgrIOWrite...`), the interrupt acknowledge
  and special cycle calls, and `EndianSwap16Bit` and `EndianSwap32Bit`
  (chapter 12, `PCILib`).
- `<VideoServices.h>`: the Video Services Library calls
  `VSLNewInterruptService`, `VSLDoInterruptService`,
  `VSLDisposeInterruptService` and `VSLPrepareCursorForHardwareCursor`,
  and the hardware cursor structures (chapter 13, `VideoServicesLib`).
  The book names the service types `kVBLService`, `kHBLService` and
  `kFrameService`. The header also declares the names
  `kVBLInterruptServiceType`, `kHBLInterruptServiceType` and
  `kFrameInterruptServiceType`, with the same values.

The book does not document the power management calls
(`GetDevicePowerLevel`, `SetDevicePowerLevel`, ...), `RegisterDoDriverIO`,
`SetPersistentTimer`, `InPrivilegedMode`, `RegistryEntryCopy`,
`RegistryPropertyRename` and some newer Driver Loader calls, so they are
not declared.

## Find By Content

`<FindByContent.h>` declares the Find By Content library of Mac OS 8.6
and later, which Sherlock uses to index and search the contents of
files. The source is Technote 1180, "Sherlock's Find By Content
Library" (1999). The header has the Gestalt selectors, the result
codes, the callback phase codes and all 27 calls. The calls use the C
calling convention and are for PowerPC only. A local check against
Universal Interfaces 3.4 found no differences.


## Network Setup

`<NetworkSetup.h>` declares the Network Setup Library (Mac OS 8.5 and
later), which reads and writes the network preferences database. The
source is "Network Setup" (Apple, 2000), chapter 3. The header
includes `<OpenTransport.h>`, as the notifier uses `OTNotifyProcPtr`.
Multiverse.h does not include it.

- The calls are for PowerPC only (`CfgOpenTpt`).
- The book spells some calls `OTCCfg...` and uses "." for "," in some
  prototypes. The header uses the names from the text,
  `OTCfgOpenPrefs` and the other `OTCfg...` names.
- The book does not give the value of `kInvalidCfgAreaID`. The header
  does not define it.
- The protocol records of chapter 4 (TCP/IP, Remote Access, modem,
  AppleTalk and infrared preferences) are not declared.
- The records use 68k alignment.

## Network Services Location Manager

`<NSL.h>` and `<NSLCore.h>` declare the Network Services Location (NSL)
Manager of Mac OS 9, which finds network services (for example web,
FTP and AppleShare servers) in neighborhoods. The source is "Network
Services Location Manager 1.1 Developer's Kit" (1998-1999), chapter 3.
The header has the result codes, the search states, the structures,
the callbacks and 35 calls. The calls use the Pascal calling convention
and are for PowerPC only.

The book does not give the types of `NSLClientRef`, `NSLRequestRef`,
`NSLPath`, `NSLServiceType`, `NSLServicesList`, `NSLNeighborhood`,
`NSLSearchState` and `NSLEventCode`. The definitions use the types that
a local check against Apple's Universal Interfaces 3.4 headers found.
`NSLTypedData` is declared without fields. Use a pointer to it.

The local check also found that `NSLStandardRegisterURL` and
`NSLStandardDeregisterURL` return an `NSLError` structure, not an
`OSStatus`. The header follows Universal Interfaces 3.4. The book does
not document `NSLFreeURL` and `NSLSaveURLAliasToFolder`, so they are
not declared.

## vecLib

`<vDSP.h>`, `<vBLAS.h>` and the AltiVec headers below declare vecLib,
the PowerPC math library of Mac OS 9. Multiverse.h does not include
them, because the names are short (`conv`, `vadd`, `dotpr`).

- `<vDSP.h>` declares the FFT, convolution, dot product and vector
  calls. The source is Apple's Accelerate reference, which gives the
  `vDSP_` names. vecLib exports the same calls without the `vDSP_`
  prefix, so the header uses the short names. The arguments are the
  same.
- The Accelerate reference does not give the values of
  `kFFTDirection_Forward`, `kFFTDirection_Inverse` and the `kFFTRadix`
  constants. The values are from the "vDSP Programming Guide" (radix 2
  is 0) and from the apple-accelerate crate (MIT or Apache-2.0).
- `<vBLAS.h>` declares the single-precision CBLAS calls that vecLib
  exports and `SetBLASParamErrorProc`. The source is the CBLAS standard
  (Reference-LAPACK, BSD license) and the Accelerate reference.
- The calls are for PowerPC only (`vecLib`).
- `<vecLibTypes.h>`, `<vBasicOps.h>`, `<vBigNum.h>`, `<vectorOps.h>`
  and `<vfp.h>` declare the AltiVec calls of vecLib: integer vector
  arithmetic, 128-bit to 1024-bit integers, the `vS...` vector BLAS
  calls and the vector math calls (`vsinf`, `vexpf`, ...). The headers
  declare these calls only when the compiler defines `__VEC__`. Compile
  with `-maltivec`.
- The Accelerate reference gives most of these calls in Swift. The
  header uses the C form: `UnsafePointer<T>` is `const T*`,
  `UnsafeMutablePointer<T>` is `T*` and `Int32` is `int`.
- The reference gives `vS64Add` and `vS64Sub` a `vUInt32` type. A local
  check found `vSInt32`, and the header uses `vSInt32`.
- The big integer unions (`vU128` to `vS1024`) have only the vector
  member `v`, because the reference does not give the names of the
  other members. The vector types and the unions use 16-byte alignment.
- The reference does not document `vMultMatMat_...`, `vMultMatVec_...`
  and `vMultVecMat_...`. These 12 calls are not declared.

## File System Manager

`<FSM.h>` declares the File System Manager, which foreign file systems
use to install themselves, and its utility routines (`UTLocateFCB`,
`UTGetBlock`, ...). It also declares `DIXFormat`, `DIXZero`,
`DIReformat` and `PBGetXCatInfo`. The source is "Guide to the File
System Manager", version 1.2 (Apple, 1995).

- On 68k, the utility routines use trap 0xA824 with a selector in D0,
  and `InstallFS` and `RemoveFS` use trap 0xA0AC. The traps and
  selectors come from `data/trapinfo-os9.json`.
- The guide does not give a 68k trap for `GetFSInfo`, `SetFSInfo`,
  `InformFSM` and `InformFFS`. They are for PowerPC only.
- The guide does not give the values of the cache options (`gbDefault`,
  `rbDefault`, ...), the `GetFSInfo` selectors or the component
  interface mask bits. The header does not define them.
- The guide gives `chNotInUse` the value 1, which is also `chNoBuf`. A
  local check found 4, and the header uses 4.
- The guide gives `short` for the `moreName` and `foundDelimiter`
  fields of `ParsePathRec`, but its example sets them to `false`. A
  local check found `Boolean`, and the header uses `Boolean`.
- The utility routines of later File System Manager versions
  (`UTCheckFCB`, `UTAddFCBToSearchList`, ...) are not in the guide, so
  they are not declared.

## Dictionary Manager and Language Analysis Manager

`<Dictionary.h>` declares the Dictionary Manager of Mac OS 8.5 and later
(the `DCM` calls), in addition to the older Dictionary Manager.
`<LanguageAnalysis.h>` declares the Language Analysis Manager (the `LA`
calls) and the parts of speech of the Apple Japanese analysis engine.
The sources are "Dictionary Manager", "Language Analysis Manager" and
"Using Apple Japanese Analysis Engine and Access Method" (Apple, 16
November 1998), "Dictionary Manager Reference" (Apple, 2010) and the
Carbon error reference on the December 2000 Developer CD.

- The calls are in shared libraries and are for PowerPC only.
- `DCMDictionaryManagerAvailable()` and `LALanguageAnalysisAvailable()`
  are macros. They compare the address of the library version call with
  `kUnresolvedCFragSymbolAddress`. On 68k they are `false`.
- Some constants use Apple Event codes that the SDK does not define
  yet (`kAEEquals`, `pClass`, `typeUnicodeText`, `typeShortInteger`).
  The header gives their four-character codes (`'=   '`, `'pcls'`,
  `'utxt'`, `'shor'`).
- No document gives the values of `kLAMorphemesArrayVersion`,
  `kLAEndOfSourceTextMask`, the edge values (`kLAFreeEdge`, ...) or the
  morpheme keys (`keyAEMorphemeTextRange`, ...). The header does not
  define them.
- The document gives `morphemes[]` as the last field of
  `LAMorphemesArray`. The header uses one element, so that C++ code can
  also use the record. Use the `bufferSize` parameter for the size of
  the output buffer, not `sizeof`.
- A local check found the same record sizes, call types and constant
  values as in the documents.

## Other calls from the Mac OS X Reference Library

The legacy references of the Mac OS X Reference Library give these
calls and records.

- Display Manager: `DMConfirmConfiguration`, `DMGetAVPowerState`,
  `DMSetAVPowerState`, `DMGetDisplayMode`, `DMGetGraphicInfoByAVID`,
  `DMGetIndexedComponentFromList` and
  `DMGetIndexedDisplayModeFromList`, with their records and iterator
  callbacks. On 68k they use the Display Manager trap 0xABEB. The
  reference does not give the fields of the video driver records
  (`VDSwitchInfoRec`, `VDPowerStateRec`, ...), so the header declares
  them but does not define them.
- Open Transport: the bit map calls (`OTSetBit`, `OTClearBit`,
  `OTTestBit`, `OTSetFirstClearBit`) and the port reference calls
  (`OTSetBusTypeInPortRef`, `OTSetDeviceTypeInPortRef`,
  `OTGetPortIconFromPortRef`). They are for PowerPC only.
- Power Manager: `MinimumProcessorSpeed`. The reference does not give
  a 68k selector, so it is for PowerPC only.

## Calls from the December 2000 Carbon reference

The Carbon reference on the December 2000 Developer CD gives these calls
and records. The reference also gives the calls that Carbon does not
support.

- `<Debugging.h>` is a new header. It declares the Debugger Services
  calls of DebugLib (`DebugAssert`, `NewDebugComponent`, `TaskLevel`,
  ...), their callbacks and their constants. It also declares
  `dprintf` and `vdprintf`, which the reference marks "Under
  Evaluation". They use the C calling convention. These two names are
  also POSIX calls of the C library, with other arguments. Thus
  `Multiverse.h` does not include `<Debugging.h>`: a program includes it
  by its name.
- Display Manager: the gamma, make and model, display list and profile
  list calls (`DMGetGammaByAVID`, `DMNewDisplayList`, ...), with
  `GammaTbl`, `DMMakeAndModelRec`, `DisplayListEntryRec`,
  `DMProfileListEntryRec` and their iterator callbacks. On 68k they use
  the Display Manager trap 0xABEB.
- Power Manager: the device power calls (`AddDevicePowerHandler`,
  `SetDevicePowerLevel`, ...), the power source calls
  (`AddPowerSource`, ...) and the server mode calls, with
  `PowerSourceParamBlock` and `PowerHandlerProcPtr`.
- Multiprocessing Services: the `MultiprocessingInfo` calls
  (`MPGetNextTaskID`, `MPGetQueueInfo`, ...) and their records.
- Sound Manager: `AudioGetBass`, `AudioSetBass`, `AudioGetTreble`,
  `AudioSetTreble`, `AudioGetOutputDevice` and `AudioMuteOnEvent`.
- QuickTime VR: the cache calls, `QTVRGetCurrentMouseMode` and
  `QTVRInteractionNudge`.
- Open Scripting Architecture: 14 AppleScript and ASDebugging calls
  (`OSAGetHandler`, `OSACopyScript`, ...).
- Driver Loader: 7 calls (`GetDriverDescription`,
  `InstallDriverFromResource`, ...).
- Internet Config: 8 calls (`ICGetVersion`, `ICSendGURLEvent`, ...).

The reference does not give 68k selectors for these calls, except for
the Display Manager. Thus the other calls are for PowerPC only. A local
check found the same record sizes and call types as in the documents.

These calls and records come from the same reference. The 68k code
comes from the glue data in `data/trapinfo-os9.json`.

- `<AVLTree.h>` is a new header. It declares the AVL tree calls of Mac
  OS 8.5 and later (`AVLInit`, `AVLInsert`, `AVLWalk`, ...), with their
  callbacks. On 68k they use trap 0xAA80.
- QuickDraw: the custom transfer mode calls (`GetPortCustomXFerProc`,
  `SetPortCustomXFerProc`) with `CustomXFerRec`, the cursor component
  calls (`OpenCursorComponent`, ...) and `GetPixRowBytes`.
- File Manager: `PBXGetVolInfoSync`, `PBXGetVolInfoAsync` with
  `XVolumeParam`, `PBHTrashVolumeCachesSync` and `PBUnmountVolImmed`.
- File System Manager: the `UT` utility calls for file control blocks
  and the volume cache (`UTCheckFCB`, `UTVolCacheReadIP`, ...).
- Memory Manager: `GetVolumeVirtualMemoryInfo` with
  `VolumeVirtualMemoryInfo`, and `PurgeSpaceTotal`,
  `PurgeSpaceContiguous` and their system heap forms.
- Other calls: `DriverInstall`, `DriverInstallReserveMem`,
  `FlushCodeCacheRange`, `FolderManagerRegisterCallNotificationProcs`,
  `LaunchControlPanel` and `NewCServiceWindow`.

These calls are for PowerPC only, because the reference does not give
68k selectors for them:

- ColorSync Manager: the ColorSync 1.0 calls (`GetProfile`,
  `BeginMatching`, ...) and `CMGetDefaultProfileByUse`,
  `CMLaunchControlPanel` and other calls, with `CMIString` and
  `CMProfileSearchRecord`. The ColorSync Manager reference in the Mac
  OS X Reference Library gives the fields of these records, because the
  December 2000 reference shows them incorrectly.
- Keychain Manager: the callback calls (`KCAddCallback`,
  `KCRemoveCallback`), the AppleShare and path calls, and the C string
  calls (`kcunlock`, `kcfindgenericpassword`, ...). The calls that use
  Core Foundation types are not declared, because the SDK does not
  have Core Foundation.
- ATSUI: the glyph information, glyph metrics and glyph outline calls of
  ATSUI 1.2 (`ATSUGetGlyphInfo`, `ATSUGlyphGetCubicPaths`, ...), with
  their records and callbacks.
- `PBWaitIOComplete` and `UCTextServiceEvent`.
- `<MacTypes.h>` now also defines `Float32`, `Float64` and
  `Float32Point`.

These calls and records also come from the December 2000 reference.
They are for PowerPC only, because the reference does not give 68k
selectors for them:

- `<FileSigning.h>` is a new header. It declares 12 calls of the
  Mac OS 9 file signing library (`SecMacSignFile`,
  `SecMacVerifyFileSimple`, `SecMacHasSignature`, ...), with
  `SecProgressCallbackInfo`, the progress callback and the constants.
  `SecMacVerifyFile` and `SecMacGetDefaultPolicyOIDs` use Core
  Foundation types, so the header does not declare them.
- Multilingual Text Engine: `TXNEchoMode`, `TXNOffsetToPoint`,
  `TXNPointToOffset`, `TXNSetViewRect` and `TXNVersionInformation`.
- Translation Manager: `TranslateScrap`, `GetFileTranslationPaths`,
  `GetPathFromTranslationDialog`, `GetTranslationExtensionName` and
  `GetDocumentKindString`, with `GetScrapDataProcPtr` and
  `FileTranslationSpecArrayPtr`.
- Driver Loader: `FindDriverForDeviceFromFile`,
  `GetNamedDriverDescFromFSSpec`, `FindDriverCandidatesDetailed` and
  `ScanDriverCandidatesDetailed`, with `FileBasedDriverDetailed`.
- Other calls: `TECGetInfo` with `TECInfo`, `NSLFreeURL`,
  `MovieImportValidateDataRef` and `NewFeaturesDialog`.

In the reference, some type definitions do not show the `*` of a
pointer type (for example, `TECInfoPtr`). The headers declare these
types as pointers. A local check found the same record sizes and call
types as in the shipped interface.

## Location Manager

`<LocationManager.h>` declares the 10 calls of the Apple Location
Manager (`ALMGetCurrentLocation`, `ALMSwitchToLocation`,
`ALMPutLocation`, `ALMRegisterNotifyProc`, ...), with
`ALMNotificationProcPtr`. The source is the document "Apple Location
Manager SDK 2.0.1" (January 9, 1998).

The document names the types, but does not define them. A local check
gave these sizes:

| Type | Declared as |
| --- | --- |
| `ALMToken` | an opaque pointer (32 bits) |
| `ALMLocationName` | `Str31` |
| `ALMSwitchActionFlags` | `SInt32` |
| `ALMConfirmChoice` | `SInt16` |
| `ConstALMModuleTypeListPtr` | `const OSType *` |

The document gives the names of the constants (`kALMDefaultSwitchFlags`,
`kALMNoLocationIndex`, ...), but not their values. Thus the header does
not declare them. The calls are in WalkaboutLib and are for PowerPC
only.

## Calls from the October 2001 Carbon reference

The source of these calls is the Carbon reference on the Mac OS X 10.1
Developer Tools CD (October 2001). The reference also shows the calls
that Carbon does not support. A local check found the same record sizes
and call types as in the shipped interface.

- `<FileMapping.h>` declares the 14 file mapping calls of Mac OS 9
  (`FSpOpenMappedFile`, `OpenMappedScratchFile`, `MapFileView`,
  `UnmapFileView`, `GetFileViewInformation`, ...), with
  `MappedFileInformation` (32 bytes) and `FileViewInformation`
  (40 bytes). The reference does not give `OpenMappedFile`, so the
  header does not declare it.
- `<InputSprocket.h>` declares the 11 driver calls (`ISpDevice_New`,
  `ISpElement_New`, `ISpElement_PushSimpleData`, `ISpPlotAppIconSuite`,
  the 4 ADB defer calls of InputSprocketDeferLib, ...), with
  `ISpElementDefinitionStruct` (104 bytes), the meta handler selectors
  and the driver callback types.
- `<ADB.h>` declares `ADBAddress` (a signed byte, from Inside Macintosh:
  Devices) and `ADBServiceRoutineUPP`.
- `<MacTextEditor.h>` declares `TXNGetActionChangeCount`,
  `TXNClearActionChangeCount` and `TXNCountOptions` (MLTE 1.2).
- `NSLSaveURLAliasToFolder`, `LAAddNewWord`, `NumBatteriesInstalled`
  and `DMDisplayGestalt`.
- `LMGetTheCursor`, `LMSetTheCursor`, `LMGetDiskFormatingHFSDefaults`
  and `LMSetDiskFormatingHFSDefaults`. The reference gives no low-memory
  address for these values.

All of these calls are for PowerPC only. The reference gives no 68k
trap or selector for them.

These calls are not declared: `KCChooseCertificate`,
`KCFindX509Certificates` and `SecMacGetDefaultPolicyOIDs` use Core
Foundation types, which classic programs do not have.
`TXNIsObjectAttachedToSpecificWindow` and `PrLoadDriver` have no
prototype in the reference.

## Carbon-era calls for classic programs

Some calls that the Carbon interfaces declare are also in the Mac OS 9
libraries. The classic headers now declare these calls too:

- `<ASDebugging.h>` declares the 16 AppleScript debugger calls
  (`OSADebuggerCreateSession`, `OSADebuggerSessionStep`, ...). On
  Mac OS 9, AppleScriptLib exports them.
- `<IsochronousDataHandler.h>` and `<DeviceControl.h>` declare the
  FireWire video components of QuickTime (`IDHGetDeviceList`,
  `IDHOpenDevice`, `IDHRead`, `DeviceControlDoAVCTransaction`, ...).
  Refer to [Carbon](carbon.md).
- `<MacTextEditor.h>` declares `TXNIsObjectAttachedToSpecificWindow`.

The declarations are the same as for Carbon programs. A local check
found the same call types and record sizes as in the shipped interface.
The calls are for PowerPC only.

## Calls from technotes

Two calls come from technotes in the legacy part of the Apple
developer library:

- `OTSetMemoryLimits` (Technote 1059 and Technote 1128) takes two
  `size_t` values (the size to grow the Open Transport client memory
  pool now and the maximum size) and returns `OSStatus`. The shipped
  Open Transport interface does not declare this call. Call
  `OTSetMemoryLimits(0, 0)` before your server stops.
- `CallComponentUPP` (Technote QT05 and Technote 1004) is a
  `UniversalProcPtr` that InterfaceLib exports as data. Give it to
  `CallUniversalProc` to call a component from PowerPC code. The
  declaration is for PowerPC only.

## ATA Manager

`<ATA.h>` declares the ATA Manager for ATA (IDE) and ATAPI devices. The
sources are these documents:

- The ATA Device Software Guide (1999): the parameter blocks, the
  function codes and `ataManager`.
- The ATA Device 0/1 Software developer note (1998): `ataDeviceID`.
- Technote 1098: the ATA Manager 4 device configuration
  (`ATADevConfig`).
- Technote 1192: the ATA interface module (AIM) interface
  (`ATAReqBlock`, `ATAPluginDispatchTable`, `ataAddATABus`, ...),
  `ATAFamIODone` and `ATAFamBusEventForAIM`.
- Q&A DV26: `ataManager` is a Pascal call through trap `0xAAF1`.

`ataManager` is a trap call on 68k and an InterfaceLib call on PowerPC.
`ATAFamIODone` and `ATAFamBusEventForAIM` are C calls for PowerPC only.

Each parameter block starts with the fields of `ataPBHeader` (48
bytes), and `ataPBHdr` is a second name for it. Most blocks are 96
bytes. `ataBusInquiry` and the `ataPB` union are 184 bytes. The guide
names the register images `devicePB`. This header calls them
`ataTaskFile` with the field names of Technote 1192, and `devicePB` is
a second name. The function codes have the names of the guide
(`ATA_ExecIO`, `ATA_MgrInquiry`, ...).

Notes about the guide:

- In the `ATA_RegAccess` block, the guide shows 3 reserved bytes after
  `altStatDevCntrReg`. One reserved byte gives the 96-byte block, so
  this header uses one byte.
- The guide shows only `iconData` in the `ATA_GetLocationIcon` block.
  This header adds reserved words to make a 96-byte block.
- The guide gives two layouts of `ataDrvrRegister`. This header uses the
  layout for parameter block version 2, which has the event handler
  fields.
- The guide does not give all the fields of `ATAEventRec`, so this
  header does not declare it.

A local check found the same call types and record sizes as in the
shipped interface.
