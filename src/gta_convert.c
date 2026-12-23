#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

/* Menu controls are blocked on every frame while the menu is open.
   No long WAIT calls are used inside the menu loop. */

void drawLabel(const char* label, float x, float y, float scale, RGBA colour)
{
    SET_TEXT_FONT(0);
    SET_TEXT_SCALE(0.0f, scale);
    SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1, RGBA(0, 0, 0, 220));
    SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(label);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x, y));
}

void drawMenu(int selected)
{
    DRAW_RECT(vector2(0.155f, 0.315f), Size(0.245f, 0.285f), RGBA(10, 12, 17, 225));
    DRAW_RECT(vector2(0.155f, 0.190f), Size(0.245f, 0.060f), RGBA(20, 25, 34, 245));
    DRAW_RECT(vector2(0.155f, 0.222f), Size(0.245f, 0.004f), RGBA(75, 155, 255, 255));
    drawLabel("GTA CONVERT", 0.055f, 0.169f, 0.42f, RGBA(255, 255, 255, 255));
    drawLabel("STORY MODE  |  MAIN MENU", 0.055f, 0.205f, 0.22f, RGBA(165, 180, 200, 255));
    DRAW_RECT(vector2(0.155f, 0.267f + (selected * 0.047f)), Size(0.225f, 0.038f), RGBA(45, 105, 175, 220));
    drawLabel("Vehicle Scanner", 0.060f, 0.255f, 0.30f, selected == 0 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Vehicle Collection", 0.060f, 0.302f, 0.30f, selected == 1 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Daily Wanted List", 0.060f, 0.349f, 0.30f, selected == 2 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Settings", 0.060f, 0.396f, 0.30f, selected == 3 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("LEFT STICK: MOVE     X: SELECT     O: CLOSE", 0.055f, 0.456f, 0.19f, RGBA(155, 165, 180, 255));
}

void main()
{
    bool menuOpen = false;
    bool stickUpLatched = false;
    bool stickDownLatched = false;
    int selected = 0;
    const int optionCount = 4;
    float stickY = 0.0f;

    print("GTA CONVERT LOADED", 5000);
    WAIT(1000);

    while (true)
    {
        if (!menuOpen && IS_CONTROL_JUST_PRESSED(0, 51))
        {
            menuOpen = true;
            stickUpLatched = false;
            stickDownLatched = false;
        }

        if (menuOpen)
        {
            /* Disable gameplay, phone and frontend controls every frame. */
            DISABLE_CONTROL_ACTION(0, 30, true);
            DISABLE_CONTROL_ACTION(0, 31, true);
            DISABLE_CONTROL_ACTION(0, 32, true);
            DISABLE_CONTROL_ACTION(0, 33, true);
            DISABLE_CONTROL_ACTION(0, 51, true);
            DISABLE_CONTROL_ACTION(0, 172, true);
            DISABLE_CONTROL_ACTION(0, 173, true);
            DISABLE_CONTROL_ACTION(0, 174, true);
            DISABLE_CONTROL_ACTION(0, 175, true);
            DISABLE_CONTROL_ACTION(0, 187, true);
            DISABLE_CONTROL_ACTION(0, 188, true);
            DISABLE_CONTROL_ACTION(0, 189, true);
            DISABLE_CONTROL_ACTION(0, 190, true);
            DISABLE_CONTROL_ACTION(0, 201, true);
            DISABLE_CONTROL_ACTION(0, 202, true);

            stickY = GET_DISABLED_CONTROL_NORMAL(0, 31);
            if (stickY < -0.60f)
            {
                stickDownLatched = false;
                if (!stickUpLatched)
                {
                    selected--;
                    if (selected < 0) selected = optionCount - 1;
                    stickUpLatched = true;
                }
            }
            else if (stickY > 0.60f)
            {
                stickUpLatched = false;
                if (!stickDownLatched)
                {
                    selected++;
                    if (selected >= optionCount) selected = 0;
                    stickDownLatched = true;
                }
            }
            else
            {
                stickUpLatched = false;
                stickDownLatched = false;
            }

            if (IS_DISABLED_CONTROL_JUST_PRESSED(0, 202))
            {
                menuOpen = false;
            }
            else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, 201))
            {
                if (selected == 0) print("VEHICLE SCANNER - NEXT BUILD", 2000);
                else if (selected == 1) print("VEHICLE COLLECTION - NEXT BUILD", 2000);
                else if (selected == 2) print("DAILY WANTED LIST - NEXT BUILD", 2000);
                else print("SETTINGS - NEXT BUILD", 2000);
            }

            if (menuOpen) drawMenu(selected);
        }

        WAIT(0);
    }
}
