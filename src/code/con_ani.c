// con_ani.c -- moves the animations of a contestant along with the script of the answer

#include "common.h"

int animation_stack;
int script_reading;
short ani_ptr;

/*
================
control_contestant

Carries out one frame of a contestant's script (a column of pos_script, neg_script or pass_script) and starts
the animations that it asks for. The last one read waits in animation_stack until the contestant is at rest.
Returns 1 when the script has ended or wants the answer to be shown, otherwise 0. The parameters result and
random_scripts aren't used.
================
*/
int control_contestant(int whose_turn, int result, short *ptr_script, int random_scripts)
{
    script_reading = read_script(ptr_script);
    if (script_reading >= 0) {
        printf("playing animation script_reading %d\n", script_reading);
        animation_stack = script_reading;
    }

    if (animation_stack >= 0) {
        // a contestant at rest begins at once, one who moves already finishes that movement first
        if (newcontestant[whose_turn].fact->animation == REST) {
            newcontestant[whose_turn].fact->animation = animation_stack;
            newcontestant[whose_turn].fact->clock = 0;
            animation_stack = -1;
        }

        if (newcontestant[whose_turn].fact->animation != REST) {
            if (newcontestant[whose_turn].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[whose_turn].fact->animation = animation_stack;
                animation_stack = -1;
            }
        }
    } else {
        if (newcontestant[whose_turn].fact->status_of_animation == ANI_COMPLETE) {
            newcontestant[whose_turn].fact->animation = REST;
        }
    }

    if (script_reading == -2) {
        return 1;
    } else {
        return 0;
    }
}
