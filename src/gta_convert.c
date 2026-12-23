#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

/*
 * GTA Convert - first in-game compiler test.
 * Clean-room test script. This is a PS3-targeted GTAV script build,
 * not a verified PS4-native binary.
 */

void main()
{
    while (true)
    {
        Ped player = PLAYER_PED_ID();
        Vehicle vehicle = GET_VEHICLE_PED_IS_IN(player, false);

        if (vehicle != 0)
        {
            Hash model = GET_ENTITY_MODEL(vehicle);
            const char* displayName = GET_DISPLAY_NAME_FROM_VEHICLE_MODEL(model);

            print("GTA CONVERT - VEHICLE SCANNER", 1500);
            print(displayName, 1500);
        }
        else
        {
            print("GTA CONVERT - ENTER A VEHICLE", 1500);
        }

        WAIT(1000);
    }
}
