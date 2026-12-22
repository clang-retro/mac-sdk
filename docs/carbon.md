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

Mac OS X keeps what the program draws in a buffer. Call
`QDFlushPortBuffer` to show it before the program waits for an event.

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

## Test on Mac OS X

`tests/run.sh` runs the C library test (`tests/libc.c`) and the console
window test (`tests/console.c`) as Carbon programs in
`tools/simppc.py`. The simulator knows the Carbon functions that the C
library calls.

We also ran `tests/libc.c` as a Carbon application on Mac OS X 10.4 for
PowerPC in QEMU (`qemu-system-ppc -M mac99,via=pmu`). All of its checks
passed. To run a Carbon application from a shell on Mac OS X, put the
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
