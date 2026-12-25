// SCRIPT.c -- the scripts of a contestant who answers: which animation plays when, and what the contestant
// says

#include "common.h"

short *SCRIPT_Old_Start_Script = NULL;
int SCRIPT_Remaining_Delay;
short *SCRIPT_Current_Instruction;

/*
================
SCRIPT_ProcessDelay

Counts one frame of the script's delay. Returns 0 when it is over, otherwise 1. When the contestant's channel
is silent, nobody counts as talking any more.
================
*/
short SCRIPT_ProcessDelay(void)
{
    SCRIPT_Remaining_Delay--;
    if (SCRIPT_Remaining_Delay <= 0) {
        if (SS_IsChannelReady(3, 15)) {
            ANIM_Talking = -1;
        }
        SCRIPT_Remaining_Delay = 0;
        return 0;
    } else {
        if (SS_IsChannelReady(3, 15)) {
            ANIM_Talking = -1;
        }
        return 1;
    }
}

/*
================
read_script

Carries out the next instruction of a script. A script is one column of pos_script, neg_script or pass_script,
so its next instruction stands 6 numbers further on. Another script than the last one begins at its top.

Returns the number of an animation to play, -1 when there is none now (a delay, or something is said), and -2
at the end of the script or where the answer is to be shown.
================
*/
int read_script(short *PtrScript)
{
    char speech[32];
    short temp;

    if (SCRIPT_Old_Start_Script != PtrScript) {
        SCRIPT_Current_Instruction = PtrScript;
        SCRIPT_Old_Start_Script = PtrScript;
    }

    if (SCRIPT_ProcessDelay()) {
        return -1;
    }

    // below 128 it is the number of an animation
    if (*SCRIPT_Current_Instruction < 128) {
        temp = *SCRIPT_Current_Instruction;
        SCRIPT_Current_Instruction += 6;
        return temp;
    }

    // the answers that the contestant speaks: the name of the sound bank and a number
    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);

    switch (*SCRIPT_Current_Instruction) {
    case 128:
        ANIM_Talking = -1;
        printf("end\n");
        SCRIPT_Old_Start_Script = NULL;
        return -2;

    case 153:
        printf("SCRIPT-DELAY1\n");
        SCRIPT_Remaining_Delay = 35;
        SCRIPT_Current_Instruction += 6;
        return -1;

    case 148:
        printf("SCRIPT-DELAY2\n");
        SCRIPT_Remaining_Delay = 30;
        SCRIPT_Current_Instruction += 6;
        return -1;

    case 137:
        printf("SCRIPT-DELAY3\n");
        SCRIPT_Remaining_Delay = 19;
        SCRIPT_Current_Instruction += 6;
        return -1;

    case 1290:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-PASS\n");
        strcat(speech, "_4");
        break;

    case 1300:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-PASS2\n");
        strcat(speech, "_4");
        break;

    case 1310:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-MMM\n");
        strcat(speech, "_7");
        break;

    case 1320:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-MMM2\n");
        strcat(speech, "_9");
        break;

    case 1330:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-UNSURE\n");
        strcat(speech, "_3");
        break;

    case 1340:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-UNSURE2\n");
        strcat(speech, "_2");
        break;

    case 1350:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-YES\n");
        strcat(speech, "_6");
        break;

    case 1360:
        ANIM_Talking = whose_turn;
        printf("SCRIPT-NO\n");
        strcat(speech, "_5");
        break;

    case 1370:
        printf("Show answer\n");
        SCRIPT_Current_Instruction += 6;
        return -2;

    case 1380:
        printf("VOICE_PASS\n");
        SCRIPT_Current_Instruction += 6;
        return -2;
    }

    SS_PlaySoundFX(speech, 3);
    SCRIPT_Current_Instruction += 6;
    return -1;
}
