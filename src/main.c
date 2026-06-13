/*
 * Get Geared - "Hello, System 6" bring-up.
 *
 * The smallest honest classic Mac Toolbox application: initialize the
 * Toolbox, open a window, draw some text, and pump an event loop until
 * the user clicks or presses a key. Its only job is to prove the
 * Retro68 -> disk image -> System 6.0.8 pipeline works end to end before
 * any game code exists.
 *
 * Target: Macintosh SE, 68000, System 6.0.8, 512x342 1-bit display.
 */

#include <Quickdraw.h>
#include <Windows.h>
#include <Fonts.h>
#include <Events.h>
#include <Menus.h>
#include <TextEdit.h>
#include <Dialogs.h>

/* Pascal string literals use the "\p" prefix under Retro68. */
static void DrawContents(void)
{
    MoveTo(20, 30);
    DrawString("\pGet Geared - System 6 bring-up OK.");
    MoveTo(20, 52);
    DrawString("\pClick or press a key to quit.");
}

int main(void)
{
    WindowPtr   win;
    Rect        bounds;
    EventRecord event;
    Boolean     running = true;

    /* Standard Inside Macintosh init order. qd is Retro68's QuickDraw globals. */
    InitGraf(&qd.thePort);
    InitFonts();
    InitWindows();
    InitMenus();
    TEInit();
    InitDialogs(NULL);
    InitCursor();

    /* A window centered-ish on the SE's 512x342 screen. */
    SetRect(&bounds, 81, 80, 431, 262);
    win = NewWindow(NULL, &bounds, "\pGet Geared", true,
                    documentProc, (WindowPtr)-1L, false, 0);
    SetPort(win);
    DrawContents();

    /*
     * WaitNextEvent is present on System 6.0.8. If we ever target a bare
     * System 6 install without it, fall back to SystemTask + GetNextEvent
     * behind a trap-availability check.
     */
    while (running) {
        if (WaitNextEvent(everyEvent, &event, 30L, NULL)) {
            switch (event.what) {
            case mouseDown:
            case keyDown:
                running = false;
                break;
            case updateEvt:
                SetPort((WindowPtr)event.message);
                BeginUpdate((WindowPtr)event.message);
                DrawContents();
                EndUpdate((WindowPtr)event.message);
                break;
            }
        }
    }

    DisposeWindow(win);
    return 0;
}
