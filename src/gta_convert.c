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
void drawStatus(const char* label,bool on,float y)
{
    drawLabel(label,0.075f,y,0.28f,RGBA(230,235,245,255));
    drawLabel(on?"ON":"OFF",0.300f,y,0.22f,on?RGBA(100,220,145,255):RGBA(170,175,185,255));
}
void drawMenu(int selected,bool left,bool right,bool hazards)
{
    DRAW_RECT(vector2(0.165f,0.405f),Size(0.265f,0.365f),RGBA(10,12,17,240));
    DRAW_RECT(vector2(0.165f,0.235f),Size(0.265f,0.065f),RGBA(20,25,34,245));
    DRAW_RECT(vector2(0.165f,0.270f),Size(0.265f,0.004f),RGBA(75,155,255,255));
    drawLabel("SIGNAL CONTROL",0.065f,0.210f,0.36f,RGBA(255,255,255,255));
    drawLabel("VEHICLE INDICATORS  |  STORY MODE",0.065f,0.250f,0.17f,RGBA(165,180,200,255));
    const char* names[4]={"Left indicator","Right indicator","Hazard lights","All signals OFF"};
    bool states[3]={left,right,hazards};
    int i;
    for(i=0;i<4;i++){
        float y=0.340f+(i*0.065f);
        if(i==selected)DRAW_RECT(vector2(0.165f,y+0.012f),Size(0.235f,0.052f),RGBA(45,105,175,220));
        drawLabel(names[i],0.075f,y,0.25f,i==selected?RGBA(255,255,255,255):RGBA(205,212,222,255));
        if(i<3)drawLabel(states[i]?"ON":"OFF",0.300f,y,0.18f,states[i]?RGBA(100,220,145,255):RGBA(170,175,185,255));
    }
    drawLabel("LEFT STICK: MOVE   SQUARE: SELECT",0.065f,0.625f,0.17f,RGBA(155,165,180,255));
    drawLabel("O: CLOSE",0.065f,0.665f,0.17f,RGBA(155,165,180,255));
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
void main()
{
    bool menuOpen=false,upLatch=false,downLatch=false;
    bool left=false,right=false,hazards=false;
    int selected=0;float stickY;Vehicle v;
    print("SIGNAL CONTROL LOADED",4000);WAIT(1000);
    while(true)
    {
        /* Open only when L1 (weapon wheel) and R3 (look behind) are pressed together. */
        if(!menuOpen && ((IS_CONTROL_PRESSED(0,37) && IS_CONTROL_JUST_PRESSED(0,26)) ||
                         (IS_CONTROL_PRESSED(0,26) && IS_CONTROL_JUST_PRESSED(0,37)))){
            menuOpen=true;selected=0;upLatch=false;downLatch=false;
        }
        if(menuOpen){
            blockMenuControls();
            stickY=GET_DISABLED_CONTROL_NORMAL(0,31);
            if(stickY < -0.60f){
                downLatch=false;
                if(!upLatch){selected--;if(selected<0)selected=3;upLatch=true;}
            }else if(stickY > 0.60f){
                upLatch=false;
                if(!downLatch){selected++;if(selected>3)selected=0;downLatch=true;}
            }else{upLatch=false;downLatch=false;}
            if(menuBackPressed())menuOpen=false;
            else if(menuSelectPressed()){
                v=GET_VEHICLE_PED_IS_IN(GET_PLAYER_PED(PLAYER_ID()),false);
                if(v==0||!IS_PED_IN_ANY_VEHICLE(GET_PLAYER_PED(PLAYER_ID()),false)){
                    print("ENTER A VEHICLE FIRST",1800);
                }else if(selected==0){
                    left=!left;right=false;hazards=false;applySignals(v,left,false);
                    print(left?"LEFT INDICATOR ON":"LEFT INDICATOR OFF",1800);
                }else if(selected==1){
                    right=!right;left=false;hazards=false;applySignals(v,false,right);
                    print(right?"RIGHT INDICATOR ON":"RIGHT INDICATOR OFF",1800);
                }else if(selected==2){
                    hazards=!hazards;left=false;right=false;applySignals(v,hazards,hazards);
                    print(hazards?"HAZARD LIGHTS ON":"HAZARD LIGHTS OFF",1800);
                }else{
                    left=false;right=false;hazards=false;applySignals(v,false,false);
                    print("ALL SIGNALS OFF",1800);
                }
            }
            if(menuOpen)drawMenu(selected,left,right,hazards);
        }
        WAIT(0);
    }
}
