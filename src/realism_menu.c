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
const char* rateText(float rate)
{
    const char* values[12]={"x0.25","x0.50","x0.75","x1.00","x1.25","x1.50","x1.75","x2.00","x2.25","x2.50","x2.75","x3.00"};
    int index=(int)(rate*4.0f+0.5f)-1;
    if(index<0)index=0;if(index>11)index=11;
    return values[index];
}
void drawMenu(int page,int selected,bool left,bool right,bool hazards,bool trafficEnabled,bool immersionEnabled,bool fuelEnabled,float consumptionRate,float refillRate)
{
    DRAW_RECT(vector2(0.165f,0.405f),Size(0.265f,0.365f),RGBA(10,12,17,240));
    DRAW_RECT(vector2(0.165f,0.235f),Size(0.265f,0.065f),RGBA(20,25,34,245));
    DRAW_RECT(vector2(0.165f,0.270f),Size(0.265f,0.004f),RGBA(75,155,255,255));
    if(page==0){
        drawLabel("REALISM MENU",0.065f,0.210f,0.36f,RGBA(255,255,255,255));
        drawLabel("SELECT A CATEGORY",0.065f,0.250f,0.17f,RGBA(165,180,200,255));
        const char* names[3]={"Signal Control","Realistic Driving","Fuel System"};
        int i;
        for(i=0;i<3;i++){
            float y=0.340f+(i*0.075f);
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
    }else if(page==2){
        drawLabel("REALISTIC DRIVING",0.065f,0.210f,0.32f,RGBA(255,255,255,255));
        const char* names[2]={"Atlanta Traffic","Steering indicators"};
        bool states[2]={trafficEnabled,immersionEnabled};
        int i;
        for(i=0;i<2;i++){
            float y=0.365f+(i*0.085f);
            if(i==selected)DRAW_RECT(vector2(0.165f,y+0.012f),Size(0.235f,0.060f),RGBA(45,105,175,220));
            drawLabel(names[i],0.075f,y,0.23f,i==selected?RGBA(255,255,255,255):RGBA(205,212,222,255));
            drawLabel(states[i]?"ON":"OFF",0.300f,y,0.18f,states[i]?RGBA(100,220,145,255):RGBA(170,175,185,255));
        }
        drawLabel("SQUARE: TOGGLE   O: BACK",0.065f,0.625f,0.17f,RGBA(155,165,180,255));
    }else{
        drawLabel("FUEL SYSTEM",0.065f,0.210f,0.36f,RGBA(255,255,255,255));
        const char* names[6]={"Fuel system","Consumption -","Consumption +","Refill speed -","Refill speed +","Refuel at station"};
        int i;
        for(i=0;i<6;i++){
            float y=0.300f+(i*0.052f);
            if(i==selected)DRAW_RECT(vector2(0.165f,y+0.010f),Size(0.235f,0.050f),RGBA(45,105,175,220));
            drawLabel(names[i],0.075f,y,0.205f,i==selected?RGBA(255,255,255,255):RGBA(205,212,222,255));
            if(i==0)drawLabel(fuelEnabled?"ON":"OFF",0.300f,y,0.18f,fuelEnabled?RGBA(100,220,145,255):RGBA(170,175,185,255));
            if(i==1||i==2)drawLabel(rateText(consumptionRate),0.300f,y,0.18f,RGBA(180,195,215,255));
            if(i==3||i==4)drawLabel(rateText(refillRate),0.300f,y,0.18f,RGBA(180,195,215,255));
        }
        drawLabel("PARK NEAR STATION, THEN SELECT REFUEL",0.065f,0.635f,0.14f,RGBA(155,165,180,255));
        drawLabel("SQUARE: SELECT   O: BACK",0.065f,0.665f,0.15f,RGBA(155,165,180,255));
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

/* Increase ambient vehicle generation every frame. The game still chooses
   vehicle models and routes, so this raises city traffic without forcing one
   specific car type or changing NPC driving speed. */
void updateAtlantaTraffic()
{
    SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(2.0f);
    SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(2.0f);
    SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(1.5f);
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

void drawFuelGauge(float fuel)
{
    char label[16]="FUEL  000%";
    int value=(int)fuel;if(value<0)value=0;if(value>100)value=100;
    label[6]=(char)(48+(value/100));label[7]=(char)(48+((value/10)%10));label[8]=(char)(48+(value%10));
    DRAW_RECT(vector2(0.875f,0.885f),Size(0.145f,0.052f),RGBA(8,12,18,190));
    drawLabel(label,0.815f,0.870f,0.23f,fuel>20.0f?RGBA(245,245,245,255):RGBA(255,105,90,255));
}
bool nearFuelStation(vector3 p)
{
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(-724.0f,-935.0f,19.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(-70.0f,-1761.0f,29.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(265.0f,-1261.0f,29.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(819.0f,-1028.0f,26.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(1208.0f,-1402.0f,35.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(1181.0f,-330.0f,69.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(620.0f,269.0f,103.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(2581.0f,362.0f,108.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(2005.0f,3774.0f,32.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(1687.0f,4929.0f,42.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(1701.0f,6416.0f,32.0f),true)<18.0f)return true;
    if(GET_DISTANCE_BETWEEN_COORDS(p,vector3(-2555.0f,2334.0f,33.0f),true)<18.0f)return true;
    return false;
}
Blip fuelBlips[12];
bool stationBlipsCreated=false;
void createFuelStationBlips(bool visible)
{
    if(!stationBlipsCreated)fuelBlips[0]=ADD_BLIP_FOR_COORD(vector3(-724.0f,-935.0f,19.0f));
    SET_BLIP_SPRITE(fuelBlips[0],361);SET_BLIP_COLOUR(fuelBlips[0],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[0],true);SET_BLIP_DISPLAY(fuelBlips[0],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[1]=ADD_BLIP_FOR_COORD(vector3(-70.0f,-1761.0f,29.0f));
    SET_BLIP_SPRITE(fuelBlips[1],361);SET_BLIP_COLOUR(fuelBlips[1],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[1],true);SET_BLIP_DISPLAY(fuelBlips[1],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[2]=ADD_BLIP_FOR_COORD(vector3(265.0f,-1261.0f,29.0f));
    SET_BLIP_SPRITE(fuelBlips[2],361);SET_BLIP_COLOUR(fuelBlips[2],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[2],true);SET_BLIP_DISPLAY(fuelBlips[2],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[3]=ADD_BLIP_FOR_COORD(vector3(819.0f,-1028.0f,26.0f));
    SET_BLIP_SPRITE(fuelBlips[3],361);SET_BLIP_COLOUR(fuelBlips[3],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[3],true);SET_BLIP_DISPLAY(fuelBlips[3],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[4]=ADD_BLIP_FOR_COORD(vector3(1208.0f,-1402.0f,35.0f));
    SET_BLIP_SPRITE(fuelBlips[4],361);SET_BLIP_COLOUR(fuelBlips[4],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[4],true);SET_BLIP_DISPLAY(fuelBlips[4],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[5]=ADD_BLIP_FOR_COORD(vector3(1181.0f,-330.0f,69.0f));
    SET_BLIP_SPRITE(fuelBlips[5],361);SET_BLIP_COLOUR(fuelBlips[5],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[5],true);SET_BLIP_DISPLAY(fuelBlips[5],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[6]=ADD_BLIP_FOR_COORD(vector3(620.0f,269.0f,103.0f));
    SET_BLIP_SPRITE(fuelBlips[6],361);SET_BLIP_COLOUR(fuelBlips[6],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[6],true);SET_BLIP_DISPLAY(fuelBlips[6],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[7]=ADD_BLIP_FOR_COORD(vector3(2581.0f,362.0f,108.0f));
    SET_BLIP_SPRITE(fuelBlips[7],361);SET_BLIP_COLOUR(fuelBlips[7],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[7],true);SET_BLIP_DISPLAY(fuelBlips[7],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[8]=ADD_BLIP_FOR_COORD(vector3(2005.0f,3774.0f,32.0f));
    SET_BLIP_SPRITE(fuelBlips[8],361);SET_BLIP_COLOUR(fuelBlips[8],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[8],true);SET_BLIP_DISPLAY(fuelBlips[8],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[9]=ADD_BLIP_FOR_COORD(vector3(1687.0f,4929.0f,42.0f));
    SET_BLIP_SPRITE(fuelBlips[9],361);SET_BLIP_COLOUR(fuelBlips[9],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[9],true);SET_BLIP_DISPLAY(fuelBlips[9],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[10]=ADD_BLIP_FOR_COORD(vector3(1701.0f,6416.0f,32.0f));
    SET_BLIP_SPRITE(fuelBlips[10],361);SET_BLIP_COLOUR(fuelBlips[10],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[10],true);SET_BLIP_DISPLAY(fuelBlips[10],visible?4:0);
    if(!stationBlipsCreated)fuelBlips[11]=ADD_BLIP_FOR_COORD(vector3(-2555.0f,2334.0f,33.0f));
    SET_BLIP_SPRITE(fuelBlips[11],361);SET_BLIP_COLOUR(fuelBlips[11],5);SET_BLIP_AS_SHORT_RANGE(fuelBlips[11],true);SET_BLIP_DISPLAY(fuelBlips[11],visible?4:0);
}void main()
{
    bool menuOpen=false,upLatch=false,downLatch=false;
    bool left=false,right=false,hazards=false;
    bool autoLeft=false,autoRight=false;
    bool trafficEnabled=true,immersionEnabled=true,fuelEnabled=false;
    int page=0,selected=0,neutralSince=0,lastFuelTick=0;
    float consumptionRate=1.0f,refillRate=1.0f,fuelLevel=100.0f;
    float stickY,steer;Vehicle v,fuelVehicle=0;Ped player;vector3 playerPos;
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

        /* Density natives are frame-based. Calling them every frame is
           required; a timer-based one-off call has no lasting effect. */
        if(trafficEnabled)updateAtlantaTraffic();
        if(fuelEnabled && player!=0 && IS_PED_IN_ANY_VEHICLE(player,false)){
            v=GET_VEHICLE_PED_IS_IN(player,false);
            if(v!=0){
                int now=GET_GAME_TIMER();
                if(v!=fuelVehicle){fuelVehicle=v;fuelLevel=100.0f;lastFuelTick=now;}
                if(lastFuelTick==0)lastFuelTick=now;
                if(now-lastFuelTick>=1000){
                    float elapsed=(float)(now-lastFuelTick)/1000.0f;
                    float speed=GET_ENTITY_SPEED(v);
                    float drain=(speed>1.0f?0.075f:0.012f)*consumptionRate*elapsed;
                    fuelLevel-=drain;if(fuelLevel<0.0f)fuelLevel=0.0f;
                    lastFuelTick=now;
                }
                drawFuelGauge(fuelLevel);
            }
        }else lastFuelTick=0;

        if(menuOpen){
            blockMenuControls();
            stickY=GET_DISABLED_CONTROL_NORMAL(0,31);
            int maxSelected=page==0?2:(page==1?3:(page==2?1:5));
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
                if(page==0){page=selected==0?1:(selected==1?2:3);selected=0;}
                else if(page==2){
                    if(selected==0){trafficEnabled=!trafficEnabled;print(trafficEnabled?"ATLANTA TRAFFIC ON":"ATLANTA TRAFFIC OFF",1800);}
                    else{immersionEnabled=!immersionEnabled;autoLeft=false;autoRight=false;neutralSince=0;print(immersionEnabled?"STEERING INDICATORS ON":"STEERING INDICATORS OFF",1800);}
                }else if(page==3){
                    if(selected==0){
                        fuelEnabled=!fuelEnabled;
                        if(!stationBlipsCreated){createFuelStationBlips(fuelEnabled);stationBlipsCreated=true;}else createFuelStationBlips(fuelEnabled);
                        print(fuelEnabled?"FUEL SYSTEM ON":"FUEL SYSTEM OFF",1800);
                    }else if(selected==1){consumptionRate-=0.25f;if(consumptionRate<0.25f)consumptionRate=0.25f;}
                    else if(selected==2){consumptionRate+=0.25f;if(consumptionRate>3.0f)consumptionRate=3.0f;}
                    else if(selected==3){refillRate-=0.25f;if(refillRate<0.25f)refillRate=0.25f;}
                    else if(selected==4){refillRate+=0.25f;if(refillRate>3.0f)refillRate=3.0f;}
                    else if(selected==5){
                        v=GET_VEHICLE_PED_IS_IN(player,false);
                        if(!fuelEnabled)print("TURN FUEL SYSTEM ON FIRST",1800);
                        else if(v==0||!IS_PED_IN_ANY_VEHICLE(player,false))print("ENTER A VEHICLE FIRST",1800);
                        else if(!nearFuelStation(GET_ENTITY_COORDS(v,true)))print("DRIVE TO A GAS STATION",1800);
                        else{fuelLevel+=refillRate*5.0f;if(fuelLevel>100.0f)fuelLevel=100.0f;print("REFUELING",1200);}
                    }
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
            if(menuOpen)drawMenu(page,selected,left,right,hazards,trafficEnabled,immersionEnabled,fuelEnabled,consumptionRate,refillRate);
        }
        WAIT(0);
    }
}
