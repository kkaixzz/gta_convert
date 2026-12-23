#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

/*
 * GTA Convert - visual menu prototype.
 * Built with the SC-CL GTAV/PS3 profile. PS4 runtime compatibility
 * remains unverified; this build is intended for controlled testing.
 */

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
    /* Main panel and header. */
    DRAW_RECT(vector2(0.155f, 0.315f), Size(0.245f, 0.285f), RGBA(10, 12, 17, 225));
    DRAW_RECT(vector2(0.155f, 0.190f), Size(0.245f, 0.060f), RGBA(20, 25, 34, 245));
    DRAW_RECT(vector2(0.155f, 0.222f), Size(0.245f, 0.004f), RGBA(75, 155, 255, 255));

    drawLabel("GTA CONVERT", 0.055f, 0.169f, 0.42f, RGBA(255, 255, 255, 255));
    drawLabel("STORY MODE  |  MAIN MENU", 0.055f, 0.205f, 0.22f, RGBA(165, 180, 200, 255));

    /* Selected row highlight. */
    DRAW_RECT(vector2(0.155f, 0.267f + (selected * 0.047f)), Size(0.225f, 0.038f), RGBA(45, 105, 175, 220));

    drawLabel("Vehicle Scanner", 0.060f, 0.255f, 0.30f, selected == 0 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Vehicle Collection", 0.060f, 0.302f, 0.30f, selected == 1 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Daily Wanted List", 0.060f, 0.349f, 0.30f, selected == 2 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Settings", 0.060f, 0.396f, 0.30f, selected == 3 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));

    drawLabel("DPAD  UP/DOWN: MOVE     X: SELECT     O: CLOSE", 0.055f, 0.456f, 0.19f, RGBA(155, 165, 180, 255));
}

void main()
{
    bool menuOpen = false;
    int selected = 0;
    int optionCount = 4;

    print("GTA CONVERT LOADED", 5000);
    WAIT(1000);

    while (true)
    {
        if (IS_CONTROL_JUST_PRESSED(0, 51))
        {
            menuOpen = !menuOpen;
            WAIT(180);
        }

        if (menuOpen)
        {
            if (IS_CONTROL_JUST_PRESSED(0, 172))
            {
                selected--;
                if (selected < 0) selected = optionCount - 1;
                WAIT(140);
            }

            if (IS_CONTROL_JUST_PRESSED(0, 173))
            {
                selected++;
                if (selected >= optionCount) selected = 0;
                WAIT(140);
            }

            if (IS_CONTROL_JUST_PRESSED(0, 202))
            {
                menuOpen = false;
                WAIT(180);
            }

            if (IS_CONTROL_JUST_PRESSED(0, 201))
            {
                if (selected == 0)
                    print("VEHICLE SCANNER - NOT IMPLEMENTED YET", 2500);
                else if (selected == 1)
                    print("VEHICLE COLLECTION - NOT IMPLEMENTED YET", 2500);
                else if (selected == 2)
                    print("DAILY WANTED LIST - NOT IMPLEMENTED YET", 2500);
                else
                    print("SETTINGS - NOT IMPLEMENTED YET", 2500);
                WAIT(250);
            }

            drawMenu(selected);
        }

        WAIT(0);
    }
}
