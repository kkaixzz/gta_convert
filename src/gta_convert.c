#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

/*
 * GTA Convert - first CSC loader test.
 * Clean-room minimal script based on the SC-CL sample project structure.
 * Built for the PS3 GTAV script target; PS4 loader compatibility is unverified.
 */

void main()
{
    while (true)
    {
        print("GTA CONVERT - CSC LOADED", 1500);
        WAIT(1000);
    }
}

// Build trigger: use corrected workflow source path.

// Rebuild trigger: compile shared native function implementations.

// Rebuild trigger: collect the compiler's generated CSC file.
