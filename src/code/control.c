// control.c -- reads the two joypads, and the data of the debug menu

#include "common.h"

float SS_debug_amb[3] = { 0.0f };
float SS_debug_light[9] = { 0.0f };
int SS_debug_selected = 0;
int SS_debug_target = 4;
int SS_debug_menu = 0;
int debug_temp = 0;
short CONTROL_No_Pad;
NUPAD *TempPad;

/*
================
CONTROL_ProcessInputs

Reads both pads, once per frame. When something is pressed on the second one, pad0 points to it until the next
frame, so that either pad controls the game. CONTROL_No_Pad says from FE_ACTIVISION on that the first pad is
missing. The camera and the object aren't used.
================
*/
void CONTROL_ProcessInputs(SS_CAMERA_TYPE *ss_camera, SS_OBJECT_TYPE *ss_object)
{
    if (pad0 == pad1) {
        pad0 = TempPad;
    }

    NuPs2ReadPad(pad0);
    NuPs2ReadPad(pad1);

    if (!pad0->valid && SS_game_state >= FE_ACTIVISION) {
        CONTROL_No_Pad = 1;
    } else {
        CONTROL_No_Pad = 0;
    }

    if (pad1->paddata_db && pad0->valid) {
        TempPad = pad0;
        pad0 = pad1;
        printf("pad1 input!\n");
    }
}
