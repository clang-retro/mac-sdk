/* Checks the Carbon-only interfaces of a Carbon application (macapp.py
   --carbon): Core Foundation, Carbon events and the event loop timer.
   It needs no window, so it also runs with no window server. It prints
   "ok NAME" for each check and "all ok" at the end.

   The timer check runs first, before the first output. On Mac OS 9,
   the console window (macapp.py --console window) can open before the
   check, and then CarbonLib 1.4 stops RunCurrentEventLoop at once and
   ignores the QuitEventLoop of the timer. */
#include <Carbon.h>
#include <stdio.h>
#include <string.h>

static int failures;

/* Prints the result of one check.
   ok: nonzero if the check passed.
   name: the name of the check. */
static void check(int ok, const char *name) {
  printf("%s %s\n", ok ? "ok" : "FAILED", name);
  if (!ok)
    failures++;
}

/* Counts the timer calls and stops the event loop.
   timer: the timer.
   data: the counter. */
static pascal void fire(EventLoopTimerRef timer, void *data) {
  (void)timer;
  ++*(int *)data;
  QuitEventLoop(GetCurrentEventLoop());
}

int main(void) {
  char buf[64];
  CFStringRef s;
  CFMutableArrayRef a;
  CFNumberRef n;
  SInt32 v = 0;
  EventRef e;
  UInt32 param = 0;
  EventLoopTimerRef timer;
  OSStatus installed;
  int fired = 0;

  /* The timer check: its results are printed below. */
  installed = InstallEventLoopTimer(GetCurrentEventLoop(), kEventDurationMillisecond * 100, 0,
                                    NewEventLoopTimerUPP(fire), &fired, &timer);
  if (installed == noErr) {
    RunCurrentEventLoop(kEventDurationSecond * 5);
    RemoveEventLoopTimer(timer);
  }

  s = CFStringCreateWithFormat(NULL, NULL, CFSTR("%s-%d"), "carbon", 42);
  check(s && CFStringGetCString(s, buf, sizeof buf, kCFStringEncodingMacRoman) &&
        !strcmp(buf, "carbon-42"), "CFStringCreateWithFormat");
  check(s && CFStringGetLength(s) == 9, "CFStringGetLength");
  check(CFStringCompare(CFSTR("abc"), CFSTR("ABC"), kCFCompareCaseInsensitive) ==
        kCFCompareEqualTo, "CFSTR and CFStringCompare");
  a = CFArrayCreateMutable(NULL, 0, &kCFTypeArrayCallBacks);
  n = CFNumberCreate(NULL, kCFNumberSInt32Type, &(SInt32){7});
  CFArrayAppendValue(a, s);
  CFArrayAppendValue(a, n);
  check(CFArrayGetCount(a) == 2, "CFArray");
  check(CFNumberGetValue(CFArrayGetValueAtIndex(a, 1), kCFNumberSInt32Type, &v) && v == 7,
        "CFNumber");
  CFRelease(n);
  CFRelease(a);
  CFRelease(s);

  check(CreateEvent(NULL, 'test', 1, 0, kEventAttributeNone, &e) == noErr, "CreateEvent");
  param = 0x12345678;
  SetEventParameter(e, 'parm', typeUInt32, sizeof param, &param);
  param = 0;
  check(GetEventParameter(e, 'parm', typeUInt32, NULL, sizeof param, NULL, &param) == noErr &&
        param == 0x12345678, "Set and GetEventParameter");
  check(GetEventClass(e) == 'test' && GetEventKind(e) == 1, "GetEventClass and Kind");
  ReleaseEvent(e);

  check(installed == noErr, "InstallEventLoopTimer");
  check(fired == 1, "event loop timer");

  printf(failures ? "%d FAILED\n" : "all ok\n", failures);
  return failures != 0;
}
