#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

/*
 * GTA Convert - startup diagnostic and interactive menu scaffold.
 * Clean-room implementation using the SC-CL sample project headers.
 * Compiled for the PS3 GTAV target. PS4 loader compatibility is unverified.
 *
 * Controls (GTA control IDs):
 *  INPUT_CONTEXT (51): open / close
 *  INPUT_FRONTEND_UP (172): previous option
 *  INPUT_FRONTEND_DOWN (173): next option
 *  INPUT_FRONTEND_ACCEPT (201): select
 *  INPUT_FRONTEND_CANCEL (202): close
 */

void main()
{
    bool menuOpen = false;
    int selected = 0;
    int optionCount = 4;

    /* One-time startup diagnostic. */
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
                    print("GTA CONVERT: VEHICLE SCANNER - NEXT BUILD", 2500);
                else if (selected == 1)
                    print("GTA CONVERT: VEHICLE COLLECTION - NEXT BUILD", 2500);
                else if (selected == 2)
                    print("GTA CONVERT: DAILY WANTED LIST - NEXT BUILD", 2500);
                else
                    print("GTA CONVERT: SETTINGS - NEXT BUILD", 2500);
                WAIT(250);
            }

            if (selected == 0)
                print("GTA CONVERT MENU | > VEHICLE SCANNER | COLLECTION | WANTED LIST | SETTINGS", 1000);
            else if (selected == 1)
                print("GTA CONVERT MENU | VEHICLE SCANNER | > COLLECTION | WANTED LIST | SETTINGS", 1000);
            else if (selected == 2)
                print("GTA CONVERT MENU | VEHICLE SCANNER | COLLECTION | > WANTED LIST | SETTINGS", 1000);
            else
                print("GTA CONVERT MENU | VEHICLE SCANNER | COLLECTION | WANTED LIST | > SETTINGS", 1000);
        }

        WAIT(0);
    }
}
