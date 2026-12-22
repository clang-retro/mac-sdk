/* A Carbon Events application (macapp.py --carbon): a window with a
   title from Core Foundation, a timer and a handler for the close box.
   RunApplicationEventLoop sends the events; the program has no event
   loop of its own. It runs on Mac OS 9 with CarbonLib 1.1 or later and
   on Mac OS X. */
#include <Carbon.h>

/* Counts the timer ticks, which the window shows. */
static int ticks;

/* Draws the window contents.
   window: the window to draw. */
static void draw(WindowRef window) {
  Str255 text;
  CFStringRef s;
  Rect r;

  SetPortWindowPort(window);
  GetPortBounds(GetWindowPort(window), &r);
  EraseRect(&r);
  MoveTo(20, 40);
  DrawString("\pHello from Carbon Events");
  /* A Core Foundation string, drawn as a Pascal string. */
  s = CFStringCreateWithFormat(NULL, NULL, CFSTR("%d ticks"), ticks);
  if (s && CFStringGetPascalString(s, text, sizeof text, kCFStringEncodingMacRoman)) {
    MoveTo(20, 70);
    DrawString(text);
  }
  if (s)
    CFRelease(s);
  QDFlushPortBuffer(GetWindowPort(window), NULL);
}

/* Handles the events of the window.
   call: the next handler in the chain.
   event: the event (a close or a draw event of the window).
   data: the window.
   Returns noErr if it handled the event, else eventNotHandledErr. */
static pascal OSStatus window_events(EventHandlerCallRef call, EventRef event, void *data) {
  (void)call;
  switch (GetEventKind(event)) {
  case kEventWindowClose:
    QuitApplicationEventLoop();
    return noErr;
  case kEventWindowDrawContent:
    draw((WindowRef)data);
    return noErr;
  }
  return eventNotHandledErr;
}

/* Counts one tick and draws the window again.
   timer: the timer.
   data: the window. */
static pascal void tick(EventLoopTimerRef timer, void *data) {
  (void)timer;
  ticks++;
  draw((WindowRef)data);
}

int main(void) {
  static const EventTypeSpec kinds[] = {
    {kEventClassWindow, kEventWindowClose},
    {kEventClassWindow, kEventWindowDrawContent},
  };
  WindowRef window;
  EventLoopTimerRef timer;
  Rect r;

  InitCursor();
  SetRect(&r, 60, 80, 460, 200);
  if (CreateNewWindow(kDocumentWindowClass,
                      kWindowStandardDocumentAttributes | kWindowStandardHandlerAttribute,
                      &r, &window) != noErr)
    return 1;
  SetWindowTitleWithCFString(window, CFSTR("clang-retro Carbon Events"));
  InstallWindowEventHandler(window, NewEventHandlerUPP(window_events),
                            sizeof kinds / sizeof kinds[0], kinds, window, NULL);
  InstallEventLoopTimer(GetMainEventLoop(), kEventDurationSecond, kEventDurationSecond,
                        NewEventLoopTimerUPP(tick), window, &timer);
  ShowWindow(window);
  RunApplicationEventLoop();
  RemoveEventLoopTimer(timer);
  return 0;
}
