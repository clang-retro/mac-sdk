# Open Transport and MacTCP

The SDK has the Open Transport client interface and the MacTCP
interface for 68k and PowerPC. A program can use either interface, or
the BSD sockets of the C library (refer to [Networking and pipes](network.md)).
This page tells what each interface does, which systems it runs on and
how to test it.

## Summary

| Interface | Headers | 68k | PowerPC |
| --- | --- | --- | --- |
| Open Transport | `OpenTransport.h`, `OpenTransportProviders.h` (also `OpenTptInternet.h`), `OpenTransportProtocol.h`, `OpenTransportUNIX.h` | Apple's 68k Open Transport libraries (through ASLM), else the C library over MacTCP | Mac OS's Open Transport libraries |
| MacTCP | `MacTCP.h` (TCP and UDP parameter blocks) | The `.IPP` driver | The `.IPP` driver |
| Name resolver | `AddressXlation.h` | The C library, over the `dnrp` resource | The C library, over the `dnrp` resource |
| BSD sockets | `sys/socket.h`, `netdb.h` | The C library, over MacTCP | The C library, over MacTCP |

## Requirements

- Open Transport on PowerPC needs Open Transport 1.1 or later (Mac OS
  7.5.2 to 9.2.2). The SDK imports `OTClientLib`, `OTClientUtilLib`,
  `OTUtilityLib` and `OTInetClientLib` weakly. Without Open Transport,
  the program starts, and `InitOpenTransport` gives `kOTNotFoundErr`.
- Open Transport on 68k uses Apple's 68k Open Transport libraries when
  Open Transport and the Shared Library Manager (ASLM) are installed.
  Otherwise it needs the `.IPP` driver of MacTCP (System 7). Without
  either, `InitOpenTransport` gives `kOTNotFoundErr`.
- The MacTCP calls need the `.IPP` driver on both processors.
- Names need the resolver: the `dnrp` resource of MacTCP or of the
  TCP/IP control panel. Without the resolver, only dotted addresses
  resolve.

## Open Transport on PowerPC

The calls go to Mac OS's Open Transport. `runtime/libc/ot.c` gives the
calls that Apple's `OpenTransportAppPPC.o` and `OpenTptInetPPC.o`
supplied:

- `InitOpenTransport`, `InitOpenTransportUtilities` and
  `CloseOpenTransport`.
- `OTOpenEndpoint`, `OTAsyncOpenEndpoint`, `OTOpenInternetServices`,
  `OTAsyncOpenInternetServices` and `OTCloseProvider`.
- `OTAllocMem`, `OTAlloc`, `OTRegisterAsClient`,
  `OTUnregisterAsClient`, `OTCreateDeferredTask` and
  `OTCreateSystemTask`.

Open Transport exports these calls only in a private form, with one
more argument: the address of the program's client record. `ot.c` keeps
this record. Apple's `ExitToShell` patch of Open Transport closes the
program's providers when the program quits.

All other calls (for example `OTBind`, `OTSnd`, `OTRcv`, `OTLook`,
`OTInetStringToAddress`) go directly to the Open Transport libraries.

The headers also declare these PowerPC-only calls and their types:

- Transactions (`OTSndRequest`, `OTRcvReply`, `OTSndURequest`, ...)
  and the mapper (`OTRegisterName`, `OTLookupName`, `OTDeleteName`).
- Ports (`OTRegisterPort`, `OTFindPort`, `OTGetIndexedPort`,
  `OTChangePortState`, ...) with `OTPortRecord` and the bus type, device
  type and port flag constants.
- Timer tasks, interrupt sections, lists, atomic 8-bit and 16-bit
  operations, no-copy receive buffers (`OTBuffer`, `OTBufferInfo`,
  `OTReadBuffer`) and gates (`OTGate`).

The sources are Inside Macintosh: Networking With Open Transport and the
developer notes of the Open Transport 1.3 SDK. A local check against
Universal Interfaces 3.4 found these errors in the book, and we
corrected them:

- `TUnitReply` has no `addr` field.
- `OTDequeue` returns `void *`. `OTLeaveGate` returns `Boolean`.
- The port event names are `kOTPortOffline` and `kOTPortOnline` (3 and
  4). The bus type name is `kOTPCCardBus`.
- `OTBufferInfo` uses 68k alignment (10 bytes).
- `OTProcessProcPtr` is the same type as `OTProcessUPP`.

### AppleTalk

`<OpenTptAppleTalk.h>` (the same file as `<OpenTransportProviders.h>`)
declares the AppleTalk part of Open Transport for PowerPC:

- The address formats (`AF_ATALK_DDP`, `AF_ATALK_NBP`, ...) and the
  structures `DDPAddress`, `NBPAddress`, `DDPNBPAddress` and
  `NBPEntity`.
- The NBP name calls (`OTInitNBPEntity`, `OTSetNBPName`,
  `OTExtractNBPZone`, ...) and the address calls (`OTInitDDPAddress`,
  `OTInitNBPAddress`, `OTCompareDDPAddresses`, ...).
- The AppleTalk services provider (`OTOpenAppleTalkServices`,
  `OTATalkGetMyZone`, `OTATalkGetZoneList`, `OTATalkGetInfo`, ...), its
  completion events and `AppleTalkInfo`.
- The provider names (`kDDPName`, `kNBPName`, ...) and the DDP, ATP and
  PAP options (`DDP_OPT_SRCADDR`, `ATP_OPT_REPLYCNT`, ...).

The calls are in `OTATalkConfigCreateLib`. This library exports the
open calls only in the private form. `runtime/libc/otatalk.c` gives
`OTOpenAppleTalkServices` and `OTAsyncOpenAppleTalkServices`, with the
client record of `ot.c`. This file is separate from `ot.c`. Thus only a
program that opens AppleTalk services imports these calls.

The sources are chapter 30 of Inside Macintosh: Networking With Open
Transport and the Open Transport AppleTalk developer note. A local check
against Universal Interfaces 3.4 found these errors in the book, and we
corrected them:

- `OTInitDDPAddress` returns `void`, not `size_t`.
- `NBPAddress` has a semicolon after `fAddressType`, and the typedef of
  `NBPEntity` is `typedef`, not `typdef`.
- `ATK_ADSP` is `'ADSP'` (four characters).
- `NBPEntity` uses 68k alignment (100 bytes).

### Protocol modules, configurators and STREAMS calls

`<OpenTransportProtocol.h>` declares the calls for protocol modules,
port scanners and configurators. The calls are for PowerPC only. They
use the C calling convention.

- Streams (`OTCreateStream`, `OTStreamRead`, `OTStreamPoll`,
  `OTReadMessage`, ...) with `StreamRef`, `PollRef` and `OTReadInfo`.
- Configurations and configurators (`OTCfigNewConfiguration`,
  `OTCfigPushChild`, `OTNewConfigurator`, ...).
- State machines (`OTCreateStateMachine`, `OTSMCallStateProc`, ...)
  with `OTStateMachine`.
- Hash lists (`OTInitHashList`, `OTAddToHashList`,
  `OTFindInHashList`, ...) with `OTHashList`, and random numbers
  (`OTGetRandomSeed`, `OTGetRandomNumber`).

`<OpenTransport.h>` also declares the STREAMS message calls
(`OTGetMessage`, `OTPutMessage` and their priority forms) with
`strbuf`. `<OpenTptInternet.h>` declares `OTInetGetDHCPConfigInfo` with
`InetDHCPOption`.

The sources are the Carbon reference on the December 2000 Developer CD
and the "Open Transport Reference" of the Mac OS X Reference Library. A
local check against Universal Interfaces 3.4 found the same call types
and record sizes. It also found that `OTBand` is 32 bits, not 8 bits.
The Carbon reference agrees, and we corrected the type.

### XTI and STREAMS calls on file descriptors

`<OpenTransportUNIX.h>` (also `<OpenTptXTI.h>`) declares the X/Open
Transport Interface (XTI) calls of Open Transport (`t_bind`,
`t_connect`, `t_snd`, `t_rcv`, ...), the Open Transport additions
(`t_installnotifier`, `t_sndrequest`, `t_resolveaddr`, ...) and the
STREAMS calls (`getmsg`, `putmsg`, `stream_read`, `stream_ioctl`, ...).
The calls are in `OTXTILib`, are for PowerPC only and use the C calling
convention.

- The XTI records (`struct t_call`, `struct t_bind`, ...) are C struct
  tags only, with no typedef. Thus `struct t_bind` and the call
  `t_bind` can both exist.
- `OTXTILib` exports `t_open`, `t_alloc`, `t_close`, `stream_open` and
  `stream_pipe` only in a private form. The SDK does not declare them
  yet. Thus a program cannot open an XTI descriptor yet.
- The header does not declare `poll`, `struct pollfd`, `errno` or
  `t_errno`, because the C library defines them.

The Carbon reference on the December 2000 Developer CD gives the names
and the Open Transport types. It leaves out the plain `int` types. The
`int` types and the XTI records come from the X/Open XTI specification.
A local check against Universal Interfaces 3.4 found the same call types
and record sizes.

## Open Transport on 68k

On 68k, the C library has two forms of each Open Transport call:

- The native form (`runtime/libc/otnative.c`) calls Apple's 68k Open
  Transport libraries through the Apple Shared Library Manager (ASLM).
  Refer to [Shared Library Manager (ASLM)](aslm.md).
- The MacTCP form (`runtime/libc/ot68k.c`) gives the calls itself. It
  uses the BSD sockets of the C library (MacTCP's `.IPP` driver) and
  the name resolver.

`InitOpenTransport` selects the form. When the `otan` Gestalt selector
is present and ASLM is installed, it starts the native libraries.
When that fails, it starts the MacTCP form. The program uses the same
calls with each form. `runtime/libc/ot68k-names.h` lists the calls that
have two forms.

Differences of the native form:

- `OTInetGetInterfaceInfo` and `OTInetGetSecondaryAddresses` always
  use the MacTCP form. In the 68k library, these calls fail on Mac OS
  8.1.
- `OTOpenInternetServices` changes `kDefaultInternetServicesPath` to
  the `dnr` configuration, because the 68k library does not accept
  it.

### The MacTCP form

These parts of the MacTCP form work:

- Endpoints of the `tcp` and `udp` configurations: `OTBind` (with
  `qlen` for a listener), `OTConnect`, `OTRcvConnect`, `OTListen`,
  `OTAccept`, `OTSnd`, `OTRcv`, `OTSndUData`, `OTRcvUData`,
  `OTSndOrderlyDisconnect`, `OTRcvOrderlyDisconnect`,
  `OTSndDisconnect`, `OTRcvDisconnect`, `OTUnbind`, `OTLook`,
  `OTCountDataBytes`, `OTGetEndpointState`, `OTGetEndpointInfo` and
  `OTGetProtAddress`.
- Synchronous and asynchronous mode, blocking and nonblocking mode,
  notifiers and completion events (`T_OPENCOMPLETE`, `T_BINDCOMPLETE`,
  `T_ACCEPTCOMPLETE`, ...), and the events of `OTLook` (`T_LISTEN`,
  `T_CONNECT`, `T_DATA`, `T_ORDREL`, `T_DISCONNECT`).
- The Internet services: `OTInetStringToHost`, `OTInetHostToString`,
  `OTInetGetInterfaceInfo`, `OTInetStringToAddress`,
  `OTInetAddressToName`, `OTInetSysInfo` and `OTInetMailExchange`.
- The utilities: memory, strings, lists, time stamps, atomic
  operations, and deferred and system tasks.

Differences of the MacTCP form from Open Transport:

- A notifier runs when the program calls `OTIdle`, and while a
  synchronous blocking call waits. A notifier never runs at interrupt
  time. A program in asynchronous mode must call `OTIdle` in its event
  loop.
- A deferred task and a system task run at the next `OTIdle`.
- Only `tcp`, `udp` and `dnr` configurations open. Other names (for
  example `ddp` or `rawip`) give `kOTBadConfigurationErr`.
- `OTOptionManagement` accepts the options and gives them back without
  a change. `OTIoctl` and `OTInetQuery` give `kOTNotSupportedErr`.
- `OTInetGetInterfaceInfo` gives the address, the net mask of the
  address class and the broadcast address. It does not give the
  gateway or the name server.

## Starting state of an endpoint

An endpoint starts in synchronous, nonblocking mode, as in Open
Transport. Call `OTSetBlocking` to make the calls wait.

On Mac OS 9.2.1, a blocking `OTRcv` in a program that does not let
other programs run can wait for ever, also when data is there. Use
nonblocking mode and a loop with `OTIdle` and `EventAvail` or
`WaitNextEvent`. `examples/net/fetch.c` shows this loop.

## MacTCP

`MacTCP.h` has the TCP and UDP parameter blocks (`TCPiopb`, `UDPiopb`)
and their control codes. Send them to the `.IPP` driver with
`PBControl`. The C library's sockets use these calls.

`AddressXlation.h` has the name resolver: `OpenResolver`,
`CloseResolver`, `StrToAddr`, `AddrToStr`, `AddrToName`, `EnumCache`,
`HInfo` and `MXInfo`. The C library (`runtime/libc/dnr.c`) loads the
`dnrp` resource from the MacTCP or TCP/IP control panel, or from the
System file, and calls it. On PowerPC it calls the resource through the
Mixed Mode Manager. `OpenResolver` makes `CloseResolver` run when the
program ends.

The resolver gives its result in the low word of `D0`. Open Transport's
resolver puts other bits in the high word. The library uses only the
low word.

## Sample

`examples/net/fetch.c` gets a web page twice: once with Open Transport
and once with BSD sockets. It shows the first line of each reply in a
console window. The same source builds for 68k and PowerPC:

```sh
python3 tools/macapp.py --console window -o Fetch.bin -- examples/net/fetch.c
```

## Tests

- `tests/ot.c` checks the utilities, the Internet services, a TCP
  connection between three endpoints of one program (listener, client
  and worker), a UDP datagram and an asynchronous endpoint with a
  notifier. It prints one `ok` line for each check, then `all ok`.
- `tests/run.sh` runs `tests/ot.c` for 68k in `tools/sim68k.py --os`.
  The simulator has no ASLM, so the test uses the MacTCP form. The fake
  MacTCP of the simulator uses the loopback network of the host.
- On 68k, `tests/ot.c` prints a `note` line that tells which form it
  uses.
- `tools/qemu/nettest.py` runs a program on Mac OS in QEMU. It puts the
  program in the Startup Items folder of a copy of the disk, starts a
  report server (port 7009) and a web server (port 8080) on the host,
  boots QEMU and collects the report. The guest finds the host at
  10.0.2.2.

These runs passed:

| Program | System | Machine | Result |
| --- | --- | --- | --- |
| `tests/ot.c` (68k, native form) | Mac OS 8.1, Open Transport 1.3 | QEMU `q800` | all ok |
| `tests/ot.c` (PowerPC) | Mac OS 9.2.1 install CD | QEMU `mac99` | all ok |
| `examples/net/fetch.c` (68k, native form) | Mac OS 8.1 | QEMU `q800` | Both requests got `200 OK` |
| `examples/net/fetch.c` (PowerPC) | Mac OS 9.2.1 | QEMU `mac99` | Both requests got `200 OK` |

Example commands:

```sh
python3 tools/macapp.py --cpu ppc -o ot-ppc.bin -- tests/ot.c
python3 tools/qemu/nettest.py --machine mac99 --image "Mac OS 9.2.1.iso" ot-ppc.bin

python3 tools/macapp.py --cpu 68k -o ot-68k.bin -- tests/ot.c
python3 tools/qemu/nettest.py --machine q800 --rom q800.rom --image hd81.qcow2 ot-68k.bin
```

The `q800` machine needs a Quadra 800 ROM image and a disk with Mac OS
installed. The SDK cannot supply them.

## Not done yet

- A test of the native form on System 7.5 with Open Transport 1.1.
- A test of AppleTalk, serial and raw IP endpoints.
- An Open Transport path for the BSD sockets on PowerPC. The sockets use
  MacTCP's `.IPP` driver, which Open Transport supplies.
