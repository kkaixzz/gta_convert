#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

void drawLabel(const char* label,float x,float y,float scale,RGBA colour)
{
    SET_TEXT_FONT(0); SET_TEXT_SCALE(0.0f,scale); SET_TEXT_COLOUR(colour);
    SET_TEXT_DROPSHADOW(1,RGBA(0,0,0,220)); SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(label);
    END_TEXT_COMMAND_DISPLAY_TEXT(vector2(x,y));
}
void drawMenu(int page,int selected,bool left,bool right,bool hazards,bool trafficEnabled,bool immersionEnabled)
{
    DRAW_RECT(vector2(0.165f,0.405f),Size(0.265f,0.365f),RGBA(10,12,17,240));
    DRAW_RECT(vector2(0.165f,0.235f),Size(0.265f,0.065f),RGBA(20,25,34,245));
    DRAW_RECT(vector2(0.165f,0.270f),Size(0.265f,0.004f),RGBA(75,155,255,255));
    if(page==0){
        drawLabel("REALISM MENU",0.065f,0.210f,0.36f,RGBA(255,255,255,255));
        drawLabel("SELECT A CATEGORY",0.065f,0.250f,0.17f,RGBA(165,180,200,255));
        const char* names[2]={"Signal Control","Realistic Driving"};
        int i;
        for(i=0;i<2;i++){
            float y=0.365f+(i*0.085f);
            if(i==selected)DRAW_RECT(vector2(0.165f,y+0.012f),Size(0.235f,0.060f),RGBA(45,105,175,220));
            drawLabel(names[i],0.075f,y,0.25f,i==selected?RGBA(255,255,255,255):RGBA(205,212,222,255));
        }
        drawLabel("LEFT STICK: MOVE   SQUARE: OPEN",0.065f,0.625f,0.17f,RGBA(155,165,180,255));
        drawLabel("O: CLOSE",0.065f,0.665f,0.17f,RGBA(155,165,180,255));
    }else if(page==1){
        drawLabel("SIGNAL CONTROL",0.065f,0.210f,0.36f,RGBA(255,255,255,255));
        const char* names[4]={"Left indicator","Right indicator","Hazard lights","All signals OFF"};
        bool states[3]={left,right,hazards};
        int i;
        for(i=0;i<4;i++){
            float y=0.340f+(i*0.065f);
            if(i==selected)DRAW_RECT(vector2(0.165f,y+0.012f),Size(0.235f,0.052f),RGBA(45,105,175,220));
            drawLabel(names[i],0.075f,y,0.25f,i==selected?RGBA(255,255,255,255):RGBA(205,212,222,255));
            if(i<3)drawLabel(states[i]?"ON":"OFF",0.300f,y,0.18f,states[i]?RGBA(100,220,145,255):RGBA(170,175,185,255));
        }
        drawLabel("SQUARE: SELECT   O: BACK",0.065f,0.625f,0.17f,RGBA(155,165,180,255));
    }else{
        drawLabel("REALISTIC DRIVING",0.065f,0.210f,0.32f,RGBA(255,255,255,255));
        const char* names[2]={"Calmer NPC traffic","Steering indicators"};
        bool states[2]={trafficEnabled,immersionEnabled};
        int i;
        for(i=0;i<2;i++){
            float y=0.365f+(i*0.085f);
            if(i==selected)DRAW_RECT(vector2(0.165f,y+0.012f),Size(0.235f,0.060f),RGBA(45,105,175,220));
            drawLabel(names[i],0.075f,y,0.23f,i==selected?RGBA(255,255,255,255):RGBA(205,212,222,255));
            drawLabel(states[i]?"ON":"OFF",0.300f,y,0.18f,states[i]?RGBA(100,220,145,255):RGBA(170,175,185,255));
        }
        drawLabel("SQUARE: TOGGLE   O: BACK",0.065f,0.625f,0.17f,RGBA(155,165,180,255));
    }
}
void blockMenuControls()
{
    int controls[]={19,21,22,23,24,25,26,30,31,32,33,37,44,45,51,75,76,140,141,142,143,172,173,174,175,187,188,189,190,201,202,257,263,264};
    int i;for(i=0;i<35;i++)DISABLE_CONTROL_ACTION(0,controls[i],true);
}
bool menuSelectPressed()
{
    return IS_DISABLED_CONTROL_JUST_PRESSED(0,22) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,76) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,201);
}
bool menuBackPressed()
{
    return IS_DISABLED_CONTROL_JUST_PRESSED(0,140) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,75) ||
           IS_DISABLED_CONTROL_JUST_PRESSED(0,202);
}
void applySignals(Vehicle v,bool left,bool right)
{
    SET_VEHICLE_INDICATOR_LIGHTS(v,0,left);
    SET_VEHICLE_INDICATOR_LIGHTS(v,1,right);
}

/* Apply a calmer, more predictable driving style to one nearby ambient vehicle
   at a time. This only affects NPC-driven vehicles, never the player's vehicle. */
void updateAmbientTraffic(Ped player,vector3 playerPos)
{
    Vehicle trafficVehicle;
    Ped driver;
    trafficVehicle=GET_RANDOM_VEHICLE_IN_SPHERE(playerPos,55.0f,0,70);
    if(trafficVehicle==0)return;
    if(trafficVehicle==GET_VEHICLE_PED_IS_IN(player,false))return;
    driver=GET_PED_IN_VEHICLE_SEAT(trafficVehicle,-1);
    if(driver==0 || driver==player || !DOES_ENTITY_EXIST(driver))return;
    if(IS_PED_IN_ANY_VEHICLE(driver,false)){
        SET_DRIVE_TASK_DRIVING_STYLE(driver,786603);
        SET_DRIVE_TASK_CRUISE_SPEED(driver,18.0f);
    }
}

/* Turn indicators follow deliberate steering input and cancel after the
   steering input returns to centre. GTA control 59 is vehicle steering. */
void updateDrivingImmersion(Vehicle vehicle,float steer,bool* autoLeft,bool* autoRight,int* neutralSince)
{
    int now=GET_GAME_TIMER();
    if(steer < -0.38f){
        *autoLeft=true;*autoRight=false;*neutralSince=0;
        SET_VEHICLE_INDICATOR_LIGHTS(vehicle,0,true);
        SET_VEHICLE_INDICATOR_LIGHTS(vehicle,1,false);
    }else if(steer > 0.38f){
        *autoRight=true;*autoLeft=false;*neutralSince=0;
        SET_VEHICLE_INDICATOR_LIGHTS(vehicle,0,false);
        SET_VEHICLE_INDICATOR_LIGHTS(vehicle,1,true);
    }else if(*autoLeft || *autoRight){
        if(*neutralSince==0)*neutralSince=now;
        if(now-*neutralSince>650){
            *autoLeft=false;*autoRight=false;*neutralSince=0;
            SET_VEHICLE_INDICATOR_LIGHTS(vehicle,0,false);
            SET_VEHICLE_INDICATOR_LIGHTS(vehicle,1,false);
        }
    }
}

void main()
{
    bool menuOpen=false,upLatch=false,downLatch=false;
    bool left=false,right=false,hazards=false;
    bool autoLeft=false,autoRight=false;
    bool trafficEnabled=true,immersionEnabled=true;
    int page=0,selected=0,trafficUpdateAt=0,neutralSince=0;
    float stickY,steer;Vehicle v;Ped player;vector3 playerPos;
    print("REALISM CONTROL LOADED",4000);WAIT(1000);
    while(true)
    {
        player=GET_PLAYER_PED(PLAYER_ID());
        if(!menuOpen && ((IS_CONTROL_PRESSED(0,37) && IS_CONTROL_JUST_PRESSED(0,26)) ||
                         (IS_CONTROL_PRESSED(0,26) && IS_CONTROL_JUST_PRESSED(0,37)))){
            menuOpen=true;page=0;selected=0;upLatch=false;downLatch=false;
        }

        if(!menuOpen && player!=0 && IS_PED_IN_ANY_VEHICLE(player,false)){
            v=GET_VEHICLE_PED_IS_IN(player,false);
            if(v!=0){
                steer=GET_CONTROL_NORMAL(0,59);
                if(immersionEnabled && !left && !right && !hazards)
                    updateDrivingImmersion(v,steer,&autoLeft,&autoRight,&neutralSince);
                else {autoLeft=false;autoRight=false;neutralSince=0;}
            }
        }else if(!menuOpen){
            autoLeft=false;autoRight=false;neutralSince=0;
        }

        if(!menuOpen){
            if(trafficEnabled && GET_GAME_TIMER()-trafficUpdateAt>3000){
                playerPos=GET_ENTITY_COORDS(player,true);
                updateAmbientTraffic(player,playerPos);
                trafficUpdateAt=GET_GAME_TIMER();
            }
        }

        if(menuOpen){
            blockMenuControls();
            stickY=GET_DISABLED_CONTROL_NORMAL(0,31);
            int maxSelected=page==0?1:(page==1?3:1);
            if(stickY < -0.60f){
                downLatch=false;
                if(!upLatch){selected--;if(selected<0)selected=maxSelected;upLatch=true;}
            }else if(stickY > 0.60f){
                upLatch=false;
                if(!downLatch){selected++;if(selected>maxSelected)selected=0;downLatch=true;}
            }else{upLatch=false;downLatch=false;}
            if(menuBackPressed()){
                if(page==0)menuOpen=false;else{page=0;selected=0;}
            }else if(menuSelectPressed()){
                if(page==0){page=selected==0?1:2;selected=0;}
                else if(page==2){
                    if(selected==0){trafficEnabled=!trafficEnabled;print(trafficEnabled?"NPC TRAFFIC ON":"NPC TRAFFIC OFF",1800);}
                    else{immersionEnabled=!immersionEnabled;autoLeft=false;autoRight=false;neutralSince=0;print(immersionEnabled?"STEERING INDICATORS ON":"STEERING INDICATORS OFF",1800);}
                }else{
                v=GET_VEHICLE_PED_IS_IN(player,false);
                if(v==0||!IS_PED_IN_ANY_VEHICLE(player,false)){
                    print("ENTER A VEHICLE FIRST",1800);
                }else if(selected==0){
                    left=!left;right=false;hazards=false;autoLeft=false;autoRight=false;applySignals(v,left,false);
                    print(left?"LEFT INDICATOR ON":"LEFT INDICATOR OFF",1800);
                }else if(selected==1){
                    right=!right;left=false;hazards=false;autoLeft=false;autoRight=false;applySignals(v,false,right);
                    print(right?"RIGHT INDICATOR ON":"RIGHT INDICATOR OFF",1800);
                }else if(selected==2){
                    hazards=!hazards;left=false;right=false;autoLeft=false;autoRight=false;applySignals(v,hazards,hazards);
                    print(hazards?"HAZARD LIGHTS ON":"HAZARD LIGHTS OFF",1800);
                }else{
                    left=false;right=false;hazards=false;autoLeft=false;autoRight=false;applySignals(v,false,false);
                    print("ALL SIGNALS OFF",1800);
                }
                }
            }
            if(menuOpen)drawMenu(page,selected,left,right,hazards,trafficEnabled,immersionEnabled);
        }
        WAIT(0);
    }
}
