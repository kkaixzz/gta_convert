#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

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
    SET_TEXT_FONT(0); SET_TEXT_SCALE(0.0f, scale); SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1, RGBA(0, 0, 0, 220)); SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(label);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x, y));
}
void drawInteger(int value, float x, float y, float scale, RGBA colour)
{
    SET_TEXT_FONT(0); SET_TEXT_SCALE(0.0f, scale); SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1, RGBA(0, 0, 0, 220)); SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING"); ADD_TEXT_COMPONENT_INTEGER(value);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x, y));
}
void drawFloat(float value, int decimals, float x, float y, float scale, RGBA colour)
{
    SET_TEXT_FONT(0); SET_TEXT_SCALE(0.0f, scale); SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1, RGBA(0, 0, 0, 220)); SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING"); ADD_TEXT_COMPONENT_FLOAT(value, decimals);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x, y));
}
const char* vehicleClassName(int c)
{
    if(c==0)return "Compacts"; if(c==1)return "Sedans"; if(c==2)return "SUVs";
    if(c==3)return "Coupes"; if(c==4)return "Muscle"; if(c==5)return "Sports Classics";
    if(c==6)return "Sports"; if(c==7)return "Super"; if(c==8)return "Motorcycles";
    if(c==9)return "Off-road"; if(c==10)return "Industrial"; if(c==11)return "Utility";
    if(c==12)return "Vans"; if(c==13)return "Cycles"; if(c==14)return "Boats";
    if(c==15)return "Helicopters"; if(c==16)return "Planes"; if(c==17)return "Service";
    if(c==18)return "Emergency"; if(c==19)return "Military"; if(c==20)return "Commercial";
    if(c==21)return "Trains"; return "Unknown";
}
const char* getVehicleLabel(Hash model)
{
    const char* label=GET_DISPLAY_NAME_FROM_VEHICLE_MODEL(model);
    if(label==0 || label[0]=='\\0')return "Unknown Vehicle";
    return _GET_LABEL_TEXT(label);
}
Vehicle getPlayerVehicle()
{
    Ped p=GET_PLAYER_PED(PLAYER_ID());
    if(IS_PED_IN_ANY_VEHICLE(p,false))return GET_VEHICLE_PED_IS_IN(p,false);
    return 0;
}
void drawHeader(const char* title,const char* subtitle)
{
    DRAW_RECT(vector2(0.165f,0.190f),Size(0.265f,0.065f),RGBA(20,25,34,245));
    DRAW_RECT(vector2(0.165f,0.225f),Size(0.265f,0.004f),RGBA(75,155,255,255));
    drawLabel(title,0.055f,0.166f,0.38f,RGBA(255,255,255,255));
    drawLabel(subtitle,0.055f,0.207f,0.20f,RGBA(165,180,200,255));
}
void drawMainMenu(int s)
{
    DRAW_RECT(vector2(0.165f,0.330f),Size(0.265f,0.325f),RGBA(10,12,17,225));
    drawHeader("GTA CONVERT","STORY MODE  |  FIELD OPERATIONS");
    DRAW_RECT(vector2(0.165f,0.278f+(s*0.050f)),Size(0.245f,0.041f),RGBA(45,105,175,220));
    drawLabel("Vehicle Scanner",0.060f,0.260f,0.29f,s==0?RGBA(255,255,255,255):RGBA(205,212,222,255));
    drawLabel("Vehicle Collection",0.060f,0.310f,0.29f,s==1?RGBA(255,255,255,255):RGBA(205,212,222,255));
    drawLabel("Wanted Vehicle List",0.060f,0.360f,0.29f,s==2?RGBA(255,255,255,255):RGBA(205,212,222,255));
    drawLabel("Field Phone",0.060f,0.410f,0.29f,s==3?RGBA(255,255,255,255):RGBA(205,212,222,255));
    drawLabel("Settings",0.060f,0.460f,0.29f,s==4?RGBA(255,255,255,255):RGBA(205,212,222,255));
    drawLabel("LEFT STICK: MOVE   SQUARE: SELECT   O: BACK",0.055f,0.540f,0.18f,RGBA(155,165,180,255));
}
void drawScanner(bool details)
{
    Vehicle v=getPlayerVehicle();
    DRAW_RECT(vector2(0.165f,0.390f),Size(0.265f,0.430f),RGBA(10,12,17,235));
    drawHeader("VEHICLE SCANNER","LIVE VEHICLE IDENTIFICATION");
    if(v==0){drawLabel("NO VEHICLE DETECTED",0.065f,0.300f,0.30f,RGBA(255,190,95,255));drawLabel("Enter a vehicle to scan it.",0.065f,0.355f,0.24f,RGBA(220,225,235,255));drawLabel("SQUARE: SAVE TO COLLECTION",0.065f,0.690f,0.20f,RGBA(120,190,255,255));drawLabel("O: BACK",0.065f,0.735f,0.20f,RGBA(155,165,180,255));return;}
    Hash model=GET_ENTITY_MODEL(v);
    drawLabel(getVehicleLabel(model),0.065f,0.285f,0.34f,RGBA(255,255,255,255));
    drawLabel("CLASS",0.065f,0.345f,0.19f,RGBA(145,160,180,255));
    drawLabel(vehicleClassName(GET_VEHICLE_CLASS(v)),0.235f,0.345f,0.22f,RGBA(225,230,240,255));
    drawLabel("SPEED KM/H",0.065f,0.395f,0.19f,RGBA(145,160,180,255));
    drawFloat(GET_ENTITY_SPEED(v)*3.6f,0,0.235f,0.392f,0.24f,RGBA(120,190,255,255));
    if(details){drawLabel("ENGINE",0.065f,0.445f,0.19f,RGBA(145,160,180,255));drawInteger((int)GET_VEHICLE_ENGINE_HEALTH(v),0.235f,0.442f,0.22f,RGBA(225,230,240,255));drawLabel("BODY",0.065f,0.490f,0.19f,RGBA(145,160,180,255));drawInteger((int)GET_VEHICLE_BODY_HEALTH(v),0.235f,0.487f,0.22f,RGBA(225,230,240,255));drawLabel("PASSENGERS",0.065f,0.535f,0.19f,RGBA(145,160,180,255));drawInteger(GET_VEHICLE_NUMBER_OF_PASSENGERS(v),0.235f,0.532f,0.22f,RGBA(225,230,240,255));}
    drawLabel("SQUARE: SAVE THIS VEHICLE",0.065f,0.690f,0.20f,RGBA(120,190,255,255));drawLabel("O: BACK",0.065f,0.735f,0.20f,RGBA(155,165,180,255));
}
int addVehicleToCollection(Hash model,Hash collection[COLLECTION_CAPACITY],int count)
{
    int i;for(i=0;i<count;i++)if(collection[i]==model)return count;
    if(count<COLLECTION_CAPACITY){collection[count]=model;return count+1;}return count;
}
void drawCollection(Hash collection[COLLECTION_CAPACITY],int count)
{
    int i;DRAW_RECT(vector2(0.165f,0.390f),Size(0.265f,0.430f),RGBA(10,12,17,235));drawHeader("VEHICLE COLLECTION","YOUR LOCALLY SAVED VEHICLES");
    if(count==0){drawLabel("Your collection is empty.",0.065f,0.315f,0.25f,RGBA(220,225,235,255));drawLabel("Scan a vehicle and press SQUARE to add it.",0.065f,0.370f,0.20f,RGBA(155,165,180,255));}
    else for(i=0;i<count;i++){drawInteger(i+1,0.065f,0.285f+(i*0.040f),0.20f,RGBA(120,190,255,255));drawLabel(getVehicleLabel(collection[i]),0.095f,0.285f+(i*0.040f),0.22f,RGBA(225,230,240,255));}
    drawLabel("SQUARE: ADD CURRENT VEHICLE",0.065f,0.690f,0.18f,RGBA(120,190,255,255));drawLabel("O: BACK",0.065f,0.735f,0.20f,RGBA(155,165,180,255));
}
void drawWantedList()
{
    const char* names[5]={"Adder","Zentorno","T20","Entity XF","Turismo R"};
    const char* hashes[5]={"adder","zentorno","t20","entityxf","turismor"};
    Vehicle v=getPlayerVehicle();Hash model=v==0?0:GET_ENTITY_MODEL(v);int i;
    DRAW_RECT(vector2(0.165f,0.390f),Size(0.265f,0.430f),RGBA(10,12,17,235));drawHeader("WANTED VEHICLE LIST","STORY MODE TARGET BOARD");
    for(i=0;i<5;i++){bool found=model!=0&&model==GET_HASH_KEY(hashes[i]);drawLabel(names[i],0.065f,0.300f+(i*0.065f),0.25f,RGBA(225,230,240,255));drawLabel(found?"IN VEHICLE":"NOT SCANNED",0.260f,0.300f+(i*0.065f),0.17f,found?RGBA(100,220,145,255):RGBA(155,165,180,255));}
    drawLabel("Enter a listed vehicle to verify it.",0.065f,0.690f,0.19f,RGBA(155,165,180,255));drawLabel("O: BACK",0.065f,0.735f,0.20f,RGBA(155,165,180,255));
}
void drawPhone(int tab,int count,bool details)
{
    const char* tabs[3]={"Scanner","Collection","Wanted List"};int i;
    DRAW_RECT(vector2(0.165f,0.410f),Size(0.265f,0.490f),RGBA(8,12,20,245));drawHeader("FIELD OPERATIONS","GTA CONVERT MOBILE");
    drawLabel("FIELD PHONE",0.065f,0.285f,0.30f,RGBA(255,255,255,255));drawLabel("Choose an app",0.065f,0.335f,0.20f,RGBA(155,165,180,255));
    for(i=0;i<3;i++){float y=0.405f+(i*0.075f);if(i==tab)DRAW_RECT(vector2(0.165f,y+0.012f),Size(0.225f,0.060f),RGBA(45,105,175,220));drawLabel(tabs[i],0.080f,y,0.24f,i==tab?RGBA(255,255,255,255):RGBA(205,212,222,255));}
    drawLabel("Saved vehicles",0.065f,0.655f,0.18f,RGBA(155,165,180,255));drawInteger(count,0.245f,0.652f,0.20f,RGBA(120,190,255,255));drawLabel(details?"Scanner detail: ON":"Scanner detail: OFF",0.065f,0.690f,0.17f,RGBA(155,165,180,255));drawLabel("SQUARE: OPEN APP   O: BACK",0.065f,0.755f,0.18f,RGBA(155,165,180,255));
}
void drawSettings(bool details)
{
    DRAW_RECT(vector2(0.165f,0.390f),Size(0.265f,0.430f),RGBA(10,12,17,235));drawHeader("SETTINGS","FIELD TOOL PREFERENCES");
    drawLabel("Scanner vehicle condition details",0.065f,0.315f,0.20f,RGBA(225,230,240,255));drawLabel(details?"ON":"OFF",0.065f,0.380f,0.28f,details?RGBA(100,220,145,255):RGBA(255,190,95,255));drawLabel("Press SQUARE to toggle this setting.",0.065f,0.445f,0.19f,RGBA(155,165,180,255));drawLabel("O: BACK",0.065f,0.735f,0.20f,RGBA(155,165,180,255));
}

/* PS controller gameplay mapping: Square is the menu select input on this setup; Circle is back.
   Block gameplay actions while reading those same inputs for the menu. */
void blockMenuControls()
{
    int controls[]={21,22,23,24,25,30,31,32,33,37,44,51,75,76,140,141,142,143,172,173,174,175,187,188,189,190,201,202,257,263,264};
    int i;for(i=0;i<31;i++)DISABLE_CONTROL_ACTION(0,controls[i],true);
}
bool menuSelectPressed()
{
    /* Square is mapped through the disabled gameplay controls detected on this setup. */
    return IS_DISABLED_CONTROL_JUST_PRESSED(0,22) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,76) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,201);
}
bool menuBackPressed()
{
    /* Circle is melee on foot, vehicle exit in a car, or frontend cancel. */
    return IS_DISABLED_CONTROL_JUST_PRESSED(0,140) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,75) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,202);
}
void main()
{
    bool menuOpen=false,upLatch=false,downLatch=false,showDetails=true;
    int page=PAGE_MAIN,selected=0,phoneTab=0,collectionCount=0,i;
    Hash collection[COLLECTION_CAPACITY];float stickY;
    for(i=0;i<COLLECTION_CAPACITY;i++)collection[i]=0;
    print("GTA CONVERT STORY MODE TOOLS LOADED",5000);WAIT(1000);
    while(true)
    {
        if(!menuOpen&&IS_CONTROL_JUST_PRESSED(0,51)){menuOpen=true;page=PAGE_MAIN;selected=0;upLatch=false;downLatch=false;}
        if(menuOpen)
        {
            blockMenuControls();
            stickY=GET_DISABLED_CONTROL_NORMAL(0,31);
            if(stickY < -0.60f){downLatch=false;if(!upLatch){if(page==PAGE_MAIN){selected--;if(selected<0)selected=4;}else if(page==PAGE_PHONE){phoneTab--;if(phoneTab<0)phoneTab=2;}upLatch=true;}}
            else if(stickY > 0.60f){upLatch=false;if(!downLatch){if(page==PAGE_MAIN){selected++;if(selected>4)selected=0;}else if(page==PAGE_PHONE){phoneTab++;if(phoneTab>2)phoneTab=0;}downLatch=true;}}
            else{upLatch=false;downLatch=false;}

            /* Read the physical buttons in both on-foot and vehicle contexts. */
            if(menuBackPressed())
            {if(page==PAGE_MAIN)menuOpen=false;else page=PAGE_MAIN;}
            else if(menuSelectPressed())
            {
                if(page==PAGE_MAIN){if(selected==0)page=PAGE_SCANNER;else if(selected==1)page=PAGE_COLLECTION;else if(selected==2)page=PAGE_WANTED;else if(selected==3)page=PAGE_PHONE;else page=PAGE_SETTINGS;}
                else if(page==PAGE_SCANNER||page==PAGE_COLLECTION){Vehicle v=getPlayerVehicle();if(v!=0){collectionCount=addVehicleToCollection(GET_ENTITY_MODEL(v),collection,collectionCount);print("VEHICLE SAVED TO COLLECTION",1800);}else print("ENTER A VEHICLE FIRST",1800);}
                else if(page==PAGE_PHONE){if(phoneTab==0)page=PAGE_SCANNER;else if(phoneTab==1)page=PAGE_COLLECTION;else page=PAGE_WANTED;}
                else if(page==PAGE_SETTINGS)showDetails=!showDetails;
            }
            if(menuOpen){if(page==PAGE_MAIN)drawMainMenu(selected);else if(page==PAGE_SCANNER)drawScanner(showDetails);else if(page==PAGE_COLLECTION)drawCollection(collection,collectionCount);else if(page==PAGE_WANTED)drawWantedList();else if(page==PAGE_PHONE)drawPhone(phoneTab,collectionCount,showDetails);else if(page==PAGE_SETTINGS)drawSettings(showDetails);}
        }
        WAIT(0);
    }
}
