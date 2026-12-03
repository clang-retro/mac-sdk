# PC Card

The `PCCard.h` header declares part of the PC Card Family programming
interface of Mac OS 8 and 9. A PowerPC driver or program uses these
calls to find a PC Card, to get its configuration data (CIS tuples),
to set windows and to configure the card. The calls are in the
`PCCard` shared library. They are for PowerPC only.

## Source

The source is the draft manual "Mac OS PC Card Family 3.0" of
January 8, 1997, section 7.1, "PCCard Family Programming Interface".
The draft is on the July 2001 Developer CD (SDK 1) and in the CardBus
DDK. The SDK does not include the draft.

The draft is older than the library that Apple shipped. Some calls
changed after the draft. Thus the SDK declares a call only when the
draft and the shipped library interface have the same call shape: the
same name, the same return type, and the same number and types of
arguments. A local check (not in the repository) compared each shape.

## Declared calls

The header declares these 27 calls. All use the C calling convention
and return `OSStatus`.

| Group | Calls |
| --- | --- |
| Client services | `PCCardGetCardServicesInfo`, `PCCardRegisterClient`, `PCCardDeRegisterClient`, `PCCardSetEventMask`, `PCCardGetEventMask`, `PCCardRegisterTimer`, `PCCardGetStatus` |
| Resource management | `PCCardRequestWindow`, `PCCardReleaseWindow`, `PCCardModifyWindow`, `PCCardRequestConfiguration`, `PCCardReleaseConfiguration`, `PCCardModifyConfiguration`, `PCCardResetFunction` |
| Tuples and registers | `PCCardGetFirstTuple`, `PCCardGetNextTuple`, `PCCardReadConfigurationRegister` |
| Card and socket | `PCCardGetCardInfo`, `PCCardEject`, `PCCardSetRingIndicate`, `PCCardEnableModemSound`, `PCCardEnableZoomedVideoSound`, `PCCardSetPowerLevel`, `PCCardGetCardRefFromDeviceRef`, `PCCardGetSocketAndDeviceFromDeviceRef`, `PCCardGetCardRef`, `PCCardGetSocketRef` |

The header also declares the `PCCardEventHandler` callback type. Its
nine arguments are as the draft gives them.

## Changes from the draft text

- The draft spells the deregister call `PCCardDeregisterClient`. The
  library exports `PCCardDeRegisterClient`. The header uses the
  exported name.
- The draft uses the type `RegEntryRef`. The header uses `RegEntryID`
  from `NameRegistry.h`, because the two have the same layout and the
  SDK has no `RegEntryRef`.
- Page footers break some prototypes in the draft text (for example,
  `PCCardModifyWindow` and `PCCardGetFirstTuple`). The header uses the
  prototypes without the footer text.

## Type sizes

The draft names the PCCard types, but does not give their sizes. The
local check gave these sizes:

| Type | Declared as | Size |
| --- | --- | --- |
| `PCCardEvent`, `PCCardEventMask` | `UInt32` | 4 bytes |
| `PCCardClientID`, `PCCardTimerID` | `UInt32` | 4 bytes |
| `PCCardSocket`, `PCCardWindowID`, `PCCardWindowOffset` | `UInt32` | 4 bytes |
| `PCCardAccessSpeed`, `PCCardVoltage` | `UInt32` | 4 bytes |
| `PCCardInterfaceType`, `PCCardCustomInterfaceID` | `UInt32` | 4 bytes |
| `PCCardConfigPresentMask` | `UInt32` | 4 bytes |
| `PCCardConfigRegisterIndex`, `PCCardConfigRegisterOffset` | `UInt32` | 4 bytes |
| `PCCardDevType`, `PCCardSubType` | `UInt32` | 4 bytes |
| `PCCardWindowAttributes`, `PCCardConfigOptions`, `PCCardPowerOptions` | `OptionBits` | 4 bytes |
| `PCCardTupleKind` | `UInt8` | 1 byte |
| `PCCardTupleIterator` | pointer to an opaque structure | 4 bytes |
| `PCCardFunctionConfigReg` | structure of 10 `Byte` fields | 10 bytes |

The draft calls `PCCardFunctionConfigReg` a "byte array" of 16-bit card
register values. The header gives one field for each function
configuration register, in the order of the PC Card Standard: option,
configuration and status, pin replacement, socket and copy, extended
status, I/O base 0 to 3, and I/O limit.

## Calls that are not declared

The header does not declare these calls, because the draft shape is
different from the library shape or the draft does not describe them:

- `PCCardDeRegisterTimer`: the draft gives the return type `OSStatus`,
  but the library call returns no value.
- `PCCardWriteConfigurationRegister`: the draft uses other type names
  and a 32-bit value.
- `PCCardNewTupleIterator`, `PCCardDisposeTupleIterator`,
  `PCCardGetCardType`, `PCCardGetDeviceRef`, `PCCardGetGlobalOptions`,
  `PCCardInquireWindow` and `PCCardEnableZoomedVideo`: the draft does
  not describe them.
- The `CS` calls of section 8 and the `CE` card enabler calls: the
  draft shapes are for the internal family interface. No public shape
  was available to compare.

The SDK does not declare the constants of appendix C of the draft
(events, socket status bits, window attributes and others). The draft
gives their names, but not their values.

## Requirements

- A PowerPC Macintosh with a PC Card or CardBus slot, and Mac OS 8 or
  later with the PC Card Family.
- The program must link to the `PCCard` library. Import it weakly if
  the program must also start on a computer without the library.
