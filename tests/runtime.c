/* Checks the runtime library (runtime/build.sh): the builtins clang calls
 * for 32- and 64-bit arithmetic and soft float, and the memory and string
 * functions. tests/run.sh links it for both CPUs and runs the 68k build in
 * tools/sim68k.py, which prints each DrawString: "ok" for each check that
 * passes, and the check's name for one that fails.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
#include <Quickdraw.h>
#include <stddef.h>

/* There is no C library yet; these are in the runtime library. */
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
void *memchr(const void *, int, size_t);
size_t strlen(const char *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);
char *strchr(const char *, int);
char *strrchr(const char *, int);

/* volatile, so clang cannot work the answers out while compiling. */
static volatile long a32 = -1234567, b32 = 89;
static volatile unsigned long ua = 4000000000UL, ub = 7;
static volatile long long a64 = -123456789012345LL, b64 = 10007;
static volatile double da = 2.5, db = -0.75;
static volatile float fa = 3.0f, fb = 0.5f;

struct big { char c[61]; long l; };

static int failures;

static void say(const char *what) {
  Str255 s;
  size_t n = strlen(what);
  s[0] = (unsigned char)n;
  memcpy(s + 1, what, n);
  DrawString(s);
}

static void report(const char *what, int ok) {
  say(ok ? "ok" : what);
  if (!ok)
    failures++;
}

/* Splits a count of seconds into hours, minutes and seconds as HHMMSS.
 * tests/run.sh also builds this file with -mcpu=68020. Then clang makes
 * 32-bit divides (divs.l and divu.l) with the quotient in a register that
 * is not d0. Before clang-retro/llvm PR 86, the encoding of these divides
 * also wrote the remainder to d0. */
static __attribute__((noinline)) long hms(long t, long h, long m) {
  long hr = t / h, rest = t - hr * h, mn = rest / m;
  return hr * 10000 + mn * 100 + (rest - mn * m);
}

/* The unsigned version of hms. */
static __attribute__((noinline)) unsigned long uhms(unsigned long t,
                                                    unsigned long h,
                                                    unsigned long m) {
  unsigned long hr = t / h, rest = t - hr * h, mn = rest / m;
  return hr * 10000 + mn * 100 + (rest - mn * m);
}

static volatile long vsec = 4000, vhour = 3600, vmin = 60;

#define MUL64 (-1235432087646536415LL)
#define DIV64 (-12337042971LL)
#define MOD64 (-1548)

int main(void) {
  struct big x, y;
  char buf[32];

  report("mul32", a32 * b32 == -109876463);
  report("div32", a32 / b32 == -13871 && a32 % b32 == -48);
  report("udiv32", ua / ub == 571428571UL && ua % ub == 3);
  report("hms", hms(vsec, vhour, vmin) == 10640 &&
                    uhms(vsec, vhour, vmin) == 10640);
  report("mul64", a64 * b64 == MUL64);
  report("div64", a64 / b64 == DIV64 && a64 % b64 == MOD64);
  report("shift64", (a64 << 13) >> 13 == -123456789012345LL &&
                        ((unsigned long long)ua << 20) >> 20 == 4000000000ULL);
  report("double", da * db == -1.875 && da / db < -3.33 && da / db > -3.34 &&
                       da + db == 1.75 && da - db == 3.25);
  report("float", fa * fb == 1.5f && fa / fb == 6.0f && fa - fb == 2.5f);
  report("convert", (long)(da * 1000.0) == 2500 && (double)b32 == 89.0 &&
                        (long long)(da * 1e12) == 2500000000000LL &&
                        (float)da == 2.5f && (unsigned long)(fa * 1e9f) == 3000000000UL);
  memset(&x, 0x5A, sizeof x);
  x.l = 42;
  y = x;
  report("struct", memcmp(&x, &y, sizeof x) == 0 && y.l == 42 && y.c[60] == 0x5A);
  strcpy(buf, "Hello, ");
  strcat(buf, "Mac");
  report("string", strlen(buf) == 10 && strcmp(buf, "Hello, Mac") == 0 &&
                       strncmp(buf, "Help", 3) == 0 && strchr(buf, 'M') == buf + 7 &&
                       strrchr(buf, 'l') == buf + 3 && memchr(buf, ',', 10) == buf + 5);
  memmove(buf + 1, buf, 5);
  report("memmove", memcmp(buf, "HHello", 6) == 0);
  say(failures ? "FAILED" : "all ok");
  return 0;
}
