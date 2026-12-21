# The C++ run-time

This file tells how C++ exceptions, the linkers and the static
constructors work on 68k and PowerPC. The two C++ libraries (libc++ and
libstdc++) use the same run-time. [C++](cxx.md) tells how to build and
use the libraries.

## How exceptions work

The two CPUs use different unwind information. On both CPUs,
`libunwind.a` (LLVM's unwinder) reads the information, and the
personality routine of the C++ library (`__gxx_personality_v0` of
libc++abi or of libstdc++) finds the handler.

`runtime/build-libunwind.sh` builds `libunwind.a`. Both
`runtime/build-libcxx.sh` and `runtime/build-libstdcxx.sh` run it.

### 68k

clang writes DWARF call frame information (CFI) in `.eh_frame` for each
function. `tools/link/codelink.py` puts all of `.eh_frame` in one block
in the read-only data, between the symbols `__eh_frame_start` and
`__eh_frame_end`. libunwind searches this block for the frame
description entry (FDE) of each return address. The startup code
(`start.S`) relocates the absolute pointers in the block (the
personality routine and the language-specific data areas) with all the
other pointers.

The 68k CFI of LLVM had three errors, which clang-retro/llvm corrects:

- The return address column was the register A0. Now it is the program
  counter, DWARF register 24, as in GCC.
- The CFA offsets after the stack adjustment and after `LINK` were
  negative. Now they are positive.
- The CFI did not tell where `MOVEM` saved the callee-saved registers.
  Now it does.

clang-retro/llvm also has a 68k port of libunwind
(`Registers_m68k`). It keeps D0 to D7, A0 to A7 and the program counter.
The landing pad gets the exception object in D0 and the type selector
in D1.

On 68k, a function returns a pointer in A0 and an integer in D0. Thus
`_Unwind_GetLanguageSpecificData` of libunwind returns `void *` on 68k,
as in the `unwind.h` that libstdc++ uses.

### PowerPC

clang writes a traceback table after the code of each function, as on
AIX. The table gives the saved registers, the frame size and a pointer
to the exception information (the language-specific data area and the
personality routine). libunwind finds the table: it reads forward from
the return address to the next zero word. clang-retro/llvm lets
libunwind do this on classic Mac OS too, not only on AIX.

clang's assembler cannot assemble libunwind's assembly files for XCOFF.
`runtime/unwind/xcoff-ppc.c` has the two assembly functions of
libunwind (`__unw_getcontext` and `Registers_ppc::jumpto`) as naked
functions.

## What the linkers do for C++

`codelink.py` (68k) and `peflink.py` (PowerPC) do these steps:

- They keep one copy of each inline function, template instance and
  type information object. On 68k, they keep the first COMDAT group of
  each name. On PowerPC, these objects are weak, and the linker uses the
  first definition.
- A strong definition replaces a weak one.
- They remove the sections (68k) or csects (PowerPC) that nothing
  reaches from the entry point and the constructor and destructor
  tables. On 68k, they also remove the FDEs of the removed functions.
- `peflink.py` calculates a word that is the difference of two symbols
  (an `R_POS` and an `R_NEG` relocation at the same address). The
  traceback tables and the exception tables use these words.

`--no-gc-sections` tells a linker to keep all sections.

## Static constructors and destructors

On 68k, clang puts the constructors in `.init_array`. On PowerPC, clang
makes a `__sinit` function for each source file, as on AIX. The C
library's startup code (`__crt_main`) calls them before `main`. The
destructors of global objects run at `exit`, through `__cxa_atexit`.

The destructor of a `thread_local` object runs when its thread stops,
through `__cxa_thread_atexit`. libc++abi has this function. The C
library does not have `__cxa_thread_atexit_impl`, so
`runtime/build-libcxx.sh` builds libc++abi with its own list of
destructors for each thread (`LIBCXXABI_HAS_CXA_THREAD_ATEXIT_IMPL=OFF`).
These destructors use `thread_local` variables, so the C library
releases the `thread_local` copies of a thread only in the last round of
key destructors (`runtime/libc/emutls.c`).
