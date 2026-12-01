# Not done yet

- Coverage: the headers declare all but 3 undocumented symbols of what
  the ROM's InterfaceLib exports (see docs/coverage.md). Of all the
  Toolbox libraries, the headers declare less: refer to
  docs/completeness.md for each library.
- 68k glue for the rest of `needs-glue.txt` that may have run on 68k,
  whose glue code is not known here: `ATEvent` and `ATPreFlightEvent`
  (the AppleTalk Transition Queue), `GetDefaultUser` and
  `StartSecureSession` (AppleShare), and `KillProcess`.
- Running all of the C library on a real System: `tests/console.c`
  with the console window has run on System 7.6.1 (QEMU `q800`) and
  Mac OS 9.2.1 (QEMU `mac99`), but `tests/libc.c`, with its files, has
  run only in `tools/sim68k.py` and `tools/simppc.py`.
- Threads on a real Thread Manager: `tests/thread.c` has run only on
  the simulators' fake Thread Manager.
- Sockets on a real network: `tests/net.c` has run only on the
  simulators' fake MacTCP and PPC Toolbox. `examples/net/fetch.c` (TCP
  and names) has run on Mac OS 8.1 and 9.2.1 in QEMU.
- Shared libraries in the linkers.
- Programs over 32 KB of 68k code are one CODE segment that large.
  `tests/cxx.cpp` (415 KB of 68k code) has run on System 7.6.1, but no
  System before 7 has been tried with one.
