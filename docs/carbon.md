# Carbon applications

Carbon is the part of the Toolbox that operates on Mac OS 8.1 to 9.2
with CarbonLib and on Mac OS X without change. A Carbon application is
a PowerPC application. Mac OS X runs it natively, not in the Classic
environment.

## Make a Carbon application

Use `--carbon`:

```sh
CLANG=path/to/clang python3 tools/macapp.py --carbon -o Hello.bin examples/carbon.c
```

`--carbon` does these steps:

1. It compiles the sources for PowerPC with `TARGET_API_MAC_CARBON=1`.
   The headers then declare the Carbon interface (see below).
2. It links the C library's Mac layer from `lib/ppc-carbon/` (see
   [The C library](#the-c-library)). The other libraries come from
   `lib/ppc/`.
3. `peflink.py --carbon` imports only from CarbonLib. If the program
   calls a function that CarbonLib does not export, the link stops with
   an error that names the function and the library that exports it.
   For example:

       peflink: error: hello.o: undefined symbol .__imp_InitGraf
       (InterfaceLib exports it, but CarbonLib does not)

4. The imports from CarbonLib are not weak. On Mac OS 9 without
   CarbonLib, the Code Fragment Manager does not start the application.
5. It adds an empty `carb` 0 resource. This resource tells Mac OS X
   that the application is a Carbon application.
6. It sets `acceptSuspendResumeEvents` in the `SIZE` resource. Without
   this flag, CarbonLib on Mac OS 9 does not start, and the Finder
   shows "CarbonLib could not start up".

A Carbon application is for PowerPC only. `--carbon` with `--cpu 68k`
or `--cpu fat` stops with an error.

## Write a Carbon program

A Carbon program does not call `InitGraf`, `InitFonts`, `InitWindows`,
`InitMenus`, `TEInit` or `InitDialogs`. CarbonLib initializes these
managers. A Carbon program calls only `InitCursor`.

The QuickDraw globals (`qd`) are not available. Use the accessor
functions, for example `GetQDGlobalsScreenBits` and `GetPortBounds`.
`<CarbonAccessors.h>` gives the same accessor functions to classic
programs, so one source can make both. Refer to `examples/carbon.c`.

The Toolbox records are opaque, as in Apple's Carbon headers.
`OPAQUE_TOOLBOX_STRUCTS` is 1 when `TARGET_API_MAC_CARBON` is 1 on
PowerPC. Then:

| Type | Carbon type |
| --- | --- |
| `GrafPtr`, `CGrafPtr`, `GWorldPtr` | `struct OpaqueGrafPtr *` |
| `WindowPtr`, `WindowRef`, `CWindowPtr` | `struct OpaqueWindowPtr *` |
| `DialogPtr`, `DialogRef`, `CDialogPtr` | `struct OpaqueDialogPtr *` |
| `ControlHandle`, `ControlRef` | `struct OpaqueControlRef *` |
| `MenuHandle`, `MenuRef` | `struct OpaqueMenuRef *` |
| `RgnHandle` | `struct OpaqueRgnHandle *` |

The fields of `GrafPort`, `CGrafPort`, `WindowRecord`, `CWindowRecord`,
`DialogRecord`, `Region`, `ControlRecord`, `MenuInfo`, `TPrPort` and
`TPrDlg` are not declared. A window, a dialog and a port are different
types: use `GetWindowPort`, `GetDialogWindow`, `GetDialogPort` and
`SetPortWindowPort` to go from one to the other. The Carbon mode for
68k (`TARGET_API_MAC_CARBON=1` with the 68k accessor glue) keeps the
records visible.

Mac OS X keeps what the program draws in a buffer. Call
`QDFlushPortBuffer` to show it before the program waits for an event.

## The Carbon interfaces

With `TARGET_API_MAC_CARBON=1`, the headers also declare the interfaces
that only Carbon has. Include `<Carbon.h>` or `<Carbon/Carbon.h>` to get
all of them. The names of Apple's headers (for example
`<CarbonEvents.h>`, `<MacWindows.h>` and `<Navigation.h>`) also work.

- The Carbon Event Manager: `RunApplicationEventLoop`,
  `InstallEventHandler`, `InstallEventLoopTimer`, `CreateEvent`,
  `GetEventParameter` and the other calls.
- Navigation Services 3: `NavCreateGetFileDialog` and the other dialog
  calls.
- The window, menu, control and dialog calls of CarbonLib, the Data
  Browser, the Help Manager, the Scrap Manager of Carbon, the Carbon
  Printing Manager (`PMCore.h`, `PMApplication.h`) and Apple Type
  Services (`ATSFont.h`).
- Core Foundation (`<CoreFoundation/CoreFoundation.h>`): strings,
  arrays, dictionaries, numbers, URLs, bundles, preferences, property
  lists, XML and plug-ins. `CFSTR` makes its strings at run time with
  `__CFStringMakeConstantString` of CarbonLib.
- The QuickDraw port accessors (`GetPortPenSize`, `SetPortClipRegion`
  and the others) and the calls that connect QuickDraw and Quartz
  (`QDBeginCGContext`, `CreateCGContextForPort`). The Quartz types
  (`CGContextRef`, `CGImageRef`, `CGRect`) are in
  `defs/CarbonBaseTypes.yaml`.
- Image Capture (`<ImageCapture/ImageCapture.h>`) and the FireWire video
  components of QuickTime (`<DVComponentGlue/IsochronousDataHandler.h>`
  and `<DVComponentGlue/DeviceControl.h>`). Classic PowerPC programs can
  also use the FireWire video components: they include
  `<IsochronousDataHandler.h>` and `<DeviceControl.h>`. On Mac OS 9,
  IsochronousDataHandlerLib exports the calls. A call that the library
  of the program does not export is unavailable. `IDHDeviceStatus` has
  the 24-byte layout of the QuickTime 6 reference, not the larger layout
  of Mac OS X 10.2.
- The math calls. The C library of the SDK gives the calls of
  `<math.h>` and `<fenv.h>`, as it does for classic programs.
  `<fp.h>` declares the calls of MathLib that the C library does not
  have: `rinttol`, `roundtol` and `nextafterd`. Here, `long double` is
  `double`, so the long double forms of `<fp.h>` and `<Math64.h>` (for
  example `relationl` and `LongDoubleToSInt64`) are macros for the
  double forms.

The headers declare all of the calls that CarbonLib 1.6 exports (see
[Carbon completeness](carbon-completeness.md)). Some of them are for
Mac OS X only (for example `GetProcessPID`, the Dock tile calls and
Image Capture), and an older CarbonLib does not export them. The imports
from CarbonLib are not weak, so the Code Fragment Manager does not
start a program that uses such a call on Mac OS 9. CarbonLib 1.4 of
Mac OS 9.2.1 does not have `GetProcessPID`, for example.

`examples/carbon/events.c` is a Carbon Events application.

### Callbacks

A Carbon program makes a UPP with `NewXUPP` and releases it with
`DisposeXUPP`. With `TARGET_API_MAC_CARBON=1`, these are calls to
CarbonLib, and `InvokeXUPP` calls the routine of a UPP. CarbonLib does
not export `NewRoutineDescriptor`, so the classic macros do not operate.

### Calls that CarbonLib does not export

The Core Foundation headers declare the interface of Mac OS X 10.2.
CarbonLib does not export some of these calls (for example the stream
calls of `CFPropertyList.h`). Each of them has the `unavailable`
attribute. The compiler stops with "CarbonLib does not export it" if a
program uses one. A Toolbox call that CarbonLib does not export is not
declared, or the link stops with an error (see above).

### Where the declarations come from

| Files | Source | Tool |
| --- | --- | --- |
| `defs/carbon/*.yaml` | The Carbon definitions of clang-retro/macosx-sdk: `headers/carbon/*/*.own.yaml` (clean-room, Apache-2.0 WITH LLVM-exception) and `headers/carbon/*/*.yaml` (from `defs/`, MIT and Apache-2.0 WITH LLVM-exception), and the `EXTRA` items of the tool | `tools/import-carbon.py` |
| `include/ImageCapture/`, `include/DVComponentGlue/` | The clean-room C headers of clang-retro/macosx-sdk (`frameworks/`, Apache-2.0 WITH LLVM-exception) | `tools/import-frameworks.py` |
| `include/CoreFoundation/` | CF-368.28 of the Darwin sources, with the changes of macosx-sdk (APSL 2.0) | `tools/import-cf.py` |
| `defs/MacErrors.yaml` | The result codes of `MacErrors.h` of the Darwin sources (APSL 2.0) that `defs/` does not have | `tools/import-errors.py` |
| `defs/CarbonEventErrors.yaml` | The result codes of the Carbon Event Manager, written from the documentation | By hand |
| `defs/CarbonBaseTypes.yaml` | The Quartz types, `pid_t` and the `vers` resource, written from the documentation | By hand |

Each tool takes a macosx-sdk checkout:

```sh
CLANG=path/to/clang python3 tools/import-carbon.py ../macosx-sdk
python3 tools/import-cf.py ../macosx-sdk
python3 tools/import-frameworks.py ../macosx-sdk
python3 tools/import-errors.py ../macosx-sdk
```

Do not edit the files that a tool writes. Change macosx-sdk, then run
the tool again. `tools/import-carbon.py` keeps only these items:

- A function or a variable that CarbonLib exports.
- An item that the classic definitions (`defs/*.yaml`) do not declare.
- An item that uses only declared names.
- An item of a header that has at least one call that CarbonLib
  exports, or an item that such a header needs. The headers of Mac OS X
  only (for example the accessibility headers) thus give nothing.

It keeps an item that has an `if` condition only if the condition is
true for Mac OS X 10.2 (the Core Foundation of CarbonLib) without
`__LP64__`.

For a callback whose UPP type the classic definitions declare, but not
its `NewXUPP`, `DisposeXUPP` and `InvokeXUPP` calls, the tool writes an
`uppcalls` item. `tools/gen-headers.py` declares only the calls of that
item, and the `ProcPtr` and UPP types if no other definition declares
them.

`tools/gen-headers.py` makes `include/mv/carbon/NAME.h` from
`defs/carbon/NAME.yaml`. Each of these headers is empty if
`TARGET_API_MAC_CARBON` is 0. If a definition file that we keep by hand
declares a name after the import, `tools/gen-headers.py` removes the
imported item with that name. `defs/MacErrors.yaml` does the same
(its line "Gives way to the other definition files" sets this).

## Low memory

Mac OS X has no low-memory globals. A program that reads or writes an
address below 0x2000 stops with a bus error. With
`TARGET_API_MAC_CARBON=1` on PowerPC, the headers change these items:

- `LMGetX` and `LMSetX` are calls to CarbonLib if CarbonLib exports
  them. The headers do not declare the other low-memory accessors.
- A Toolbox call that the classic headers give as inline code (for
  example `GetDateTime` and `MemError`, which read low memory) is a call
  to CarbonLib if CarbonLib exports it.

`tools/gen-headers.py` reads `tools/link/imports.json` to find the
names that CarbonLib exports.

## The C library

`runtime/build-libc.sh` builds the Mac layer of the C library
(`libmacos.a` and `libmacconsole.a`) two times for PowerPC. The second
build has `TARGET_API_MAC_CARBON=1` and goes in `lib/ppc-carbon/`. It
uses only the functions that CarbonLib exports:

- Files: `HCreate`, `HOpenDF`, `HOpenRF`, `HDelete` and `HRename` with
  folder ID 0, in place of `Create`, `FSOpen`, `PBOpen`, `FSDelete` and
  `Rename`.
- The current folder: `PBHGetVol` gives its folder ID. On Mac OS X,
  `PBGetCatInfo` of folder ID 0 does not find the current folder.
- The console window: no Toolbox initialization, `WaitNextEvent` in
  place of `SystemTask` and `GetNextEvent`, and `QDFlushPortBuffer`
  after each write.
- `getentropy` reads the mouse and the keyboard with `GetGlobalMouse`,
  `Button` and `GetKeys`.

These parts of the C library are not available to a Carbon program:

- AF_UNIX sockets and named pipes. They use the PPC Toolbox, which
  Carbon does not have. `socket(AF_UNIX, ...)` and `mkfifo` give
  `EAFNOSUPPORT`.
- TCP/IP sockets and the name resolver. They use MacTCP and the classic
  Open Transport calls. The link stops with an error if a Carbon program
  uses them.
- The Open Transport client calls of the C library (`ot.c` and
  `otatalk.c`). A Carbon program calls the Open Transport calls of
  CarbonLib directly. With `TARGET_API_MAC_CARBON=1`, the headers give
  `InitOpenTransport`, `OTOpenEndpoint` and the other classic names as
  macros for the "InContext" calls of CarbonLib.
- The Shared Library Manager (ASLM). `ASLMPresent` gives false.
- The exit status for the emulators. A Carbon program does not write it.

## The import list

The CarbonLib file holds more than one code fragment. Each fragment has
its own name:

| Fragment | Contents |
| --- | --- |
| `CarbonLib` | The Toolbox and Core Foundation |
| `Apple;Carbon;Multimedia` | QuickTime |
| `Apple;Carbon;Networking` | Open Transport |

A program imports each name from the fragment that exports it.
`tools/link/imports.json` gives the names of the CarbonLib stub library
of Universal Interfaces 3.4.2 (CarbonLib 1.6), one list for each
fragment. `tools/link/carbon-fragments.py` puts each name in its
fragment. It reads the fragments from a CarbonLib file, for example
`/System/Library/CFMSupport/CarbonLib` of Mac OS X 10.4. Only the
names come from that file.

## Test on Mac OS 9 and Mac OS X

`tests/run.sh` runs the C library test (`tests/libc.c`) and the console
window test (`tests/console.c`) as Carbon programs in
`tools/simppc.py`. The simulator knows the Carbon functions that the C
library calls.

`tests/run.sh` also links `tests/carbon.c` (Core Foundation and Carbon
events) and `examples/carbon/events.c`. The link makes sure that
CarbonLib exports each call. The simulator does not have Core
Foundation, so it does not run them.

We ran `tests/libc.c` and `tests/carbon.c` as Carbon applications on
Mac OS X 10.4 for PowerPC in QEMU (`qemu-system-ppc -M mac99,via=pmu`),
with `tests/qemu-run.sh` of clang-retro/macosx-sdk. All of their checks
passed. The test runner of that image starts before a user logs in, so
it has no window server. Thus we could not show the window of
`examples/carbon/events.c` there. 
We ran `tests/carbon.c` (with `--console window`) and
`examples/carbon/events.c` on Mac OS 9.2.1 with CarbonLib 1.4 in QEMU
(`-M mac99,via=pmu`). Mac OS 9.2.1 was on the hard disk, and the
applications were on an HFS disk image in the second CD-ROM drive (see
`tools/qemu/boot.sh`). All checks of `tests/carbon.c` passed. The
window of `examples/carbon/events.c` showed its timer, and the close
box stopped the application.

![examples/carbon/events.c on Mac OS 9.2.1 with CarbonLib 1.4.](images/carbon-events-macos9.png)

On Mac OS 9, do not open a window before the first
`RunCurrentEventLoop` of a program that does not use the Carbon Event
Manager for its windows. With a window from `NewWindow` (for example
the console window), CarbonLib 1.4 stops that `RunCurrentEventLoop` at
once with `eventLoopQuitErr`. After that, a `QuitEventLoop` does not
stop `RunCurrentEventLoop`. Thus `tests/carbon.c` runs its timer check
before its first output.

To run a Carbon application from a shell on Mac OS X, put the
data fork and the resource fork in place, then start it with
`LaunchCFMApp`:

```sh
cp App.data App
cat App.rsrc > App/..namedfork/rsrc
/System/Library/Frameworks/Carbon.framework/Versions/A/Support/LaunchCFMApp ./App
```

## Completeness

[Carbon completeness](carbon-completeness.md) counts the names that
CarbonLib exports and the headers declare with
`TARGET_API_MAC_CARBON=1`. It is separate from the classic score.
