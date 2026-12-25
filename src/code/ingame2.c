// ingame2.c -- parts of the show that ingame.c calls: the buttons for a vote, the end of a game and the
// camera of the walk of shame

#define INGAME2_C    // for globals.h: this file had begin_fade and Playing_Mpeg as int
#include "common.h"

// The camera's places, as in ingame.c, which has two more
enum {
    ORIGINAL = 0,
    SKY = 1,
    BEHIND_ANNE = 2,
    PLAYER1 = 3,
    PLAYER2 = 4,
    PLAYER3 = 5,
    PLAYER4 = 6,
    PLAYER5 = 7,
    PLAYER6 = 8,
    PLAYER7 = 9,
    PANNING_END = 10,
    MIDDLE_POS = 11,
    FACE_ALL = 12,
    POD1 = 13,
    POD2 = 14,
    POD3 = 15,
    POD4 = 16,
    POD5 = 17,
    POD6 = 18,
    POD7 = 19,
    PLAYER1_INGAME = 20,
    PLAYER2_INGAME = 21,
    PLAYER3_INGAME = 22,
    PLAYER4_INGAME = 23,
    PLAYER5_INGAME = 24,
    PLAYER6_INGAME = 25,
    PLAYER7_INGAME = 26,
    PANNING = 27,
    PANNING_START = 28,
    ZOOM_OUT_LEFT = 29,
    ZOOM_OUT_RIGHT = 30,
    PLAYER1_FULL = 31,
    PLAYER2_FULL = 32,
    PLAYER3_FULL = 33,
    PLAYER4_FULL = 34,
    PLAYER5_FULL = 35,
    PLAYER6_FULL = 36,
    PLAYER7_FULL = 37,
    PLAYER1_COMPUTER = 38,
    PLAYER2_COMPUTER = 39,
    PLAYER3_COMPUTER = 40,
    PLAYER4_COMPUTER = 41,
    PLAYER5_COMPUTER = 42,
    PLAYER6_COMPUTER = 43,
    PLAYER7_COMPUTER = 44,
    PANNING_ONE = 45,
    PANNING_TWO = 46,
    PANNING_THREE = 47,
    WOS_PAN_LEFT_ONE = 48,
    WOS_PAN_LEFT_TWO = 49,
    WOS_PAN_RIGHT_ONE = 50,
    WOS_PAN_RIGHT_TWO = 51,
    PANNING_POS1 = 52,
    PANNING_POS2 = 53,
    PANNING_POS3 = 54,
    PANNING_POS4 = 55,
    TIME_TO_VOTE_OFF_1 = 56,
    TIME_TO_VOTE_OFF_2 = 57,
    TIME_TO_VOTE_OFF_3 = 58
};

char speech[100];

/*
================
get_user_input

Draws a bar with a button of the pad and a name for each contestant who can be voted for. votables holds their
numbers, up to 6. The bars come in from the side with voting_x_offset. Despite its name it reads no input: the
caller does.
================
*/
void get_user_input(int *votables, int no_of_votables)
{
    if (no_of_votables == 1) {
        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 880, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 928, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 928, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[0]].fact->name, 16, (voting_x_offset + 475) * 16, 928, 0x80808080,
                LEFT_JUSTIFY);
    }

    if (no_of_votables == 2) {
        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 880, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 928, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 928, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[0]].fact->name, 16, (voting_x_offset + 475) * 16, 928, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1264, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1312, 352, 176, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1312, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[1]].fact->name, 16, (voting_x_offset + 475) * 16, 1312, 0x80808080,
                LEFT_JUSTIFY);
    }

    if (no_of_votables == 3) {
        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 880, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 928, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 928, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[0]].fact->name, 16, (voting_x_offset + 475) * 16, 928, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1264, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1312, 352, 176, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1312, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[1]].fact->name, 16, (voting_x_offset + 475) * 16, 1312, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1648, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1696, 352, 176, 0.25f, 0.0f, 0.5f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1696, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[2]].fact->name, 16, (voting_x_offset + 475) * 16, 1696, 0x80808080,
                LEFT_JUSTIFY);
    }

    if (no_of_votables == 4) {
        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 880, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 928, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 928, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[0]].fact->name, 16, (voting_x_offset + 475) * 16, 928, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1264, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1312, 352, 176, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1312, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[1]].fact->name, 16, (voting_x_offset + 475) * 16, 1312, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1648, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1696, 352, 176, 0.25f, 0.0f, 0.5f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1696, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[2]].fact->name, 16, (voting_x_offset + 475) * 16, 1696, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 2032, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 2080, 352, 176, 0.0f, 0.0f, 0.25f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 2080, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[3]].fact->name, 16, (voting_x_offset + 475) * 16, 2080, 0x80808080,
                LEFT_JUSTIFY);
    }

    if (no_of_votables == 5) {
        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 880, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 928, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 928, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[0]].fact->name, 16, (voting_x_offset + 475) * 16, 928, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1264, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1312, 352, 176, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1312, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[1]].fact->name, 16, (voting_x_offset + 475) * 16, 1312, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1648, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1696, 352, 176, 0.25f, 0.0f, 0.5f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1696, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[2]].fact->name, 16, (voting_x_offset + 475) * 16, 1696, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 2032, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 2080, 352, 176, 0.0f, 0.0f, 0.25f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 2080, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[3]].fact->name, 16, (voting_x_offset + 475) * 16, 2080, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 2416, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 2448, 416, 208, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[35]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 2464, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[4]].fact->name, 16, (voting_x_offset + 475) * 16, 2464, 0x80808080,
                LEFT_JUSTIFY);
    }

    if (no_of_votables == 6) {
        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 880, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 928, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 928, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[0]].fact->name, 16, (voting_x_offset + 475) * 16, 928, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1264, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1312, 352, 176, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1312, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[1]].fact->name, 16, (voting_x_offset + 475) * 16, 1312, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 1648, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 1696, 352, 176, 0.25f, 0.0f, 0.5f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 1696, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[2]].fact->name, 16, (voting_x_offset + 475) * 16, 1696, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 2032, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 2080, 352, 176, 0.0f, 0.0f, 0.25f, 1.0f, 0x80808080,
                toms_material[34]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 2080, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[3]].fact->name, 16, (voting_x_offset + 475) * 16, 2080, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 2416, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 2448, 416, 208, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                toms_material[35]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 2464, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[4]].fact->name, 16, (voting_x_offset + 475) * 16, 2464, 0x80808080,
                LEFT_JUSTIFY);

        SS_NuRndrRect2di((voting_x_offset + 390) * 16, 2800, 4096, 512, 0x80808080, toms_material[37]);

        SS_NuRndrRectUV2di((voting_x_offset + 400) * 16, 2832, 416, 208, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                toms_material[35]);

        FONT_WriteStringFlash("for", 16, (voting_x_offset + 440) * 16, 2848, 0x80808080, LEFT_JUSTIFY);
        FONT_WriteStringFlash(newcontestant[votables[5]].fact->name, 16, (voting_x_offset + 475) * 16, 2848, 0x80808080,
                LEFT_JUSTIFY);
    }
}

/*
================
player_wins_sequence

The end of the show, one frame of it: Anne names the winner, who takes the total, and the loser, who leaves
with nothing, and the winner speaks. INGAME_speech_control.WIN_SEQUENCE counts the steps, each of which waits
until the speech of the last one is over. Then the game returns to the front end or, after the last round of a
tournament, goes on to COMPLETED_GAME.

BUG: a store of begin_fade in this function also reaches the variable behind it, draw_anne, which becomes 0,
and one of Playing_Mpeg clears Sound_Paused.
================
*/
void player_wins_sequence(int winning_player, int losing_player, SS_CAMERA_TYPE *ss_camera)
{
    ideal_total_y_offset = 0;
    SS_NuRndrRect2di(1376, total_y_offset + 2880, 8192, 512, 0x80808080, toms_material[43]);
    FONT_WriteStringNumberFlash("£", total_banked, 18, 5120, total_y_offset + 2976, 0x8080807F, CENTRE);

    // the camera draws back until all are in the picture, with the last jingle
    if (INGAME_speech_control.WIN_SEQUENCE == 0) {
        if (SS_IsChannelReady(1, 4)) {
            whose_turn = winning_player;
            SS_PlayStream("STING_END", 1);
            INGAME_speech_control.WIN_SEQUENCE = 1;
            tph_camera_steps = 35;
            tph_camera_steps_total = 34;
            tph_camera_now = ideal_camera_position;

            tph_camera_dest = camera_position[FACE_ALL];

            fade_speed = 4;
        }
    }

    // Anne: the winner's name ...
    if (INGAME_speech_control.WIN_SEQUENCE == 1) {
        if (SS_IsChannelReady(1, 4)) {
            ANIM_Talking = -1;
            whose_turn = winning_player;
            tph_camera_steps = 35;
            tph_camera_steps_total = 34;
            tph_camera_now = ideal_camera_position;

            tph_camera_dest = camera_position[whose_turn + PLAYER1_FULL];
            strcpy(speech, "LONGNAME_");
            strcat(speech, newcontestant[whose_turn].fact->sound_bank);
            printf("speech = %s\n", speech);
            SS_PlayStream(speech, 1);
            INGAME_speech_control.WIN_SEQUENCE = 2;
        }
    }

    // ... takes the money
    if (INGAME_speech_control.WIN_SEQUENCE == 2) {
        if (SS_IsChannelReady(1, 4)) {
            SS_PlayStream("ANNE_YOU_TAKE_MONEY", 1);
            INGAME_speech_control.WIN_SEQUENCE = 3;
            begin_fade = 1;
        }
    }

    // Anne: the loser's name, with the camera on the loser at once ...
    if (INGAME_speech_control.WIN_SEQUENCE == 3) {
        if (SS_IsChannelReady(1, 8)) {
            if (begin_fade == 1) {
                alpha_fade = 128;
                begin_fade = 0;
            }

            whose_turn = losing_player;
            ideal_alpha = 0;
            strcpy(speech, "LONGNAME_");
            strcat(speech, newcontestant[whose_turn].fact->sound_bank);
            printf("speech = %s\n", speech);
            SS_PlayStream(speech, 1);
            INGAME_speech_control.WIN_SEQUENCE = 4;
            ideal_camera_position = camera_position[whose_turn + PLAYER1_FULL];
            ss_camera->pos.x = ideal_camera_position.pos.x;
            ss_camera->pos.y = ideal_camera_position.pos.y;
            ss_camera->pos.z = ideal_camera_position.pos.z;
            ss_camera->rot.x = ideal_camera_position.rot.x;
            ss_camera->rot.y = ideal_camera_position.rot.y;
            ss_camera->rot.z = ideal_camera_position.rot.z;
        }
    }

    // ... leaves with nothing
    if (INGAME_speech_control.WIN_SEQUENCE == 4) {
        if (SS_IsChannelReady(1, 4)) {
            SS_PlayStream("ANNE_YOU_LEAVE_WITH_NOTHING", 1);
            INGAME_speech_control.WIN_SEQUENCE = 5;

            begin_fade = 1;
        }
    }

    // the winner speaks
    if (INGAME_speech_control.WIN_SEQUENCE == 5) {
        if (SS_IsChannelReady(1, 8)) {
            if (begin_fade == 1) {
                alpha_fade = 128;
                begin_fade = 0;
            }
            whose_turn = winning_player;
            ANIM_Talking = winning_player;
            ideal_alpha = 0;

            strcpy(speech, newcontestant[winning_player].fact->sound_bank);
            strcat(speech, "_WINNER");
            SS_PlayStream(speech, 1);
            ideal_camera_position = camera_position[whose_turn + PLAYER1_FULL];
            ss_camera->pos.x = ideal_camera_position.pos.x;
            ss_camera->pos.y = ideal_camera_position.pos.y;
            ss_camera->pos.z = ideal_camera_position.pos.z;
            ss_camera->rot.x = ideal_camera_position.rot.x;
            ss_camera->rot.y = ideal_camera_position.rot.y;
            ss_camera->rot.z = ideal_camera_position.rot.z;
            INGAME_speech_control.WIN_SEQUENCE = 6;
            fade_speed = 2;
        }
    }

    // Fade out. When the screen is black, a human winner sees the closing film, and the game goes back to the front
    // end. A tournament goes on with its next round, and after the last one the game is completed
    if (INGAME_speech_control.WIN_SEQUENCE == 6) {
        if (SS_IsChannelReady(1, 8)) {
            ideal_alpha = 128;
            SS_StopChannel(0);
            SS_StopChannel(1);
            SS_StopChannel(2);

            if (game_mode == TOURNAMENT && status_of_fade == 1) {
                if (start_championship_round >= 3) {
                    Playing_Mpeg = 0;
                    SS_game_state = COMPLETED_GAME;
                } else if (newcontestant[winning_player].fact->player_type == 1 && status_of_fade == 1) {
                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    SS_StopChannel(3);
                    SS_StopChannel(4);
                    SS_PlayMPEG("MPEG\\PAL\\640_512\\OUTRO.PSS");
                    SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;
                    winner = newcontestant[winning_player].index;
                    curr_round = start_championship_round + 1;
                    alpha_fade = 128;
                } else if (status_of_fade == 1) {
                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    SS_StopChannel(3);
                    SS_StopChannel(4);
                    SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;
                    alpha_fade = 128;
                    game_mode = SINGLE_PLAYER;
                }
            } else if (status_of_fade == 1) {
                if (newcontestant[winning_player].fact->player_type == 1 && status_of_fade == 1) {
                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    SS_StopChannel(3);
                    SS_StopChannel(4);
                    SS_PlayMPEG("MPEG\\PAL\\640_512\\OUTRO.PSS");
                    show_credits = 1;
                } else if (status_of_fade == 1) {
                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    SS_StopChannel(3);
                    SS_StopChannel(4);
                    show_credits = 0;
                }
                INGAME_speech_control.WIN_SEQUENCE = 7;
                SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;

                alpha_fade = 128;
            }
        }
    }

    game_clock = -1;
}

/*
================
get_camera_speed

Sets the camera's target and its number of steps for the walk of shame: the place beside the podium of
voted_off_weakest_link, and a time that fits the length of the walk that the contestant's animation shows. The
contestants 0 to 3 leave to the right, 4 to 6 to the left.
================
*/
void get_camera_speed(void)
{
    if (voted_off_weakest_link == 0) {
        tph_camera_dest = camera_position[POD1];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 136;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 144;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 282;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 221;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 168;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 178;
        }
    }

    if (voted_off_weakest_link == 1) {
        tph_camera_dest = camera_position[POD2];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 144;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 146;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 292;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 211;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 175;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 182;
        }
    }

    if (voted_off_weakest_link == 2) {
        tph_camera_dest = camera_position[POD3];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 127;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 141;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 290;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 207;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 171;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 172;
        }
    }

    if (voted_off_weakest_link == 3) {
        tph_camera_dest = camera_position[POD4];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 142;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_RIGHT) {
            tph_camera_steps = 153;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 299;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_RIGHT) {
            tph_camera_steps = 219;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 177;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_RIGHT) {
            tph_camera_steps = 185;
        }
    }

    if (voted_off_weakest_link == 4) {
        tph_camera_dest = camera_position[POD5];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_LEFT) {
            tph_camera_steps = 128;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_LEFT) {
            tph_camera_steps = 140;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_LEFT) {
            tph_camera_steps = 221;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_LEFT) {
            tph_camera_steps = 204;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_LEFT) {
            tph_camera_steps = 176;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_LEFT) {
            tph_camera_steps = 174;
        }
    }

    if (voted_off_weakest_link == 5) {
        tph_camera_dest = camera_position[POD6];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_LEFT) {
            tph_camera_steps = 139;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_LEFT) {
            tph_camera_steps = 139;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_LEFT) {
            tph_camera_steps = 222;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_LEFT) {
            tph_camera_steps = 205;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_LEFT) {
            tph_camera_steps = 179;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_LEFT) {
            tph_camera_steps = 175;
        }
    }

    if (voted_off_weakest_link == 6) {
        tph_camera_dest = camera_position[POD7];

        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_STOMP_LEFT) {
            tph_camera_steps = 134;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_STOMP_LEFT) {
            tph_camera_steps = 130;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_DEJECTED_LEFT) {
            tph_camera_steps = 217;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_DEJECTED_LEFT) {
            tph_camera_steps = 202;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == MALE_WALK_HAPPY_LEFT) {
            tph_camera_steps = 173;
        }
        if (newcontestant[voted_off_weakest_link].fact->animation == FEMALE_WALK_HAPPY_LEFT) {
            tph_camera_steps = 172;
        }
    }
}
