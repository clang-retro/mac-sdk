/* stdio.h: a stand-in for the C library header. The QuickDraw 3D
   headers include it, and tests/all.c is compiled without a C library.
   It gives only the FILE type. */
typedef struct __sFILE FILE;
