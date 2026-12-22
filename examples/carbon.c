/* A window that builds as a classic application (68k and PowerPC) and as
   a Carbon application (macapp.py --carbon), which runs natively on
   Mac OS 9 with CarbonLib and on Mac OS X. The Carbon build reads the
   Toolbox records with the accessor functions; <CarbonAccessors.h>
   gives the same functions to the classic build. */
#include <Quickdraw.h>
#include <Fonts.h>
#include <Windows.h>
#include <Menus.h>
#include <TextEdit.h>
#include <Dialogs.h>
#include <Events.h>
#include <CarbonAccessors.h>

#if !TARGET_API_MAC_CARBON
QDGlobals qd;
#endif

/* Initializes the Toolbox. CarbonLib initializes the managers itself, so
   a Carbon application only sets the cursor. */
static void init_toolbox(void) {
#if !TARGET_API_MAC_CARBON
  InitGraf(&qd.thePort);
  InitFonts();
  FlushEvents(everyEvent, 0);
  InitWindows();
  InitMenus();
  TEInit();
  InitDialogs(nil);
#endif
  InitCursor();
}

int main(void) {
  BitMap screen;
  Rect r;
  WindowPtr w;
  EventRecord e;

  init_toolbox();
  GetQDGlobalsScreenBits(&screen);
  SetRect(&r, screen.bounds.left + 60, screen.bounds.top + 80,
          screen.bounds.left + 460, screen.bounds.top + 200);
  w = NewCWindow(nil, &r, "\pclang-retro Carbon", true, documentProc,
                 (WindowPtr)-1, true, 0);
  if (!w)
    return 1;
  SetPortWindowPort(w);
  MoveTo(20, 40);
  DrawString(TARGET_API_MAC_CARBON ? "\pHello from Carbon"
                                   : "\pHello from the classic Toolbox");
  MoveTo(20, 80);
  DrawString("\pClick or press a key to quit.");
#if TARGET_API_MAC_CARBON
  /* Mac OS X buffers the drawing of a window: show it now. */
  QDFlushPortBuffer(GetWindowPort(w), nil);
#endif

  for (;;) {
    if (WaitNextEvent(everyEvent, &e, 30, nil) &&
        (e.what == mouseDown || e.what == keyDown))
      break;
  }
  DisposeWindow(w);
  return 0;
}
