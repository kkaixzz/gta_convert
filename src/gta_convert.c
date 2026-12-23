#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

/* GTA Convert - Story Mode field tools.
   All menu controls are isolated while the overlay is open. */

#define PAGE_MAIN 0
#define PAGE_SCANNER 1
#define PAGE_COLLECTION 2
#define PAGE_WANTED 3
#define PAGE_PHONE 4
#define PAGE_SETTINGS 5
#define COLLECTION_CAPACITY 10
#define WANTED_COUNT 5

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

void drawInteger(int value, float x, float y, float scale, RGBA colour)
{
    SET_TEXT_FONT(0);
    SET_TEXT_SCALE(0.0f, scale);
    SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1, RGBA(0, 0, 0, 220));
    SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_INTEGER(value);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x, y));
}

void drawFloat(float value, int decimals, float x, float y, float scale, RGBA colour)
{
    SET_TEXT_FONT(0);
    SET_TEXT_SCALE(0.0f, scale);
    SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1, RGBA(0, 0, 0, 220));
    SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_FLOAT(value, decimals);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x, y));
}

const char* vehicleClassName(int vehicleClass)
{
    if (vehicleClass == 0) return "Compacts";
    if (vehicleClass == 1) return "Sedans";
    if (vehicleClass == 2) return "SUVs";
    if (vehicleClass == 3) return "Coupes";
    if (vehicleClass == 4) return "Muscle";
    if (vehicleClass == 5) return "Sports Classics";
    if (vehicleClass == 6) return "Sports";
    if (vehicleClass == 7) return "Super";
    if (vehicleClass == 8) return "Motorcycles";
    if (vehicleClass == 9) return "Off-road";
    if (vehicleClass == 10) return "Industrial";
    if (vehicleClass == 11) return "Utility";
    if (vehicleClass == 12) return "Vans";
    if (vehicleClass == 13) return "Cycles";
    if (vehicleClass == 14) return "Boats";
    if (vehicleClass == 15) return "Helicopters";
    if (vehicleClass == 16) return "Planes";
    if (vehicleClass == 17) return "Service";
    if (vehicleClass == 18) return "Emergency";
    if (vehicleClass == 19) return "Military";
    if (vehicleClass == 20) return "Commercial";
    if (vehicleClass == 21) return "Trains";
    return "Unknown";
}

const char* getVehicleLabel(Hash model)
{
    const char* modelLabel = GET_DISPLAY_NAME_FROM_VEHICLE_MODEL(model);
    if (modelLabel == 0 || modelLabel[0] == '\0') return "Unknown Vehicle";
    return _GET_LABEL_TEXT(modelLabel);
}

Vehicle getPlayerVehicle()
{
    Ped playerPed = GET_PLAYER_PED(PLAYER_ID());
    if (IS_PED_IN_ANY_VEHICLE(playerPed, false))
        return GET_VEHICLE_PED_IS_IN(playerPed, false);
    return 0;
}

void drawHeader(const char* title, const char* subtitle)
{
    DRAW_RECT(vector2(0.165f, 0.190f), Size(0.265f, 0.065f), RGBA(20, 25, 34, 245));
    DRAW_RECT(vector2(0.165f, 0.225f), Size(0.265f, 0.004f), RGBA(75, 155, 255, 255));
    drawLabel(title, 0.055f, 0.166f, 0.38f, RGBA(255, 255, 255, 255));
    drawLabel(subtitle, 0.055f, 0.207f, 0.20f, RGBA(165, 180, 200, 255));
}

void drawMainMenu(int selected)
{
    DRAW_RECT(vector2(0.165f, 0.330f), Size(0.265f, 0.325f), RGBA(10, 12, 17, 225));
    drawHeader("GTA CONVERT", "STORY MODE  |  FIELD OPERATIONS");
    DRAW_RECT(vector2(0.165f, 0.278f + (selected * 0.050f)), Size(0.245f, 0.041f), RGBA(45, 105, 175, 220));
    drawLabel("Vehicle Scanner", 0.060f, 0.260f, 0.29f, selected == 0 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Vehicle Collection", 0.060f, 0.310f, 0.29f, selected == 1 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Wanted Vehicle List", 0.060f, 0.360f, 0.29f, selected == 2 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Field Phone", 0.060f, 0.410f, 0.29f, selected == 3 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("Settings", 0.060f, 0.460f, 0.29f, selected == 4 ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    drawLabel("LEFT STICK: MOVE     X: SELECT     O: BACK", 0.055f, 0.540f, 0.18f, RGBA(155, 165, 180, 255));
}

void drawScanner(bool showDetails)
{
    Vehicle vehicle = getPlayerVehicle();
    DRAW_RECT(vector2(0.165f, 0.390f), Size(0.265f, 0.430f), RGBA(10, 12, 17, 235));
    drawHeader("VEHICLE SCANNER", "LIVE VEHICLE IDENTIFICATION");

    if (vehicle == 0)
    {
        drawLabel("NO VEHICLE DETECTED", 0.065f, 0.300f, 0.30f, RGBA(255, 190, 95, 255));
        drawLabel("Enter a vehicle to scan it.", 0.065f, 0.355f, 0.24f, RGBA(220, 225, 235, 255));
        drawLabel("The scanner reads your current vehicle.", 0.065f, 0.405f, 0.19f, RGBA(155, 165, 180, 255));
        drawLabel("X: SAVE TO COLLECTION", 0.065f, 0.690f, 0.20f, RGBA(120, 190, 255, 255));
        drawLabel("O: BACK", 0.065f, 0.735f, 0.20f, RGBA(155, 165, 180, 255));
        return;
    }

    {
        Hash model = GET_ENTITY_MODEL(vehicle);
        const char* label = getVehicleLabel(model);
        float speed = GET_ENTITY_SPEED(vehicle) * 3.6f;
        int vehicleClass = GET_VEHICLE_CLASS(vehicle);
        int passengers = GET_VEHICLE_NUMBER_OF_PASSENGERS(vehicle);
        int engine = (int)GET_VEHICLE_ENGINE_HEALTH(vehicle);
        int body = (int)GET_VEHICLE_BODY_HEALTH(vehicle);

        drawLabel(label, 0.065f, 0.285f, 0.34f, RGBA(255, 255, 255, 255));
        drawLabel("CLASS", 0.065f, 0.345f, 0.19f, RGBA(145, 160, 180, 255));
        drawLabel(vehicleClassName(vehicleClass), 0.235f, 0.345f, 0.22f, RGBA(225, 230, 240, 255));
        drawLabel("SPEED  KM/H", 0.065f, 0.395f, 0.19f, RGBA(145, 160, 180, 255));
        drawFloat(speed, 0, 0.235f, 0.392f, 0.24f, RGBA(120, 190, 255, 255));

        if (showDetails)
        {
            drawLabel("ENGINE", 0.065f, 0.445f, 0.19f, RGBA(145, 160, 180, 255));
            drawInteger(engine, 0.235f, 0.442f, 0.22f, RGBA(225, 230, 240, 255));
            drawLabel("BODY", 0.065f, 0.490f, 0.19f, RGBA(145, 160, 180, 255));
            drawInteger(body, 0.235f, 0.487f, 0.22f, RGBA(225, 230, 240, 255));
            drawLabel("PASSENGERS", 0.065f, 0.535f, 0.19f, RGBA(145, 160, 180, 255));
            drawInteger(passengers, 0.235f, 0.532f, 0.22f, RGBA(225, 230, 240, 255));
        }

        drawLabel("X: SAVE THIS VEHICLE", 0.065f, 0.690f, 0.20f, RGBA(120, 190, 255, 255));
        drawLabel("O: BACK", 0.065f, 0.735f, 0.20f, RGBA(155, 165, 180, 255));
    }
}

int addVehicleToCollection(Hash model, Hash collection[COLLECTION_CAPACITY], int count)
{
    int i;
    for (i = 0; i < count; i++)
        if (collection[i] == model) return count;
    if (count < COLLECTION_CAPACITY)
    {
        collection[count] = model;
        return count + 1;
    }
    return count;
}

void drawCollection(Hash collection[COLLECTION_CAPACITY], int count)
{
    int i;
    DRAW_RECT(vector2(0.165f, 0.390f), Size(0.265f, 0.430f), RGBA(10, 12, 17, 235));
    drawHeader("VEHICLE COLLECTION", "YOUR LOCALLY SAVED VEHICLES");

    if (count == 0)
    {
        drawLabel("Your collection is empty.", 0.065f, 0.315f, 0.25f, RGBA(220, 225, 235, 255));
        drawLabel("Scan a vehicle and press X to add it.", 0.065f, 0.370f, 0.20f, RGBA(155, 165, 180, 255));
    }
    else
    {
        for (i = 0; i < count; i++)
        {
            const char* label = getVehicleLabel(collection[i]);
            drawInteger(i + 1, 0.065f, 0.285f + (i * 0.040f), 0.20f, RGBA(120, 190, 255, 255));
            drawLabel(label, 0.095f, 0.285f + (i * 0.040f), 0.22f, RGBA(225, 230, 240, 255));
        }
    }
    drawLabel("X: SCAN CURRENT VEHICLE TO ADD", 0.065f, 0.690f, 0.18f, RGBA(120, 190, 255, 255));
    drawLabel("O: BACK", 0.065f, 0.735f, 0.20f, RGBA(155, 165, 180, 255));
}

void drawWantedList()
{
    const char* wanted[WANTED_COUNT] = { "Adder", "Zentorno", "T20", "Entity XF", "Turismo R" };
    const char* modelNames[WANTED_COUNT] = { "adder", "zentorno", "t20", "entityxf", "turismor" };
    Vehicle vehicle = getPlayerVehicle();
    Hash currentModel = vehicle == 0 ? 0 : GET_ENTITY_MODEL(vehicle);
    int i;

    DRAW_RECT(vector2(0.165f, 0.390f), Size(0.265f, 0.430f), RGBA(10, 12, 17, 235));
    drawHeader("WANTED VEHICLE LIST", "STORY MODE TARGET BOARD");
    for (i = 0; i < WANTED_COUNT; i++)
    {
        bool found = currentModel != 0 && currentModel == GET_HASH_KEY(modelNames[i]);
        drawLabel(wanted[i], 0.065f, 0.300f + (i * 0.065f), 0.25f, RGBA(225, 230, 240, 255));
        drawLabel(found ? "IN VEHICLE" : "NOT SCANNED", 0.260f, 0.300f + (i * 0.065f), 0.17f,
                  found ? RGBA(100, 220, 145, 255) : RGBA(155, 165, 180, 255));
    }
    drawLabel("Enter a listed vehicle to verify it.", 0.065f, 0.690f, 0.19f, RGBA(155, 165, 180, 255));
    drawLabel("O: BACK", 0.065f, 0.735f, 0.20f, RGBA(155, 165, 180, 255));
}

void drawPhone(int phoneTab, int collectionCount, bool showDetails)
{
    const char* tabs[3] = { "Scanner", "Collection", "Wanted List" };
    int i;
    DRAW_RECT(vector2(0.165f, 0.410f), Size(0.265f, 0.490f), RGBA(8, 12, 20, 245));
    drawHeader("FIELD OPERATIONS", "GTA CONVERT MOBILE");
    drawLabel("FIELD PHONE", 0.065f, 0.285f, 0.30f, RGBA(255, 255, 255, 255));
    drawLabel("Choose an app", 0.065f, 0.335f, 0.20f, RGBA(155, 165, 180, 255));

    for (i = 0; i < 3; i++)
    {
        float y = 0.405f + (i * 0.075f);
        if (i == phoneTab)
            DRAW_RECT(vector2(0.165f, y + 0.012f), Size(0.225f, 0.060f), RGBA(45, 105, 175, 220));
        drawLabel(tabs[i], 0.080f, y, 0.24f, i == phoneTab ? RGBA(255,255,255,255) : RGBA(205,212,222,255));
    }

    drawLabel("Saved vehicles", 0.065f, 0.655f, 0.18f, RGBA(155, 165, 180, 255));
    drawInteger(collectionCount, 0.245f, 0.652f, 0.20f, RGBA(120, 190, 255, 255));
    drawLabel(showDetails ? "Scanner detail: ON" : "Scanner detail: OFF", 0.065f, 0.690f, 0.17f, RGBA(155, 165, 180, 255));
    drawLabel("X: OPEN APP     O: BACK", 0.065f, 0.755f, 0.18f, RGBA(155, 165, 180, 255));
}

void drawSettings(bool showDetails)
{
    DRAW_RECT(vector2(0.165f, 0.390f), Size(0.265f, 0.430f), RGBA(10, 12, 17, 235));
    drawHeader("SETTINGS", "FIELD TOOL PREFERENCES");
    drawLabel("Scanner vehicle condition details", 0.065f, 0.315f, 0.20f, RGBA(225, 230, 240, 255));
    drawLabel(showDetails ? "ON" : "OFF", 0.065f, 0.380f, 0.28f,
              showDetails ? RGBA(100, 220, 145, 255) : RGBA(255, 190, 95, 255));
    drawLabel("Press X to toggle this setting.", 0.065f, 0.445f, 0.19f, RGBA(155, 165, 180, 255));
    drawLabel("O: BACK", 0.065f, 0.735f, 0.20f, RGBA(155, 165, 180, 255));
}

void blockMenuControls()
{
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
}

void main()
{
    bool menuOpen = false;
    bool stickUpLatched = false;
    bool stickDownLatched = false;
    bool showDetails = true;
    int page = PAGE_MAIN;
    int selected = 0;
    int phoneTab = 0;
    int collectionCount = 0;
    Hash collection[COLLECTION_CAPACITY];
    int i;
    float stickY = 0.0f;

    for (i = 0; i < COLLECTION_CAPACITY; i++) collection[i] = 0;

    print("GTA CONVERT STORY MODE TOOLS LOADED", 5000);
    WAIT(1000);

    while (true)
    {
        if (!menuOpen && IS_CONTROL_JUST_PRESSED(0, 51))
        {
            menuOpen = true;
            page = PAGE_MAIN;
            selected = 0;
            stickUpLatched = false;
            stickDownLatched = false;
        }

        if (menuOpen)
        {
            blockMenuControls();

            stickY = GET_DISABLED_CONTROL_NORMAL(0, 31);
            if (stickY < -0.60f)
            {
                stickDownLatched = false;
                if (!stickUpLatched)
                {
                    if (page == PAGE_MAIN) { selected--; if (selected < 0) selected = 4; }
                    else if (page == PAGE_PHONE) { phoneTab--; if (phoneTab < 0) phoneTab = 2; }
                    stickUpLatched = true;
                }
            }
            else if (stickY > 0.60f)
            {
                stickUpLatched = false;
                if (!stickDownLatched)
                {
                    if (page == PAGE_MAIN) { selected++; if (selected > 4) selected = 0; }
                    else if (page == PAGE_PHONE) { phoneTab++; if (phoneTab > 2) phoneTab = 0; }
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
                if (page == PAGE_MAIN) menuOpen = false;
                else page = PAGE_MAIN;
            }
            else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, 201))
            {
                if (page == PAGE_MAIN)
                {
                    if (selected == 0) page = PAGE_SCANNER;
                    else if (selected == 1) page = PAGE_COLLECTION;
                    else if (selected == 2) page = PAGE_WANTED;
                    else if (selected == 3) page = PAGE_PHONE;
                    else if (selected == 4) page = PAGE_SETTINGS;
                }
                else if (page == PAGE_SCANNER)
                {
                    Vehicle vehicle = getPlayerVehicle();
                    if (vehicle != 0)
                    {
                        collectionCount = addVehicleToCollection(GET_ENTITY_MODEL(vehicle), collection, collectionCount);
                        print("VEHICLE SAVED TO COLLECTION", 1800);
                    }
                    else print("ENTER A VEHICLE FIRST", 1800);
                }
                else if (page == PAGE_COLLECTION)
                {
                    Vehicle vehicle = getPlayerVehicle();
                    if (vehicle != 0)
                    {
                        collectionCount = addVehicleToCollection(GET_ENTITY_MODEL(vehicle), collection, collectionCount);
                        print("VEHICLE SAVED TO COLLECTION", 1800);
                    }
                    else print("ENTER A VEHICLE FIRST", 1800);
                }
                else if (page == PAGE_PHONE)
                {
                    if (phoneTab == 0) page = PAGE_SCANNER;
                    else if (phoneTab == 1) page = PAGE_COLLECTION;
                    else page = PAGE_WANTED;
                }
                else if (page == PAGE_SETTINGS)
                {
                    showDetails = !showDetails;
                }
            }

            if (menuOpen)
            {
                if (page == PAGE_MAIN) drawMainMenu(selected);
                else if (page == PAGE_SCANNER) drawScanner(showDetails);
                else if (page == PAGE_COLLECTION) drawCollection(collection, collectionCount);
                else if (page == PAGE_WANTED) drawWantedList();
                else if (page == PAGE_PHONE) drawPhone(phoneTab, collectionCount, showDetails);
                else if (page == PAGE_SETTINGS) drawSettings(showDetails);
            }
        }

        WAIT(0);
    }
}
