// ingame.c -- the show itself, from the introduction of the contestants to the winner
// The code calls the host Anne, as in the English game. The texts stand in game_text; the comments repeat them

#include "common.h"

int current_bank_height = 0;
int total_banked = 0;
short h2h_pressed = 10;
int strongest_link_vote = -1;
int strongest_link_old_vote = -1;
short SI_WALK_FADE = 0;
short round_intro = 0;
short h2h_speech = 0;
short abuse_countdown = 60;
short track_playing = 0;
short anne_topic_speech = 0;
short character_speech = 0;
short bank_speech = 0;
short jb_vote_intro = 0;
short JB_Pre_SHOW_STATS = 1;
short human_speech_delay = 300;
short human_confidence = 100;
short someone_banked = 0;
short number_of_contestants_to_abuse = 0;
short old_votee = 0;
short person_voted_was_strongest = 0;
short temp_sting = 0;
int SI_temp = 0;
short sudden_death_rules = 0;
short sudden_death_anne_speech = 0;
short Playing_Mpeg = 0;
short Sound_Paused = 0;
int game_clock = -1;
int whose_turn = 0;
short begin_fade = 0;
short draw_anne = 1;
int character_speech_clock = 0;
int human_contestant_confidence = 0;
int ans_delay = 0;
int letter_delay = 0;
int letter_no = 2;
int question_count = 0;
int player_no = 0;
int round_no_head = 0;
int draw_banks_clock = 1;
int valid_button_press = 0;
int bank_flash = 0;

// how the camera follows its ideal place: at its usual speed, or as slowly as speed_of_camera says
enum {
    NORMAL = 0,
    SLOW = 1
};

int nq_y_offset = 100;
int nq_ideal_y_offset = 0;
int ans_x_offset = 4800;
int ans_x_offset_comp = 4800;
int ans_ideal_x_offset = 0;
int ans_ideal_x_offset_comp = 3840;
int ideal_show_answers_for_AI = 0;
int show_answers_for_AI = 3840;
int ans_x_offset_delay = 0;
int voting_name_y_offset = 50;
int voting_x_offset = 300;
int who_starts_x_offset = 300;
int answer_hh_x_offset = 400;
int bank_x_offset = 2400;
int hh_name_x_offset = 3200;
int hh_icons_x_offset = 8000;
int clock_x_offset = 2400;
int total_y_offset = 2400;
int alpha = 0;

// the camera's places in camera_position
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
    TIME_TO_VOTE_OFF_3 = 58,
    SUDDEN_DEATH_LEFT = 59,
    SUDDEN_DEATH_RIGHT = 60
};

SS_CAMERA_TYPE camera_position[62] = {
    { { 50.0f, 20.0f, -39.0f }, { 2620.0f, -8650.0f, 0.0f }, NULL, 0 },              // ORIGINAL
    { { 50.0f, 48.0f, -44.0f }, { 6360.0f, -8650.0f, 0.0f }, NULL, 0 },              // SKY
    { { 0.0f, 12.0f, -20.0f }, { 2220.0f, -674.0f, 0.0f }, NULL, 0 },                // BEHIND_ANNE
    { { -13.2188f, 13.75f, -6.07813f }, { 1806.0f, -14418.0f, 0.0f }, NULL, 0 },     // PLAYER1
    { { -14.5156f, 13.75f, 2.125f }, { 1693.0f, -8017.99f, 0.0f }, NULL, 0 },        // PLAYER2
    { { -9.21875f, 13.75f, 9.48437f }, { 1502.0f, -3711.0f, 0.0f }, NULL, 0 },       // PLAYER3
    { { -0.895079f, 13.75f, 12.9025f }, { 1742.0f, 525.108f, 0.0f }, NULL, 0 },      // PLAYER4
    { { 8.75f, 13.75f, 9.84375f }, { 1506.0f, 4270.0f, 0.0f }, NULL, 0 },            // PLAYER5
    { { 12.3281f, 13.75f, 3.75f }, { 1457.0f, 10311.0f, 0.0f }, NULL, 0 },           // PLAYER6
    { { 12.1094f, 13.75f, -4.6875f }, { 1362.0f, 15326.0f, 0.0f }, NULL, 0 },        // PLAYER7
    { { 38.5156f, 35.7505f, -22.5169f }, { 6224.39f, -9810.95f, 0.0f }, NULL, 0 },   // PANNING_END
    { { 0.0f, 28.7023f, -42.3432f }, { 5081.58f, 0.0f, 0.0f }, NULL, 0 },            // MIDDLE_POS
    { { 0.0f, 34.0f, -60.0f }, { 3395.0f, -120.0f, 0.0f }, NULL, 0 },                // FACE_ALL
    { { 13.786f, 13.0f, -20.921f }, { 2914.26f, -11404.1f, 0.0f }, NULL, 0 },        // POD1
    { { 0.7545f, 13.0f, -23.0882f }, { 2915.32f, -8860.68f, 0.0f }, NULL, 0 },       // POD2
    { { -14.0f, 13.0f, -18.9807f }, { 2942.22f, 1106.56f, 0.0f }, NULL, 0 },         // POD3
    { { -22.1774f, 13.0f, -10.7018f }, { 2929.64f, 5340.5f, 0.0f }, NULL, 0 },       // POD4
    { { 10.7007f, 13.0f, -21.0734f }, { 2805.27f, -593.365f, 0.0f }, NULL, 0 },      // POD5
    { { -3.52178f, 13.0f, -23.5377f }, { 2739.34f, 5555.0f, 0.0f }, NULL, 0 },       // POD6
    { { -13.8669f, 13.0f, -17.5135f }, { 3029.89f, 10349.2f, 0.0f }, NULL, 0 },      // POD7
    { { -12.0694f, 14.5f, -6.30004f }, { 1061.0f, -13812.0f, 0.0f }, NULL, 0 },      // PLAYER1_INGAME
    { { -13.8282f, 14.5f, 2.18626f }, { 969.345f, -8325.99f, 0.0f }, NULL, 0 },      // PLAYER2_INGAME
    { { -8.9382f, 14.5f, 10.0886f }, { 1201.55f, -3634.17f, 0.0f }, NULL, 0 },       // PLAYER3_INGAME
    { { -0.00192314f, 14.5f, 12.002f }, { 1027.94f, 423.703f, 0.0f }, NULL, 0 },     // PLAYER4_INGAME
    { { 8.45322f, 14.5f, 9.96678f }, { 1211.16f, 5289.83f, 0.0f }, NULL, 0 },        // PLAYER5_INGAME
    { { 13.1406f, 14.5f, 2.84375f }, { 1216.0f, 10019.0f, 0.0f }, NULL, 0 },         // PLAYER6_INGAME
    { { 13.0f, 14.5f, -5.00001f }, { 1289.0f, 15973.0f, 0.0f }, NULL, 0 },           // PLAYER7_INGAME
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL, 0 },                         // PANNING
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL, 0 },                         // PANNING_START
    { { 27.0994f, 28.9242f, -33.2959f }, { 4300.0f, -8179.52f, 0.0f }, NULL, 0 },    // ZOOM_OUT_LEFT
    { { -23.3225f, 28.9242f, -31.4834f }, { 4495.48f, 7221.48f, 0.0f }, NULL, 0 },   // ZOOM_OUT_RIGHT
    { { -15.3906f, 13.75f, -5.71875f }, { 1694.0f, -14418.0f, 0.0f }, NULL, 0 },     // PLAYER1_FULL
    { { -15.375f, 13.75f, 3.57812f }, { 1639.0f, -8173.99f, 0.0f }, NULL, 0 },       // PLAYER2_FULL
    { { -10.0156f, 13.75f, 11.0625f }, { 1266.0f, -3571.0f, 0.0f }, NULL, 0 },       // PLAYER3_FULL
    { { -0.895079f, 13.75f, 14.9025f }, { 1523.0f, 525.108f, 0.0f }, NULL, 0 },      // PLAYER4_FULL
    { { 9.39062f, 13.75f, 12.0938f }, { 1405.0f, 4270.0f, 0.0f }, NULL, 0 },         // PLAYER5_FULL
    { { 14.1406f, 13.75f, 5.10938f }, { 1263.0f, 10311.0f, 0.0f }, NULL, 0 },        // PLAYER6_FULL
    { { 14.3594f, 13.75f, -4.84375f }, { 1209.0f, 14934.0f, 0.0f }, NULL, 0 },       // PLAYER7_FULL
    { { -13.7043f, 14.5f, -5.90535f }, { 1478.07f, -14714.4f, 0.0f }, NULL, 0 },     // PLAYER1_COMPUTER
    { { -13.302f, 14.5f, 2.42651f }, { 1183.92f, -9356.72f, 0.0f }, NULL, 0 },       // PLAYER2_COMPUTER
    { { -12.1718f, 14.5f, 8.88748f }, { 1228.23f, -1622.98f, 0.0f }, NULL, 0 },      // PLAYER3_COMPUTER
    { { -1.09773f, 14.5f, 13.6161f }, { 1230.65f, 506.284f, 0.0f }, NULL, 0 },       // PLAYER4_COMPUTER
    { { 6.67198f, 14.5f, 11.5446f }, { 1214.17f, 5903.8f, 0.0f }, NULL, 0 },         // PLAYER5_COMPUTER
    { { 12.7181f, 14.5f, 3.42229f }, { 972.93f, 9650.98f, 0.0f }, NULL, 0 },         // PLAYER6_COMPUTER
    { { 13.0742f, 14.5f, -3.35548f }, { 1194.8f, 15758.2f, 0.0f }, NULL, 0 },        // PLAYER7_COMPUTER
    { { 26.4441f, 10.0474f, -46.6325f }, { 73.3823f, -5124.77f, 0.0f }, NULL, 0 },   // PANNING_ONE
    { { -23.8666f, 9.81307f, -49.4383f }, { -79.5188f, 3901.61f, 0.0f }, NULL, 0 },  // PANNING_TWO
    { { 31.4819f, 30.4252f, -33.8444f }, { 5331.9f, -7839.49f, 0.0f }, NULL, 0 },    // PANNING_THREE
    { { -16.1563f, 13.7714f, -12.7969f }, { 1139.19f, -6254.13f, 0.0f }, NULL, 0 },  // WOS_PAN_LEFT_ONE
    { { -16.1563f, 13.7714f, -12.7969f }, { 782.187f, 10619.9f, 0.0f }, NULL, 0 },   // WOS_PAN_LEFT_TWO
    { { 16.1563f, 13.7714f, -12.7969f }, { 1062.19f, 5938.87f, 0.0f }, NULL, 0 },    // WOS_PAN_RIGHT_ONE
    { { 16.1563f, 13.7714f, -12.7969f }, { 781.187f, -10918.1f, 0.0f }, NULL, 0 },   // WOS_PAN_RIGHT_TWO
    { { -40.3907f, 8.42764f, -36.0313f }, { 86.187f, 6230.89f, 0.0f }, NULL, 0 },    // PANNING_POS1
    { { 27.0156f, 13.1933f, -46.8281f }, { 526.187f, -4984.11f, 0.0f }, NULL, 0 },   // PANNING_POS2
    { { -26.125f, 30.2089f, -44.9375f }, { 4224.19f, 4703.89f, 0.0f }, NULL, 0 },    // PANNING_POS3
    { { 28.9063f, 30.2089f, -38.625f }, { 4224.19f, -6550.11f, 0.0f }, NULL, 0 },    // PANNING_POS4
    { { 8.34375f, 6.5824f, -45.5398f }, { -838.727f, -2045.6f, 0.0f }, NULL, 0 },    // TIME_TO_VOTE_OFF_1
    { { -12.4844f, 7.14063f, -45.6719f }, { -212.655f, 2358.02f, 0.0f }, NULL, 0 },  // TIME_TO_VOTE_OFF_2
    { { 0.75f, 39.4886f, -51.571f }, { 6136.27f, -491.598f, 0.0f }, NULL, 0 },       // TIME_TO_VOTE_OFF_3
    { { -17.6669f, 6.24914f, -45.8308f }, { -448.278f, 2165.18f, 0.0f }, NULL, 0 },  // SUDDEN_DEATH_LEFT
    { { 17.4581f, 6.24914f, -45.8308f }, { -448.278f, -1994.82f, 0.0f }, NULL, 0 }   // SUDDEN_DEATH_RIGHT
};

int store_SS_game_state;
struct speech_control_struct INGAME_speech_control;
NUVEC target_pos2;
short question_cheat;
short long_speech_start_of_round;
short temp_delay;
short game_start;
short playing_abuse_mpeg;
short player1_num_could_get;
short player2_num_could_get;
short status_of_fade;
short demo_flash;
short correct_timer_for_target_reached;
short pan_camera;
short next_round;
short time_over_timer;
short display_wrong;
short display_correct;
short display_pass;
short sudden_death_count;
short voting_bar_timer;
short confirm;
short AI_answered;
short show_credits;
int target_reached_display;
int whose_turn2;
int state_next;
short exit_of_demo;
short set_camera;
short scroll_once;
short quick_start;
short time_of_sting;
short human_left;
short exit_the_game;
short begin_animation;
short start_of_pan;
short people_left;
short slow_pan;
int random_pan_b4vote;
SS_CAMERA_TYPE ideal_camera_position;
int tph_camera_steps;
int tph_camera_steps_total;
SS_CAMERA_TYPE tph_camera_now;
SS_CAMERA_TYPE tph_camera_dest;
int panning_clock;
int anne_responce;
int number_of_joint_weakest_links;
int joint_weakest_links[7];
int new_joint_weakest_links[7];
int voted_off_weakest_link;
int highest_votes;
int question_number;
int question_length;
int responses;
int response_id[5];
int answer_highlighted;
int game_minutes;
int game_seconds;
short bank_timer;
short display_bank;
int j;
int temp_height[6];
int ideal_height_bank[6];
int banked;
int player1[5];
int player2[5];
int num;
int no_time_limit;
int player1_correct;
int player2_correct;
int head_to_head_player1;
int head_to_head_player2;
int countdown1;
int countdown2;
int initial_height;
int initial_height2;
int camera_speed;
int speed_of_camera;
int variable_speed;
int random_scripts;
int random_passing;
int ideal_ans_x_offset_delay;
int voting_ideal_y_offset;
int voting_ideal_x_offset;
int who_starts_ideal_x_offset;
int answer_hh_ideal_x_offset;
int ideal_bank_x_offset;
int ideal_hh_name_x_offset;
int ideal_hh_icons_x_offset;
int ideal_clock_x_offset;
int ideal_total_y_offset;
int ideal_alpha;
int begin_alpha;
int counter;
int next_person;
int next_person_find;
int refresh_contestants_round;
int speech_delay;
int confidence;
int computer_ans;
int computer_answers;
int temp;
int temp2;
int temp_alphabet;
int start_first;
int abuse_complete;
int stats_delay;
int votee;
int how_many_votes;
int voted_for_weakest_link[7];
int pan_pos_x;
int pan_pos_y;
int pan_pos_z;
int pan_rot_x;
int pan_rot_y;
int pan_rot_z;
DWORD weakest_link_score;
DWORD strongest_link_score;
DWORD banked_most_score;
int round_number;
int pause_option;
char temp_answer[32];
char contestant_topic[24];

/*
================
increment_to_first_present_character_or_max

Moves *turn on to the first contestant from there who is still in the game. 7 means that there is none.
================
*/
void increment_to_first_present_character_or_max(int *turn)
{
    while (1) {
        if (*turn == 7) {
            break;
        }
        if (newcontestant[*turn].fact->player_type) {
            break;
        }
        (*turn)++;
    }
}

/*
================
INGAME_InGame

One frame of the show. The first half draws the studio, the contestants, the question, the answers and the
bars, moves the camera and deals with what can happen at any time: banking, the clock, the pause and a full
bank. Then a switch over SS_game_state carries out the part of the show that is on and says which one follows.
At the end come the demo mode, the chain of money, the clock and the fade over all of it.

Rounds 1 to 6 are the normal ones, round 7 is the head to head and round 8 its sudden death. newcontestant has
7 places; fact->player_type is 0 for a contestant who has left, 1 for a player and 2 for the computer.
Coordinates have 16 units for a point of the screen, 640 across; colours are 0xAABBGGRR, and 0x80 in each part
leaves a texture as it is.

The buttons in paddata_db, which has only what was pressed in this frame: 1 L2, 2 R2, 4 L1, 8 R1, 0x10
triangle, 0x20 circle, 0x40 cross, 0x80 square, 0x100 select, 0x800 start, 0x1000 up, 0x2000 right, 0x4000
down, 0x8000 left.
================
*/
void INGAME_InGame(SS_CAMERA_TYPE *ss_camera)
{
    int i;
    int k;
    int lp;
    int triggered_this_frame;
    NUMTL *temp_material;
    int bar;
    int name_start;
    int bar_width;
    int quest_lines;
    char speech[100];
    char temp_name[30];
    int temp_speech;
    char name_colon[32];
    int name_length;
    int answers_speed;
    int pos_x;
    int pos_y;
    int pos_z;
    int rot_x;
    int rot_y;
    int rot_z;
    int pos_x_start;
    int pos_y_start;
    int pos_z_start;
    int rot_x_start;
    int rot_y_start;
    int rot_z_start;

    triggered_this_frame = 0;

    name_length = 0;

    // one random number of each frame is thrown away
    NuRandFloat();

    SS_SetWorldCamera(ss_camera);

    LIGHT_DrawStudio();

    SS_DrawCharacters();

    // the animations of the contestants go on
    if (SS_game_state != PAUSE_MENU) {
        for (i = 0; i < 7; i++) {
            newcontestant[i].fact->clock += 1;
        }
    }

    // the last three seconds of the round
    if (game_clock == 150) {
        printf("END OF ROUND SOUND STARTED\n");
        SS_PlayStream("STING_MAIN", 0);
    }

    // Cheats, while the clock shows 1:15 to 1:20. L1, L2, square and circle shorten the round to four seconds; R1, R2,
    // square and circle mark the right answers with a `-`, and R1 and R2 alone end that
    if ((pad0->paddata_db & 4) && (pad0->paddata_db & 1) && (pad0->paddata_db & 0x80) && (pad0->paddata_db & 0x20)
            && game_clock >= 3750 && game_clock <= 4000) {
        game_clock = 200;
    }

    if ((pad0->paddata_db & 8) && (pad0->paddata_db & 2) && (pad0->paddata_db & 0x80) && (pad0->paddata_db & 0x20)
            && game_clock >= 3750 && game_clock <= 4000) {
        question_cheat = 1;
    } else if ((pad0->paddata_db & 8) && (pad0->paddata_db & 2)) {
        question_cheat = 0;
    }

    // Everything that slides in or out of the picture: each offset goes one step nearer to its ideal value
    if (show_answers_for_AI < ideal_show_answers_for_AI) {
        show_answers_for_AI += 320;
    }
    if (show_answers_for_AI > ideal_show_answers_for_AI) {
        show_answers_for_AI -= 320;
    }
    if (ans_x_offset_comp < ans_ideal_x_offset_comp) {
        ans_x_offset_comp += 320;
    }
    if (ans_x_offset_comp > ans_ideal_x_offset_comp) {
        ans_x_offset_comp -= 320;
    }
    if (ans_x_offset < ans_ideal_x_offset) {
        ans_x_offset += 320;
    }
    if (ans_x_offset > ans_ideal_x_offset) {
        ans_x_offset -= 320;
    }
    if (ans_x_offset_delay < ideal_ans_x_offset_delay) {
        ans_x_offset_delay += 320;
    }
    if (ans_x_offset_delay > ideal_ans_x_offset_delay) {
        ans_x_offset_delay -= 320;
    }
    if (nq_y_offset < nq_ideal_y_offset) {
        nq_y_offset += 10;
    }
    if (nq_y_offset > nq_ideal_y_offset) {
        nq_y_offset -= 10;
    }
    if (voting_name_y_offset < voting_ideal_y_offset) {
        voting_name_y_offset += 4;
    }
    if (voting_name_y_offset > voting_ideal_y_offset) {
        voting_name_y_offset -= 4;
    }
    if (bank_x_offset < ideal_bank_x_offset) {
        bank_x_offset += 240;
    }
    if (bank_x_offset > ideal_bank_x_offset) {
        bank_x_offset -= 240;
    }
    if (hh_name_x_offset < ideal_hh_name_x_offset) {
        hh_name_x_offset += 160;
    }
    if (hh_name_x_offset > ideal_hh_name_x_offset) {
        hh_name_x_offset -= 160;
    }
    if (hh_icons_x_offset < ideal_hh_icons_x_offset) {
        hh_icons_x_offset += 320;
    }
    if (hh_icons_x_offset > ideal_hh_icons_x_offset) {
        hh_icons_x_offset -= 320;
    }
    if (clock_x_offset < ideal_clock_x_offset) {
        clock_x_offset += 240;
    }
    if (clock_x_offset > ideal_clock_x_offset) {
        clock_x_offset -= 240;
    }
    if (voting_x_offset < voting_ideal_x_offset) {
        voting_x_offset += 30;
    }
    if (voting_x_offset > voting_ideal_x_offset) {
        voting_x_offset -= 30;
    }
    if (total_y_offset < ideal_total_y_offset) {
        total_y_offset += 80;
    }
    if (total_y_offset > ideal_total_y_offset) {
        total_y_offset -= 80;
    }
    if (who_starts_x_offset < who_starts_ideal_x_offset) {
        who_starts_x_offset += 30;
    }
    if (who_starts_x_offset > who_starts_ideal_x_offset) {
        who_starts_x_offset -= 30;
    }

    // the host has a word about it at the start of the next round
    if (SS_game_state == WALK_OF_SHAME && voted_off_weakest_link == strongest_link) {
        person_voted_was_strongest = 1;
    }

    // The answers when a computer contestant is asked
    if ((SS_game_state == WAITING_FOR_A_RESPONSE || SS_game_state == CORRECT_ANSWER || SS_game_state == WRONG_ANSWER
            || SS_game_state == TARGET_REACHED || SS_game_state == TIME_OVER || SS_game_state == PASS)
            && computer_answers == 1) {
        // only the one that the contestant gives. A wrong one is any other than the right one
        if (comp_ans == 1) {
            if (computer_ans == 0) {
                SS_NuRndrRect2di(ans_x_offset_comp + 6880, 1440, 4096, 512, 0x80808080, toms_material[37]);

                FONT_WriteStringFlash(question_answers[correct_answer], 16, ans_x_offset_comp + 7040, 1504, 0x8020C0C0,
                        LEFT_JUSTIFY);
            }

            if (computer_ans) {
                if (computer_ans == correct_answer) {
                pick_answer:
                    computer_ans = (int) (NuRandFloat() * num_answers);

                    if (computer_ans == correct_answer) {
                        goto pick_answer;
                    }
                }
                SS_NuRndrRect2di(ans_x_offset_comp + 6880, 1440, 4096, 512, 0x80808080, toms_material[37]);

                FONT_WriteStringFlash(question_answers[computer_ans], 16, ans_x_offset_comp + 7040, 1504, 0x8020C0C0,
                        LEFT_JUSTIFY);
            }
        }

        // all of them. In the normal game (0) their first letters appear together, as many as are needed to tell them
        // apart, and then the others one by one; in the easy one (1) they appear as a whole. BUG: in the junior game
        // (2) answers_speed has no value
        if (comp_ans == 0) {
            if (difficulty_decision == 0) {
                answers_speed = question_letters * 2400;
            }
            if (difficulty_decision == 1) {
                question_letters = 999;
            }
            for (i = 0; i < num_answers; i++) {
                // whole answers
                if (question_letters > 32) {
                    if ((SS_game_state >= ASK_QUESTION && SS_game_state <= WAITING_FOR_A_RESPONSE)
                            || SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED) {
                        SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[i], 16, show_answers_for_AI + 7040, (i * 22 + 88) * 16,
                                0x80808080, LEFT_JUSTIFY);
                    }

                    if (SS_game_state == CORRECT_ANSWER) {
                        if (i == correct_answer) {
                            SS_NuRndrRect2di(ans_x_offset_delay + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                    toms_material[37]);

                            FONT_WriteStringFlash(question_answers[correct_answer], 16, ans_x_offset_delay + 7040,
                                    (i * 22 + 88) * 16, 0x8020C0C0, LEFT_JUSTIFY);
                        } else {
                            SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                    toms_material[37]);

                            FONT_WriteStringFlash(question_answers[i], 16, show_answers_for_AI + 7040,
                                    (i * 22 + 88) * 16, 0x80808080, LEFT_JUSTIFY);
                        }
                    }

                    if (SS_game_state == WRONG_ANSWER) {
                        if (computer_ans == correct_answer) {
                        pick_answer_whole:
                            computer_ans = (int) (NuRandFloat() * num_answers);

                            if (computer_ans == correct_answer) {
                                goto pick_answer_whole;
                            }
                        }

                        if (i == computer_ans) {
                            SS_NuRndrRect2di(ans_x_offset_delay + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                    toms_material[37]);

                            FONT_WriteStringFlash(question_answers[computer_ans], 16, ans_x_offset_delay + 7040,
                                    (i * 22 + 88) * 16, 0x8020C0C0, LEFT_JUSTIFY);
                        } else {
                            SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                    toms_material[37]);

                            FONT_WriteStringFlash(question_answers[i], 16, show_answers_for_AI + 7040,
                                    (i * 22 + 88) * 16, 0x80808080, LEFT_JUSTIFY);
                        }
                    }

                    if (SS_game_state == PASS) {
                        SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[i], 16, show_answers_for_AI + 7040, (i * 22 + 88) * 16,
                                0x80808080, LEFT_JUSTIFY);
                    }

                    continue;
                }

                // answers that are written letter by letter
                if (ans_delay < answers_speed) {
                    for (k = 0; k < question_letters; k++) {
                        temp_answer[k] = question_answers[i][k];
                        temp_answer[k + 1] = '\0';

                        if (round_number < 7 && SS_game_state != PAUSE_MENU) {
                            ans_delay++;
                        }
                        letter_no = question_letters;
                    }
                } else {
                    if (letter_delay < 5) {
                        letter_delay++;
                    } else {
                        letter_no++;
                        letter_delay = 0;
                    }

                    if (letter_no >= 32) {
                        letter_no = 32;
                    }
                    for (j = 0; j < letter_no; j++) {
                        temp_answer[j] = question_answers[i][j];
                    }
                }

                if ((SS_game_state >= ASK_QUESTION && SS_game_state <= WAITING_FOR_A_RESPONSE)
                        || SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED) {
                    SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                            toms_material[37]);

                    FONT_WriteStringFlash(temp_answer, 16, show_answers_for_AI + 7040, (i * 22 + 88) * 16, 0x80808080,
                            LEFT_JUSTIFY);
                }

                if (SS_game_state == CORRECT_ANSWER) {
                    if (i == correct_answer) {
                        SS_NuRndrRect2di(ans_x_offset_delay + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[correct_answer], 16, ans_x_offset_delay + 7040,
                                (i * 22 + 88) * 16, 0x8020C0C0, LEFT_JUSTIFY);
                    } else {
                        SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(temp_answer, 16, show_answers_for_AI + 7040, (i * 22 + 88) * 16,
                                0x80808080, LEFT_JUSTIFY);
                    }
                }

                if (SS_game_state == WRONG_ANSWER) {
                    if (computer_ans == correct_answer) {
                    pick_answer_by_letters:
                        computer_ans = (int) (NuRandFloat() * num_answers);

                        if (computer_ans == correct_answer) {
                            goto pick_answer_by_letters;
                        }
                    }

                    if (i == computer_ans) {
                        SS_NuRndrRect2di(ans_x_offset_delay + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[computer_ans], 16, ans_x_offset_delay + 7040,
                                (i * 22 + 88) * 16, 0x8020C0C0, LEFT_JUSTIFY);
                    } else {
                        SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(temp_answer, 16, show_answers_for_AI + 7040, (i * 22 + 88) * 16,
                                0x80808080, LEFT_JUSTIFY);
                    }
                }

                if (SS_game_state == PASS) {
                    SS_NuRndrRect2di(show_answers_for_AI + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                            toms_material[37]);

                    FONT_WriteStringFlash(temp_answer, 16, show_answers_for_AI + 7040, (i * 22 + 88) * 16, 0x80808080,
                            LEFT_JUSTIFY);
                }
            }
        }
    }

    // The same when a player is asked, with the highlighted answer in yellow. BUG: the first condition is always true,
    // `&&` was meant
    if ((SS_game_state >= PREPARE_FOR_NEW_CONTESTANT || SS_game_state <= TARGET_REACHED) && computer_answers == 0) {
        if (difficulty_decision == 0) {
            answers_speed = question_letters * 2400;
        }
        if (difficulty_decision == 1) {
            question_letters = 999;
        }

        for (i = 0; i < num_answers; i++) {
            if (question_cheat == 1) {
                if (i == correct_answer) {
                    strcpy(question_answers[i], "-");
                }
            }

            // whole answers
            if (question_letters > 32) {
                if ((SS_game_state >= ASK_QUESTION && SS_game_state <= WAITING_FOR_A_RESPONSE)
                        || SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED) {
                    if (i == answer_highlighted) {
                        SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[i], 16, ans_x_offset + 7040, (i * 22 + 88) * 16,
                                0x8020C0C0, LEFT_JUSTIFY);
                    } else {
                        SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[i], 16, ans_x_offset + 7040, (i * 22 + 88) * 16,
                                0x80808080, LEFT_JUSTIFY);
                    }
                }

                if (SS_game_state == CORRECT_ANSWER || SS_game_state == WRONG_ANSWER) {
                    if (i == answer_highlighted) {
                        SS_NuRndrRect2di(ans_x_offset_delay + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[i], 16, ans_x_offset_delay + 7040, (i * 22 + 88) * 16,
                                0x8020C0C0, LEFT_JUSTIFY);
                    } else {
                        SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                                toms_material[37]);

                        FONT_WriteStringFlash(question_answers[i], 16, ans_x_offset + 7040, (i * 22 + 88) * 16,
                                0x80808080, LEFT_JUSTIFY);
                    }
                }

                if (SS_game_state == PASS) {
                    SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080, toms_material[37]);

                    FONT_WriteStringFlash(question_answers[i], 16, ans_x_offset + 7040, (i * 22 + 88) * 16, 0x80808080,
                            LEFT_JUSTIFY);
                }

                continue;
            }

            // answers that are written letter by letter
            if (ans_delay < answers_speed) {
                for (k = 0; k < question_letters; k++) {
                    temp_answer[k] = question_answers[i][k];
                    temp_answer[k + 1] = '\0';
                    if (round_number < 7 && SS_game_state != PAUSE_MENU) {
                        ans_delay++;
                    }
                    letter_no = question_letters;
                }
            } else {
                if (letter_delay < 5) {
                    letter_delay++;
                } else {
                    letter_no++;
                    letter_delay = 0;
                }

                if (letter_no >= 32) {
                    letter_no = 32;
                }
                for (j = 0; j < letter_no; j++) {
                    temp_answer[j] = question_answers[i][j];
                }
            }

            if ((SS_game_state >= ASK_QUESTION && SS_game_state <= WAITING_FOR_A_RESPONSE) || SS_game_state == TIME_OVER
                    || SS_game_state == TARGET_REACHED) {
                if (i == answer_highlighted) {
                    SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080, toms_material[37]);

                    FONT_WriteStringFlash(temp_answer, 16, ans_x_offset + 7040, (i * 22 + 88) * 16, 0x8020C0C0,
                            LEFT_JUSTIFY);
                } else {
                    SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080, toms_material[37]);

                    FONT_WriteStringFlash(temp_answer, 16, ans_x_offset + 7040, (i * 22 + 88) * 16, 0x80808080,
                            LEFT_JUSTIFY);
                }
            }

            if (SS_game_state == CORRECT_ANSWER || SS_game_state == WRONG_ANSWER) {
                if (i == answer_highlighted) {
                    SS_NuRndrRect2di(ans_x_offset_delay + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080,
                            toms_material[37]);

                    FONT_WriteStringFlash(question_answers[i], 16, ans_x_offset_delay + 7040, (i * 22 + 88) * 16,
                            0x8020C0C0, LEFT_JUSTIFY);
                } else {
                    SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080, toms_material[37]);

                    FONT_WriteStringFlash(temp_answer, 16, ans_x_offset + 7040, (i * 22 + 88) * 16, 0x80808080,
                            LEFT_JUSTIFY);
                }
            }

            if (SS_game_state == PASS) {
                SS_NuRndrRect2di(ans_x_offset + 6880, (i * 22 + 85) * 16, 4096, 512, 0x80808080, toms_material[37]);

                FONT_WriteStringFlash(temp_answer, 16, ans_x_offset + 7040, (i * 22 + 88) * 16, 0x80808080,
                        LEFT_JUSTIFY);
            }
        }
    }

    // The question behind the contestant's name. Both are written twice: first without a colour to measure them, and
    // then over the bar, which is as high as their lines need. In the head to head it is wider, because the money
    // doesn't stand beside it
    if (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= TARGET_REACHED) {
        if (round_number >= 7) {
            bar = 50;
            name_start = 60;
            bar_width = 600;
        } else {
            bar = 150;
            name_start = 160;
            bar_width = 500;
        }

        if (whose_turn < 7) {
            strcpy(name_colon, newcontestant[whose_turn].fact->name);
            strcat(name_colon, "¬:");
            name_length = FONT_WriteStringFlash(name_colon, 16, name_start * 16, (29 - nq_y_offset) * 8, 0,
                    LEFT_JUSTIFY);
        }

        quest_lines = FONT_WriteQuestion(question_text, 16, (name_start + 8) * 16 + name_length, 240, 0, LEFT_JUSTIFY);

        question_length = strlen(question_text);

        if (quest_lines == 1) {
            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8, bar_width * 16, 512, 0.0f, 0.0f, 1.0f, 1.0f,
                    0x80808080, toms_material[37]);
        }

        if (quest_lines == 2) {
            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8, bar_width * 16, 24, 0.0f, 0.0f, 1.0f, 0.046875f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 24, bar_width * 16, 440, 0.0f, 0.0625f, 1.0f,
                    0.484375f, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 464, bar_width * 16, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);
        }

        if (quest_lines == 3) {
            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8, bar_width * 16, 24, 0.0f, 0.0f, 1.0f, 0.046875f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 24, bar_width * 16, 624, 0.0f, 0.0625f, 1.0f,
                    0.484375f, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 648, bar_width * 16, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);
        }

        if (quest_lines == 4) {
            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8, bar_width * 16, 24, 0.0f, 0.0f, 1.0f, 0.046875f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 24, bar_width * 16, 808, 0.0f, 0.0625f, 1.0f,
                    0.484375f, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 832, bar_width * 16, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);
        }

        if (quest_lines == 5) {
            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8, bar_width * 16, 24, 0.0f, 0.0f, 1.0f, 0.046875f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 24, bar_width * 16, 992, 0.0f, 0.0625f, 1.0f,
                    0.484375f, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 1016, bar_width * 16, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);
        }

        if (quest_lines == 6) {
            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8, bar_width * 16, 24, 0.0f, 0.0f, 1.0f, 0.046875f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 24, bar_width * 16, 1176, 0.0f, 0.0625f, 1.0f,
                    0.484375f, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(bar * 16, (19 - nq_y_offset) * 8 + 1200, bar_width * 16, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);
        }

        FONT_WriteStringFlash(name_colon, 16, name_start * 16, (26 - nq_y_offset) * 8, 0x8020C0C0, LEFT_JUSTIFY);

        FONT_WriteQuestion(question_text, 16, (name_start + 8) * 16 + name_length, (26 - nq_y_offset) * 8, 0x80808080,
                LEFT_JUSTIFY);
    }

    // The camera: its ideal place goes from tph_camera_now to tph_camera_dest in tph_camera_steps frames, and the
    // camera follows it
    if (SS_game_state != PAUSE_MENU && SS_game_state != START_THE_GAME) {
        if (tph_camera_steps) {
            tph_camera_steps--;

            ideal_camera_position.pos.x = ((tph_camera_steps_total - tph_camera_steps) * tph_camera_dest.pos.x
                    + tph_camera_steps * tph_camera_now.pos.x) / tph_camera_steps_total;

            ideal_camera_position.pos.y = ((tph_camera_steps_total - tph_camera_steps) * tph_camera_dest.pos.y
                    + tph_camera_steps * tph_camera_now.pos.y) / tph_camera_steps_total;

            ideal_camera_position.pos.z = ((tph_camera_steps_total - tph_camera_steps) * tph_camera_dest.pos.z
                    + tph_camera_steps * tph_camera_now.pos.z) / tph_camera_steps_total;

            ideal_camera_position.rot.x = ((tph_camera_steps_total - tph_camera_steps) * tph_camera_dest.rot.x
                    + tph_camera_steps * tph_camera_now.rot.x) / tph_camera_steps_total;

            ideal_camera_position.rot.y = ((tph_camera_steps_total - tph_camera_steps) * tph_camera_dest.rot.y
                    + tph_camera_steps * tph_camera_now.rot.y) / tph_camera_steps_total;

            ideal_camera_position.rot.z = ((tph_camera_steps_total - tph_camera_steps) * tph_camera_dest.rot.z
                    + tph_camera_steps * tph_camera_now.rot.z) / tph_camera_steps_total;
        }

        if (camera_speed == NORMAL) {
            ss_camera->pos.x = (ss_camera->pos.x * 8.0f + ideal_camera_position.pos.x) / 9.0f;
            ss_camera->pos.y = (ss_camera->pos.y * 8.0f + ideal_camera_position.pos.y) / 9.0f;
            ss_camera->pos.z = (ss_camera->pos.z * 8.0f + ideal_camera_position.pos.z) / 9.0f;
            ss_camera->rot.x = (ss_camera->rot.x * 8.0f + ideal_camera_position.rot.x) / 9.0f;
            ss_camera->rot.y = (ss_camera->rot.y * 8.0f + ideal_camera_position.rot.y) / 9.0f;
            ss_camera->rot.z = (ss_camera->rot.z * 8.0f + ideal_camera_position.rot.z) / 9.0f;
        }

        if (camera_speed == SLOW) {
            ss_camera->pos.x = ((speed_of_camera - 1) * ss_camera->pos.x + ideal_camera_position.pos.x)
                    / speed_of_camera;
            ss_camera->pos.y = ((speed_of_camera - 1) * ss_camera->pos.y + ideal_camera_position.pos.y)
                    / speed_of_camera;
            ss_camera->pos.z = ((speed_of_camera - 1) * ss_camera->pos.z + ideal_camera_position.pos.z)
                    / speed_of_camera;
            ss_camera->rot.x = ((speed_of_camera - 1) * ss_camera->rot.x + ideal_camera_position.rot.x)
                    / speed_of_camera;
            ss_camera->rot.y = ((speed_of_camera - 1) * ss_camera->rot.y + ideal_camera_position.rot.y)
                    / speed_of_camera;
            ss_camera->rot.z = ((speed_of_camera - 1) * ss_camera->rot.z + ideal_camera_position.rot.z)
                    / speed_of_camera;
        }
    }

    // The time in which a contestant can bank. The head to head has no banking, but waits as well
    if (bank_timer && round_number >= 7) {
        bank_timer--;
    }
    if (bank_timer && SS_game_state != PAUSE_MENU && game_clock > 0) {
        bank_timer--;
        if (round_number < 7 && someone_banked == 1) {
            ANIM_Talking = -1;
        }

        // a computer contestant banks when it wants to ...
        if (round_number < 7 && newcontestant[whose_turn].fact->player_type == 2 && who_banks == 0
                && bank_timer == 110) {
            if (computer_bank(whose_turn, game_clock, current_bank_height + 1)) {
                update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, 3);

                display_bank = 75;
                bank_timer = 0;
                bank_amounts[0] += bank_amounts[current_bank_height];
                current_bank_height = 0;
                someone_banked = 1;
                if (bank_speech == 0) {
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_8");
                    printf("speech = %s\n", speech);
                    ANIM_Talking = whose_turn;
                    SS_PlaySoundFX(speech, 3);
                    bank_speech = 1;
                }
            }
        }

        // ... a player with square or circle ...
        if (round_number < 7) {
            if (newcontestant[whose_turn].fact->player_type == 1) {
                if (((pad0->paddata_db & 0x80) || (pad0->paddata_db & 0x20)) && banked == 0 && current_bank_height) {
                    display_bank = 75;
                    bank_timer = 0;
                    bank_amounts[0] += bank_amounts[current_bank_height];
                    banked = 1;
                    update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, 3);

                    current_bank_height = 0;
                    someone_banked = 1;
                    if (bank_speech == 0) {
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_8");
                        printf("speech = %s\n", speech);
                        ANIM_Talking = whose_turn;
                        SS_PlaySoundFX(speech, 3);
                        bank_speech = 1;
                    }
                }
            }
        }

        // ... and with who_banks 1 the player banks for the computer, too
        if (round_number < 7) {
            if (newcontestant[whose_turn].fact->player_type == 2 && who_banks == 1) {
                if (((pad0->paddata_db & 0x80) || (pad0->paddata_db & 0x20)) && banked == 0 && current_bank_height) {
                    display_bank = 75;
                    bank_timer = 0;
                    bank_amounts[0] += bank_amounts[current_bank_height];

                    banked = 1;
                    update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, 3);

                    current_bank_height = 0;
                    someone_banked = 1;
                    if (bank_speech == 0) {
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_8");
                        printf("speech = %s\n", speech);
                        ANIM_Talking = whose_turn;
                        SS_PlaySoundFX(speech, 3);
                        bank_speech = 1;
                    }
                }
            }
        }
    }

    // The word in the middle of the picture: four times in black around the coloured one
    if (display_bank && SS_game_state != PAUSE_MENU) {
        FONT_WriteStringFlash(game_text[60], 30, 5088, 2384, 0x80000000, CENTRE);    // "'BANQUE'"
        FONT_WriteStringFlash(game_text[60], 30, 5088, 2416, 0x80000000, CENTRE);    // "'BANQUE'"
        FONT_WriteStringFlash(game_text[60], 30, 5152, 2384, 0x80000000, CENTRE);    // "'BANQUE'"
        FONT_WriteStringFlash(game_text[60], 30, 5152, 2416, 0x80000000, CENTRE);    // "'BANQUE'"
        FONT_WriteStringFlash(game_text[60], 30, 5120, 2400, 0x80808080, CENTRE);    // "'BANQUE'"
        display_bank--;
    }

    if (target_reached_display) {
        // nothing under this test in the release
    }

    // The bar at the top during the votes: a name and what this contestant says
    if (SS_game_state == HUMAN_VOTING || SS_game_state == AI_VOTING || SS_game_state == STRONGEST_LINK_DECIDES
            || SS_game_state == PREPARE_TO_REVEAL || SS_game_state == VOTE_REVEAL
            || SS_game_state == NEXT_CHARACTER_TO_REVEAL || SS_game_state == WHO_STARTS_IN_HEAD_TO_HEAD
            || SS_game_state == START_ABUSE) {
        if (whose_turn < 7) {
            strcpy(name_colon, newcontestant[whose_turn].fact->name);
            strcat(name_colon, "¬:");
            name_length = FONT_WriteStringFlash(name_colon, 16, 960, (15 - voting_name_y_offset) * 16, 0, LEFT_JUSTIFY);
        }

        if (SS_game_state == WHO_STARTS_IN_HEAD_TO_HEAD) {
            SS_NuRndrRectUV2di(800, (11 - voting_name_y_offset) * 16, 9600, 24, 0.0f, 0.0f, 1.0f, 0.046875f, 0x80808080,
                    toms_material[37]);

            SS_NuRndrRectUV2di(800, (11 - voting_name_y_offset) * 16 + 24, 9600, 656, 0.0f, 0.0625f, 1.0f, 0.484375f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(800, (11 - voting_name_y_offset) * 16 + 680, 9600, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);

            // "En tant que Maillon fort de la dernière Manche,"
            FONT_WriteStringFlash(game_text[90], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);

            // "vous pouvez choisir de laisser ou de garder la "
            FONT_WriteStringFlash(game_text[91], 16, name_length + 1056, (28 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);

            // "main pour l'épreuve de la Mort subite."
            FONT_WriteStringFlash(game_text[92], 16, name_length + 1056, (41 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);
        }

        if (SS_game_state == AI_VOTING) {
            SS_NuRndrRect2di(800, (11 - voting_name_y_offset) * 16, 9600, 512, 0x80808080, toms_material[37]);

            // "Vote en cours..."
            FONT_WriteStringFlash(game_text[64], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);
        }

        if (SS_game_state == HUMAN_VOTING) {
            SS_NuRndrRect2di(800, (11 - voting_name_y_offset) * 16, 9600, 512, 0x80808080, toms_material[37]);

            // "A vous de désigner le Maillon Faible"
            FONT_WriteStringFlash(game_text[65], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);
        }

        if (SS_game_state == STRONGEST_LINK_DECIDES) {
            SS_NuRndrRectUV2di(800, (11 - voting_name_y_offset) * 16, 9600, 24, 0.0f, 0.0f, 1.0f, 0.046875f, 0x80808080,
                    toms_material[37]);

            SS_NuRndrRectUV2di(800, (11 - voting_name_y_offset) * 16 + 24, 9600, 456, 0.0f, 0.0625f, 1.0f, 0.484375f,
                    0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di(800, (11 - voting_name_y_offset) * 16 + 480, 9600, 24, 0.0f, 0.5f, 1.0f, 0.546875f,
                    0x80808080, toms_material[37]);

            // "Vous êtes le maillon fort,"
            FONT_WriteStringFlash(game_text[66], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);

            // "à vous de décider."
            FONT_WriteStringFlash(game_text[67], 16, name_length + 1056, (27 - voting_name_y_offset) * 16,
                    0x80808080, LEFT_JUSTIFY);
        }

        if (SS_game_state == PREPARE_TO_REVEAL || SS_game_state == VOTE_REVEAL
                || SS_game_state == NEXT_CHARACTER_TO_REVEAL) {
            SS_NuRndrRect2di(800, (11 - voting_name_y_offset) * 16, 9600, 512, 0x80808080, toms_material[37]);

            if (whose_turn == strongest_link) {
                // "(Le Maillon fort) Je vote pour..."
                FONT_WriteStringFlash(game_text[68], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                        0x80808080, LEFT_JUSTIFY);
            } else if (whose_turn == weakest_link) {
                // "(Le Maillon faible) Je vote pour..."
                FONT_WriteStringFlash(game_text[69], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                        0x80808080, LEFT_JUSTIFY);
            } else {
                // "Je vote pour..."
                FONT_WriteStringFlash(game_text[70], 16, name_length + 1056, (15 - voting_name_y_offset) * 16,
                        0x80808080, LEFT_JUSTIFY);
            }
        }
        FONT_WriteStringFlash(name_colon, 16, 960, (15 - voting_name_y_offset) * 16, 0x8020C0C0, LEFT_JUSTIFY);
    }

    // the picture of the one who leaves, from raw\fr_exits
    if (SS_game_state == WALK_OF_SHAME) {
        SS_NuRndrRect2di(6960, 2400, 2560, 1280, 0x80808080, toms_material[whose_turn + 44]);
    }

    // The start button leads to the pause menu
    if ((pad0->paddata_db & 0x800) && SS_game_state != PAUSE_MENU && status_of_fade == 2 && demo_mode == 0) {
        store_SS_game_state = SS_game_state;
        SS_game_state = PAUSE_MENU;
        triggered_this_frame = 1;
        pause_option = 0;
        confirm = 0;
    }

    // The clock of the round, 50 to the second
    if (SS_game_state != PAUSE_MENU && no_time_limit == 0 && game_clock >= 0 && SS_game_state != START_THE_CLOCK) {
        game_clock--;
    }

    if (game_clock == 0) {
        SS_game_state = TIME_OVER;
        scroll_once = 1;
        LIGHT_State = LIGHT_STUDIO_GREEN;
        SS_standard_delay = 400;
        track_playing = 0;
        time_over_timer = 0;
        update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, 4);

        if (whose_turn < 4) {
            tph_camera_now = *ss_camera;
            tph_camera_steps = 101;
            tph_camera_steps_total = 100;
            tph_camera_dest = camera_position[PANNING_POS4];
        }
        if (whose_turn >= 4) {
            tph_camera_now = *ss_camera;
            tph_camera_steps = 101;
            tph_camera_steps_total = 100;
            tph_camera_dest = camera_position[PANNING_POS3];
        }

        if (round_number == 6) {
            total_banked += bank_amounts[0] * 3;
        } else {
            total_banked += bank_amounts[0];
        }
    }

    // The score of the head to head: for each finalist five fields with a number, a tick or a cross. The one whose
    // turn it is has the red bar
    if (draw_banks_clock == 0 && SS_game_state != PAUSE_MENU) {
        if (player_no == 1) {
            SS_NuRndrRect2di(800 - hh_name_x_offset, 2720, 4096, 512, 0x80808080, toms_material[8]);

            FONT_WriteStringFlash(newcontestant[head_to_head_player1].fact->name, 16, 2080 - hh_name_x_offset, 2752,
                    0x8080807F, CENTRE);

            SS_NuRndrRect2di(800 - hh_name_x_offset, 3120, 4096, 512, 0x80808080, toms_material[25]);

            FONT_WriteStringFlash(newcontestant[head_to_head_player2].fact->name, 16, 2080 - hh_name_x_offset, 3152,
                    0x8080807F, CENTRE);
        }

        if (player_no == 2) {
            SS_NuRndrRect2di(800 - hh_name_x_offset, 2720, 4096, 512, 0x80808080, toms_material[25]);

            FONT_WriteStringFlash(newcontestant[head_to_head_player1].fact->name, 16, 2080 - hh_name_x_offset, 2752,
                    0x8080807F, CENTRE);

            SS_NuRndrRect2di(800 - hh_name_x_offset, 3120, 4096, 512, 0x80808080, toms_material[8]);

            FONT_WriteStringFlash(newcontestant[head_to_head_player2].fact->name, 16, 2080 - hh_name_x_offset, 3152,
                    0x8080807F, CENTRE);
        }

        for (i = 0; i < 5; i++) {
            if (player1[i] == 0) {
                SS_NuRndrRect2di((i * 70 + 230) * 16 + hh_icons_x_offset, 2736, 1312, 432, 0x80808080,
                        toms_material[25]);

                FONT_WriteNumberFlash(i + 1, 16, (i * 70 + 257) * 16 + hh_icons_x_offset, 2752, 0x80494848, CENTRE);
            }

            if (player1[i] == 1) {
                SS_NuRndrRect2di((i * 70 + 230) * 16 + hh_icons_x_offset, 2736, 1024, 512, 0x80808080,
                        toms_material[24]);
            }

            if (player1[i] == 2) {
                SS_NuRndrRect2di((i * 70 + 230) * 16 + hh_icons_x_offset, 2736, 1024, 512, 0x80808080,
                        toms_material[22]);
            }
        }

        for (i = 0; i < 5; i++) {
            if (player2[i] == 0) {
                SS_NuRndrRect2di((i * 70 + 230) * 16 + hh_icons_x_offset, 3136, 1312, 432, 0x80808080,
                        toms_material[25]);

                FONT_WriteNumberFlash(i + 1, 16, (i * 70 + 257) * 16 + hh_icons_x_offset, 3152, 0x80494848, CENTRE);
            }

            if (player2[i] == 1) {
                SS_NuRndrRect2di((i * 70 + 230) * 16 + hh_icons_x_offset, 3136, 1024, 512, 0x80808080,
                        toms_material[24]);
            }

            if (player2[i] == 2) {
                SS_NuRndrRect2di((i * 70 + 230) * 16 + hh_icons_x_offset, 3136, 1024, 512, 0x80808080,
                        toms_material[22]);
            }
        }

        // the number of the question that is asked now, brighter than the others
        if (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= WAITING_FOR_A_RESPONSE
                && question_count <= 10 && hh_icons_x_offset == 0) {
            if (question_count == 1) {
                FONT_WriteStringFlash("1", 16, 4112, 2752, 0x8080807F, CENTRE);
            }
            if (question_count == 3) {
                FONT_WriteStringFlash("2", 16, 5232, 2752, 0x8080807F, CENTRE);
            }
            if (question_count == 5) {
                FONT_WriteStringFlash("3", 16, 6352, 2752, 0x8080807F, CENTRE);
            }
            if (question_count == 7) {
                FONT_WriteStringFlash("4", 16, 7472, 2752, 0x8080807F, CENTRE);
            }
            if (question_count == 9) {
                FONT_WriteStringFlash("5", 16, 8592, 2752, 0x8080807F, CENTRE);
            }
            if (question_count == 2) {
                FONT_WriteStringFlash("1", 16, 4112, 3152, 0x8080807F, CENTRE);
            }
            if (question_count == 4) {
                FONT_WriteStringFlash("2", 16, 5232, 3152, 0x8080807F, CENTRE);
            }
            if (question_count == 6) {
                FONT_WriteStringFlash("3", 16, 6352, 3152, 0x8080807F, CENTRE);
            }
            if (question_count == 8) {
                FONT_WriteStringFlash("4", 16, 7472, 3152, 0x8080807F, CENTRE);
            }
            if (question_count == 10) {
                FONT_WriteStringFlash("5", 16, 8592, 3152, 0x8080807F, CENTRE);
            }
        }
    }

    // Cross skips the introduction of the contestants
    if ((SS_game_state == MEET_NEXT_CHARACTER || SS_game_state == SAY_SPEECH) && demo_mode == 0) {
        if (pad0->paddata_db & 0x40) {
            begin_fade = 1;
            ideal_alpha = 128;
        }
        if (begin_fade == 1) {
            if (status_of_fade == 1) {
                SS_game_state = LETS_PLAY;
                SS_standard_delay = 30;
                whose_turn = start_first;
                begin_fade = 0;
                start_of_pan = 1;
            }
        }
    }

    // The answer that reached the target was right
    if (correct_timer_for_target_reached && SS_game_state != PAUSE_MENU) {
        FONT_WriteStringFlash(game_text[71], 30, 5088, 1904, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5088, 1936, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5152, 1904, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5152, 1936, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5120, 1920, 0x80808080, CENTRE);    // "'CORRECT'"

        correct_timer_for_target_reached--;
    }

    // The target is reached: the most that a round can have is in the bank. In the last round it counts three times
    if ((bank_amounts[0] >= bank_amounts[7] || current_bank_height >= 7) && game_clock != -1) {
        scroll_once = 1;

        if (current_bank_height >= 7) {
            correct_timer_for_target_reached = 75;
        }

        if (game_mode == TOURNAMENT) {
            bank_amounts[0] = bank_amounts[7];
        } else {
            bank_amounts[0] = 2500;
        }

        if (round_number == 6) {
            total_banked += bank_amounts[0] * 3;
        } else {
            total_banked += bank_amounts[0];
        }

        if (whose_turn < 4) {
            tph_camera_now = *ss_camera;
            tph_camera_steps = 101;
            tph_camera_steps_total = 100;
            tph_camera_dest = camera_position[PANNING_POS4];
        }
        if (whose_turn >= 4) {
            tph_camera_now = *ss_camera;
            tph_camera_steps = 101;
            tph_camera_steps_total = 100;
            tph_camera_dest = camera_position[PANNING_POS3];
        }

        time_over_timer = 0;
        SS_game_state = TARGET_REACHED;

        target_reached_display = 120;
    }

    // The camera's flight at the start of a round
    if (SS_game_state == LETS_PLAY || SS_game_state == START_THE_CLOCK) {
        panning_clock++;

        if (start_of_pan == 1) {
            ss_camera->pos.x = 26.4441f;
            ss_camera->pos.y = 10.0474f;
            ss_camera->pos.z = -46.6325f;
            ss_camera->rot.x = 73.3823f;
            ss_camera->rot.y = -5124.77f;
            ss_camera->rot.z = 0.0f;

            start_of_pan = 0;

            tph_camera_steps = 461;
            tph_camera_steps_total = 460;
            tph_camera_now = *ss_camera;
        }

        // behind the longer one of the host's two speeches the camera turns later
        if (long_speech_start_of_round == 1) {
            if (panning_clock < 512) {
                tph_camera_dest = camera_position[PANNING_TWO];
            }
            if (panning_clock == 512) {
                tph_camera_steps = 46;
                tph_camera_steps_total = 45;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[PANNING_THREE];
            }
        } else {
            if (panning_clock < 400) {
                tph_camera_dest = camera_position[PANNING_TWO];
            }
            if (panning_clock == 400) {
                tph_camera_steps = 46;
                tph_camera_steps_total = 45;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[PANNING_THREE];
            }
        }
    }

    // Two places that go round the studio, always with the camera to its middle. The game doesn't use them. BUG: both
    // angles take x of the middle twice, in place of z. It is 0 as well
    pos_y = 15;
    rot_x = 1200;
    pos_x = (int) (NuTrigTable[(SS_clock * 83) & 0xFFFF] * 15.0f);
    pos_z = (int) (NuTrigTable[(SS_clock * 64 + 16384) & 0xFFFF] * 5.0f + -52.0f);
    rot_z = 0;
    target_pos2.x = 0.0f;
    target_pos2.y = 0.0f;
    target_pos2.z = 0.0f;
    rot_y = NuAtan2D(target_pos2.x - pos_x, target_pos2.x - pos_z);

    pos_y_start = 30;
    rot_x_start = 4693;
    pos_x_start = (int) (NuTrigTable[(panning_clock * 50) & 0xFFFF] * 15.0f);
    pos_z_start = (int) (NuTrigTable[(panning_clock * 64 + 16384) & 0xFFFF] * 5.0f + -42.0f);
    rot_z_start = 0;
    target_pos2.x = 0.0f;
    target_pos2.y = 0.0f;
    target_pos2.z = 0.0f;
    rot_y_start = NuAtan2D(target_pos2.x - pos_x_start, target_pos2.x - pos_z_start);

    camera_position[PANNING].pos.x = pos_x;
    camera_position[PANNING].pos.y = pos_y;
    camera_position[PANNING].pos.z = pos_z;
    camera_position[PANNING].rot.x = rot_x;
    camera_position[PANNING].rot.y = rot_y;
    camera_position[PANNING].rot.z = rot_z;

    camera_position[PANNING_START].pos.x = pos_x_start;
    camera_position[PANNING_START].pos.y = pos_y_start;
    camera_position[PANNING_START].pos.z = pos_z_start;
    camera_position[PANNING_START].rot.x = rot_x_start;
    camera_position[PANNING_START].rot.y = rot_y_start;
    camera_position[PANNING_START].rot.z = rot_z_start;

    // The result of the last answer in the head to head, while HEAD_TO_HEAD_RESULT goes on
    if (display_correct) {
        FONT_WriteStringFlash(game_text[71], 30, 5088, 1904, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5088, 1936, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5152, 1904, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5152, 1936, 0x80000000, CENTRE);    // "'CORRECT'"
        FONT_WriteStringFlash(game_text[71], 30, 5120, 1920, 0x80808080, CENTRE);    // "'CORRECT'"
        display_correct--;
    }
    if (display_pass) {
        FONT_WriteStringFlash(game_text[73], 30, 5088, 1904, 0x80000000, CENTRE);    // "'PASSE'"
        FONT_WriteStringFlash(game_text[73], 30, 5088, 1936, 0x80000000, CENTRE);    // "'PASSE'"
        FONT_WriteStringFlash(game_text[73], 30, 5152, 1904, 0x80000000, CENTRE);    // "'PASSE'"
        FONT_WriteStringFlash(game_text[73], 30, 5152, 1936, 0x80000000, CENTRE);    // "'PASSE'"
        FONT_WriteStringFlash(game_text[73], 30, 5120, 1920, 0x80808080, CENTRE);    // "'PASSE'"
        display_pass--;
    }
    if (display_wrong) {
        FONT_WriteStringFlash(game_text[72], 30, 5088, 1904, 0x80000000, CENTRE);    // "'FAUX'"
        FONT_WriteStringFlash(game_text[72], 30, 5088, 1936, 0x80000000, CENTRE);    // "'FAUX'"
        FONT_WriteStringFlash(game_text[72], 30, 5152, 1904, 0x80000000, CENTRE);    // "'FAUX'"
        FONT_WriteStringFlash(game_text[72], 30, 5152, 1936, 0x80000000, CENTRE);    // "'FAUX'"
        FONT_WriteStringFlash(game_text[72], 30, 5120, 1920, 0x80808080, CENTRE);    // "'FAUX'"
        display_wrong--;
    }

    // The bars of the votes come in a moment after the camera has begun to move
    if (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= VOTE_REVEAL) {
        if (voting_bar_timer > 0) {
            voting_bar_timer--;
        }
        if (voting_bar_timer == 0) {
            voting_ideal_y_offset = 0;
            voting_ideal_x_offset = 0;
            voting_bar_timer = -1;
        }
    }

    // What happens in each part of the show. An INGAME_speech_control member counts the steps in which its part has
    // something to say: SS_IsChannelReady() waits for the end of the last speech
    switch (SS_game_state) {
    // The game stands still. The state that it had is in store_SS_game_state
    case PAUSE_MENU:
        SS_clock--;

        if (Sound_Paused == 0) {
            SOUND_Pause();
            Sound_Paused = 1;
            SS_PlaySoundFX_NOPAUSE("ANNE_MENU05", 2);
        }

        if (triggered_this_frame == 0) {
            if ((pad0->paddata_db & 0x1000) && pause_option == 0) {
                SS_PlaySoundFX_NOPAUSE("ANNE_09", 2);
            } else if ((pad0->paddata_db & 0x1000) && pause_option) {
                pause_option--;
                SS_PlaySoundFX_NOPAUSE("ANNE_MENU08", 2);
            }
            if ((pad0->paddata_db & 0x4000) && pause_option == 1) {
                SS_PlaySoundFX_NOPAUSE("ANNE_09", 2);
            } else if ((pad0->paddata_db & 0x4000) && pause_option != 1) {
                pause_option++;
                SS_PlaySoundFX_NOPAUSE("ANNE_MENU08", 2);
            }
            if ((pad0->paddata_db & 0x10) && exit_the_game != 1) {
                SS_PlaySoundFX_NOPAUSE("ANNE_MENU05", 2);
                SS_game_state = store_SS_game_state;
                exit_the_game = 0;
                SOUND_Resume();
                Sound_Paused = 0;
            }

            switch (confirm) {
            case 0:
                if ((pad0->paddata_db & 0x40) || (pad0->paddata_db & 0x800)) {
                    if (pause_option == 0) {
                        SS_PlaySoundFX_NOPAUSE("ANNE_MENU05", 2);
                        SS_game_state = store_SS_game_state;
                        exit_the_game = 0;
                        SOUND_Resume();
                        Sound_Paused = 0;
                    } else {
                        SS_PlaySoundFX_NOPAUSE("ANNE_MENU05", 2);
                        confirm = 1;
                        pause_option = 0;
                    }
                }
                break;
            case 1:
                if ((pad0->paddata_db & 0x40) || (pad0->paddata_db & 0x800)) {
                    if (pause_option == 0) {
                        SS_PlaySoundFX_NOPAUSE("ANNE_MENU05", 2);
                        SS_game_state = store_SS_game_state;
                        exit_the_game = 0;
                        SOUND_Resume();
                        Sound_Paused = 0;
                    } else if (status_of_fade == 2) {
                        SS_PlaySoundFX_NOPAUSE("ANNE_MENU05", 2);
                        ideal_alpha = 128;
                        exit_the_game = 1;
                    }
                }
                break;
            }
        }

        if (exit_the_game == 1) {
            if (status_of_fade == 1) {
                SOUND_Resume();

                for (SI_temp = 0; SI_temp < 48; SI_temp++) {
                    SS_StopChannel(SI_temp);
                }

                SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;
                game_mode = SINGLE_PLAYER;
            }
        }

        if (confirm == 0) {
            SS_NuRndrRect2di(3072, 1760, 4096, 512, 0x80808080, toms_material[6]);
            SS_NuRndrRect2di(3072, 2368, 4096, 512, 0x80808080, toms_material[6]);
            SS_NuRndrRect2di(3072, 2720, 4096, 512, 0x80808080, toms_material[6]);

            FONT_WriteStringFlash(game_text[74], 16, 5120, 1816, 0x8080807F, CENTRE);    // "PAUSE"

            if (pause_option == 0) {
                FONT_WriteStringFlash(game_text[75], 16, 5120, 2416, 0x8020C0BF, CENTRE);    // "Continuer"
            } else {
                FONT_WriteStringFlash(game_text[75], 16, 5120, 2416, 0x8080807F, CENTRE);    // "Continuer"
            }
            if (pause_option == 1) {
                FONT_WriteStringFlash(game_text[76], 16, 5120, 2768, 0x8020C0BF, CENTRE);    // "Quitter"
            } else {
                FONT_WriteStringFlash(game_text[76], 16, 5120, 2768, 0x8080807F, CENTRE);    // "Quitter"
            }
        }
        if (confirm == 1) {
            SS_NuRndrRect2di(3072, 1760, 4096, 512, 0x80808080, toms_material[6]);
            SS_NuRndrRect2di(3072, 2368, 4096, 512, 0x80808080, toms_material[6]);
            SS_NuRndrRect2di(3072, 2720, 4096, 512, 0x80808080, toms_material[6]);

            FONT_WriteStringFlash(game_text[77], 16, 5120, 1816, 0x8080807F, CENTRE);    // "Etes-vous sûr ?"

            if (pause_option == 0) {
                FONT_WriteStringFlash(game_text[79], 16, 5120, 2416, 0x8020C0BF, CENTRE);    // "Non"
            } else {
                FONT_WriteStringFlash(game_text[79], 16, 5120, 2416, 0x8080807F, CENTRE);    // "Non"
            }
            if (pause_option == 1) {
                FONT_WriteStringFlash(game_text[78], 16, 5120, 2768, 0x8020C0BF, CENTRE);    // "Oui"
            } else {
                FONT_WriteStringFlash(game_text[78], 16, 5120, 2768, 0x8080807F, CENTRE);    // "Oui"
            }
        }
        SS_NuRndrRect2di(4096, 3184, 512, 256, 0x8080807F, toms_material[31]);
        SS_NuRndrRect2di(4608, 3184, 512, 256, 0x8080807F, toms_material[32]);
        SS_NuRndrRect2di(5120, 3184, 512, 256, 0x8080807F, toms_material[32]);
        SS_NuRndrRect2di(5632, 3184, 512, 256, 0x8080807F, toms_material[33]);

        FONT_WriteStringFlash(game_text[53], 13, 4688, 3232, 0x8080807F, LEFT_JUSTIFY);    // "Accepter"

        SS_NuRndrRectUV2di(4352, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F, toms_material[34]);
        break;

    // Prepares a new game, or the next one of a tournament, and shows the opening film
    case START_THE_GAME:
        SS_StopChannel(0);
        SS_StopChannel(1);
        SS_StopChannel(2);
        SS_StopChannel(3);
        SS_StopChannel(4);
        bank_amounts[0] = 0;
        SI_WALK_FADE = 0;
        person_voted_was_strongest = 0;
        tph_camera_steps = 0;
        tph_camera_steps_total = 0;
        Sound_Paused = 0;
        track_playing = 0;
        fade_speed = 2;
        question_cheat = 0;
        bank_timer = 0;
        anne_says_goodbye = 0;
        next_round = 0;

        LIGHT_State = LIGHT_STUDIO_BLUE;
        if (game_mode == SINGLE_PLAYER) {
            curr_round = 0;
        }

        draw_anne = 1;

        sudden_death_rules = 0;
        whose_turn = 0;
        show_credits = 0;
        alpha_fade = 128;

        increment_to_first_present_character_or_max(&whose_turn);
        ideal_camera_position = camera_position[whose_turn + PLAYER1_FULL];

        ss_camera->pos.x = ideal_camera_position.pos.x;
        ss_camera->pos.y = ideal_camera_position.pos.y;
        ss_camera->pos.z = ideal_camera_position.pos.z;
        ss_camera->rot.x = ideal_camera_position.rot.x;
        ss_camera->rot.y = ideal_camera_position.rot.y;
        ss_camera->rot.z = ideal_camera_position.rot.z;

        if (start_championship_round > 0) {
            SS_PlayMPEG("MPEG\\PAL\\FR_512\\INTRO2.PSS");
        } else {
            SS_PlayMPEG("MPEG\\PAL\\FR_512\\INTRO1.PSS");
        }
        ideal_alpha = 0;
        camera_speed = NORMAL;
        anne_topic_speech = 0;
        ANIM_Talking = -1;
        round_intro = 0;
        h2h_speech = 0;
        for (i = 0; i < 5; i++) {
            player1[i] = 0;
            player2[i] = 0;
        }

        for (i = 0; i < 6; i++) {
            temp_height[i] = 154 - i * 20;
        }

        temp_alphabet = 100;
        for (i = 0; i < 7; i++) {
            if (newcontestant[i].fact->player_type) {
                if (newcontestant[i].fact->alphabet_order < temp_alphabet) {
                    temp_alphabet = newcontestant[i].fact->alphabet_order;
                    start_first = i;
                }
            }
        }

        game_clock = -1;
        no_time_limit = 0;
        total_banked = 0;
        question_count = 0;
        player_no = 0;
        round_no_head = 0;
        draw_banks_clock = 1;

        round_number = 8 - number_of_active_contestants;
        refresh_contestants_round = round_number;

        h2h_pressed = 10;
        nq_ideal_y_offset = 200;
        ans_ideal_x_offset = 3840;
        ideal_show_answers_for_AI = 3840;
        ans_ideal_x_offset_comp = 3840;
        ideal_bank_x_offset = 2400;
        bank_x_offset = 2400;
        ideal_hh_name_x_offset = 4000;
        ideal_hh_icons_x_offset = 8000;
        ideal_clock_x_offset = 2400;
        ideal_total_y_offset = 2400;

        game_start = 1;
        SS_game_state = GET_READY_FOR_THE_ROUND;
        begin_fade = 0;
        break;

    // The music for the introduction
    case GET_READY_FOR_THE_ROUND:
        if (track_playing == 0) {
            Music_Playing = 1;
            SS_PlayStream("TRACK5", 0);
            Music_Playing = 0;
            track_playing = 1;
        }

        track_playing = 0;

        SS_game_state = MEET_NEXT_CHARACTER;

        tph_camera_steps = 60;
        tph_camera_steps_total = 61;
        tph_camera_now = ideal_camera_position;
        tph_camera_dest = ideal_camera_position;

        INGAME_speech_control.BANK = 0;
        INGAME_speech_control.character_introduction = 0;
        INGAME_speech_control.CORRECT = 0;
        INGAME_speech_control.REVEAL_ANSWERS = 0;
        INGAME_speech_control.START_THE_CLOCK = 0;
        INGAME_speech_control.STRONGEST_LINK_DECIDES = 0;
        INGAME_speech_control.TARGET_REACHED = 0;
        INGAME_speech_control.TIME_OVER = 0;
        INGAME_speech_control.VOTE_REVEAL = 0;
        INGAME_speech_control.VOTING_OVER = 0;
        INGAME_speech_control.WALK_OF_SHAME = 0;
        INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
        INGAME_speech_control.WRONG = 0;

        SS_standard_delay = 60;
        break;

    // Each contestant is introduced: the camera goes there, and the announcer (JB) reads the text
    case MEET_NEXT_CHARACTER:
        tph_camera_dest = camera_position[whose_turn + PLAYER1_FULL];

        if (SS_IsChannelReady(1, 8)) {
            SS_game_state = SAY_SPEECH;
            INGAME_speech_control.character_introduction = 0;
            SS_standard_delay = 50;
        }
        break;

    case SAY_SPEECH:
        if (INGAME_speech_control.character_introduction == 0) {
            if (SS_IsChannelReady(1, 8)) {
                strcpy(speech, "JB_INTRO_");
                strcat(speech, newcontestant[whose_turn].fact->sound_bank);
                printf("speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                INGAME_speech_control.character_introduction = 1;
            }
        }

        if (SS_standard_delay) {
            SS_standard_delay--;
        } else if (INGAME_speech_control.character_introduction == 1) {
            if (SS_IsChannelReady(1, 8)) {
                whose_turn++;
                increment_to_first_present_character_or_max(&whose_turn);
                if (whose_turn == 7 || begin_fade == 1) {
                    begin_fade = 1;
                    ideal_alpha = 128;
                    whose_turn = 6;
                    if (status_of_fade == 1) {
                        SS_game_state = LETS_PLAY;

                        begin_fade = 0;
                        INGAME_speech_control.character_introduction = 0;
                        start_of_pan = 1;
                        whose_turn = start_first;
                    }
                    SS_standard_delay = 30;
                } else {
                    SS_game_state = MEET_NEXT_CHARACTER;
                    SS_standard_delay = 120;
                    tph_camera_steps = 50;
                    tph_camera_steps_total = 51;
                    tph_camera_now = ideal_camera_position;
                    tph_camera_dest = ideal_camera_position;
                }
            }
        }
        break;

    // The film with the number of the round, and what a contestant can bank in it
    case LETS_PLAY:
        long_speech_start_of_round = 0;
        SS_StopChannel(0);
        SS_StopChannel(1);
        SS_StopChannel(2);
        SS_StopChannel(3);
        SS_StopChannel(4);

        if (Playing_Mpeg == 0) {
            ideal_alpha = 128;
        }

        if (status_of_fade == 1 && Playing_Mpeg == 0) {
            LIGHT_State = LIGHT_STUDIO_GREEN;

            if (round_intro == 0) {
                if (SS_IsChannelReady(0, 0)) {
                    round_intro = 1;
                    switch (round_number) {
                    case 1:
                        SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND1.PSS");
                        break;
                    case 2:
                        SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND2.PSS");
                        break;
                    case 3:
                        SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND3.PSS");
                        break;
                    case 4:
                        SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND4.PSS");
                        break;
                    case 5:
                        SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND5.PSS");
                        break;
                    case 6:
                        if (start_championship_round <= 0) {
                            SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND6.PSS");
                        } else {
                            SS_PlayMPEG("MPEG\\PAL\\FR_512\\ROUND6b.PSS");
                        }
                        break;
                    }
                    Playing_Mpeg = 1;
                    ideal_alpha = 0;
                }
            }
        }
        LIGHT_State = LIGHT_STUDIO_BLUE;
        ANIM_Talking = -1;
        anne_topic_speech = 0;

        for (i = 0; i < 24; i++) {
            contestant_topic[i] = -1;
        }
        someone_banked = 0;

        if (status_of_fade == 2 && Playing_Mpeg == 1) {
            if (round_number > refresh_contestants_round) {
                refresh_contestants();
            }

            if (game_mode != TOURNAMENT) {
                bank_amounts[0] = 0;
                bank_amounts[1] = 50;
                bank_amounts[2] = 100;
                bank_amounts[3] = 250;
                bank_amounts[4] = 500;
                bank_amounts[5] = 1000;
                bank_amounts[6] = 1750;
                bank_amounts[7] = 2500;
            }

            if (game_mode == TOURNAMENT) {
                if (start_championship_round == 0) {
                    bank_amounts[0] = 0;
                    bank_amounts[1] = 50;
                    bank_amounts[2] = 100;
                    bank_amounts[3] = 250;
                    bank_amounts[4] = 500;
                    bank_amounts[5] = 1000;
                    bank_amounts[6] = 1750;
                    bank_amounts[7] = 2500;
                }
                if (start_championship_round == 1) {
                    bank_amounts[0] = 0;
                    bank_amounts[1] = 200;
                    bank_amounts[2] = 400;
                    bank_amounts[3] = 1000;
                    bank_amounts[4] = 2000;
                    bank_amounts[5] = 4000;
                    bank_amounts[6] = 7000;
                    bank_amounts[7] = 10000;
                }
                if (start_championship_round == 2) {
                    bank_amounts[0] = 0;
                    bank_amounts[1] = 600;
                    bank_amounts[2] = 1200;
                    bank_amounts[3] = 3000;
                    bank_amounts[4] = 6000;
                    bank_amounts[5] = 12000;
                    bank_amounts[6] = 21000;
                    bank_amounts[7] = 30000;
                }
                if (start_championship_round == 3) {
                    bank_amounts[0] = 0;
                    bank_amounts[1] = 2500;
                    bank_amounts[2] = 5000;
                    bank_amounts[3] = 12500;
                    bank_amounts[4] = 25000;
                    bank_amounts[5] = 50000;
                    bank_amounts[6] = 87500;
                    bank_amounts[7] = 125000;
                }
            }

            ideal_ans_x_offset_delay = 3840;
            ans_ideal_x_offset = 3840;
            ans_ideal_x_offset_comp = 3840;
            voting_ideal_y_offset = 50;

            draw_anne = 1;
            INGAME_speech_control.WIN_SEQUENCE = 0;

            if (SS_standard_delay) {
                SS_standard_delay--;
            } else {
                round_intro = 0;
                current_bank_height = 0;
                Playing_Mpeg = 0;

                answer_highlighted = 0;

                SS_game_state = START_THE_CLOCK;
                INGAME_speech_control.START_THE_CLOCK = 0;
                SS_standard_delay = 30;
                SS_StopChannel(1);
            }
        }
        break;

    // The host calls the first name and starts the clock. The rounds get shorter: 2:30, 2:20, 2:10, 2:00, 1:50, 1:30
    case START_THE_CLOCK:
        anne_speech = 0;
        playing_abuse_mpeg = 0;
        INGAME_speech_control.BANK = 0;
        INGAME_speech_control.character_introduction = 0;
        INGAME_speech_control.CORRECT = 0;
        INGAME_speech_control.REVEAL_ANSWERS = 0;
        INGAME_speech_control.STRONGEST_LINK_DECIDES = 0;
        INGAME_speech_control.TARGET_REACHED = 0;
        INGAME_speech_control.TIME_OVER = 0;
        INGAME_speech_control.VOTE_REVEAL = 0;
        INGAME_speech_control.VOTING_OVER = 0;
        INGAME_speech_control.WALK_OF_SHAME = 0;
        INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
        INGAME_speech_control.WRONG = 0;
        strongest_link_vote = -1;
        strongest_link_old_vote = -1;
        abuse_countdown = 60;
        bank_speech = 0;
        character_speech = 0;
        jb_vote_intro = 0;
        human_speech_delay = 300;
        human_confidence = 100;
        if (INGAME_speech_control.START_THE_CLOCK == 0) {
            strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
            strcat(speech, "_1");
            SS_PlaySoundFX(speech, 1);
            INGAME_speech_control.START_THE_CLOCK = 1;
        }

        if (INGAME_speech_control.START_THE_CLOCK == 1 && round_number < 2) {
            if (SS_IsChannelReady(1, 8)) {
                SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                // the same speech in both cases
                if (SI_temp <= 50) {
                    SS_PlayStream("ANNE_READY_TO_PLAY_1", 1);
                } else {
                    SS_PlayStream("ANNE_READY_TO_PLAY_1", 1);
                }
                INGAME_speech_control.START_THE_CLOCK = 5;
            }
        }

        if (INGAME_speech_control.START_THE_CLOCK == 1 && round_number >= 2 && person_voted_was_strongest == 1) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("ANNE_READY_TO_PLAY_6", 1);
                INGAME_speech_control.START_THE_CLOCK = 5;
                long_speech_start_of_round = 0;
            }
        } else if (INGAME_speech_control.START_THE_CLOCK == 1 && round_number >= 2 && person_voted_was_strongest == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                if (SI_temp <= 50) {
                    SS_PlayStream("ANNE_READY_TO_PLAY_1", 1);
                    long_speech_start_of_round = 0;
                } else {
                    SS_PlayStream("ANNE_READY_TO_PLAY_5", 1);
                    long_speech_start_of_round = 1;
                }
                INGAME_speech_control.START_THE_CLOCK = 5;
            }
        }

        if (INGAME_speech_control.START_THE_CLOCK == 5) {
            if (SS_IsChannelReady(1, 8)) {
                LIGHT_Strobe = LIGHT_STUDIO_BLUE_GREEN;

                switch (round_number) {
                case 1:
                    game_clock = 7500;
                    SS_PlayStream("MUSIC_2MIN30", 0);
                    break;
                case 2:
                    game_clock = 7000;
                    SS_PlayStream("MUSIC_2MIN20", 0);
                    break;
                case 3:
                    game_clock = 6500;
                    SS_PlayStream("MUSIC_2MIN10", 0);
                    break;
                case 4:
                    game_clock = 6000;
                    SS_PlayStream("MUSIC_2MIN", 0);
                    break;
                case 5:
                    game_clock = 5500;
                    SS_PlayStream("MUSIC_1MIN50", 0);
                    break;
                case 6:
                    game_clock = 4500;
                    SS_PlayStream("MUSIC_1MIN30", 0);
                    break;
                }

                INGAME_speech_control.START_THE_CLOCK = 6;
                if (next_round == 1) {
                    SS_standard_delay = 300;
                } else {
                    SS_standard_delay = 360;
                }
                person_voted_was_strongest = 0;
            }
        }
        if (INGAME_speech_control.START_THE_CLOCK == 6) {
            if (SS_standard_delay == 205) {
                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                if (next_round == 1) {
                    next_round = 0;
                    if (strongest_link < 3) {
                        tph_camera_now = *ss_camera;
                        tph_camera_steps = 41;
                        tph_camera_steps_total = 40;
                        tph_camera_dest = camera_position[PANNING_POS4];
                    }
                    if (strongest_link >= 3) {
                        tph_camera_now = *ss_camera;
                        tph_camera_steps = 41;
                        tph_camera_steps_total = 40;
                        tph_camera_dest = camera_position[PANNING_POS3];
                    }
                }
            }

            if (round_number == 1 || game_start == 1) {
                temp_delay = 125;
            } else {
                temp_delay = 65;
            }

            if (SS_standard_delay == temp_delay) {
                SS_game_state = PREPARE_FOR_NEW_CONTESTANT;
                game_start = 0;
                quick_start = 1;

                camera_speed = NORMAL;
                ideal_camera_position.pos.x = ss_camera->pos.x;
                ideal_camera_position.pos.y = ss_camera->pos.y;
                ideal_camera_position.pos.z = ss_camera->pos.z;
                ideal_camera_position.rot.x = ss_camera->rot.x;
                ideal_camera_position.rot.y = ss_camera->rot.y;
                ideal_camera_position.rot.z = ss_camera->rot.z;
                SS_standard_delay = 0;
                INGAME_speech_control.START_THE_CLOCK = 0;
            }

            if (SS_standard_delay) {
                SS_standard_delay--;
            } else {
                // nothing under this test in the release
            }
        }
        break;

    // The camera goes to the next contestant, and a question is chosen
    case PREPARE_FOR_NEW_CONTESTANT:
        if (round_number >= 7) {
            next_person_find = 30;
        } else {
            next_person_find = 25;
        }
        if (quick_start == 1) {
            tph_camera_steps = 25;
            tph_camera_steps_total = 24;
            quick_start = 0;
        } else if (round_number >= 7) {
            tph_camera_steps = 35;
            tph_camera_steps_total = 34;
        } else {
            tph_camera_steps = 25;
            tph_camera_steps_total = 24;
        }

        tph_camera_now = ideal_camera_position;

        if (newcontestant[whose_turn].fact->player_type == 1) {
            tph_camera_dest = camera_position[whose_turn + PLAYER1_INGAME];
        }
        if (newcontestant[whose_turn].fact->player_type == 2) {
            if (comp_ans == 1) {
                tph_camera_dest = camera_position[whose_turn + PLAYER1_COMPUTER];
            }
            if (comp_ans == 0) {
                tph_camera_dest = camera_position[whose_turn + PLAYER1_INGAME];
            }
        }

        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            nq_ideal_y_offset = 200;
            ideal_bank_x_offset = 0;
            ideal_clock_x_offset = 0;

            if (round_number == 8) {
                question_number = get_question(round_number - 2);
            }
            if (round_number == 7) {
                question_number = get_question(round_number - 1);
            }
            if (round_number < 7) {
                question_number = get_question(round_number - 1);
                nq_ideal_y_offset = 0;
            }

            answer_highlighted = 0;
            banked = 0;

            if (current_bank_height >= 7) {
                current_bank_height = 7;
            }
            printf("The total money = %d\n", bank_amounts[0]);
            SS_game_state = BANK;
            bank_timer = 120;
        }
        break;

    // The host calls the name and the category. Meanwhile the contestant can bank. In the head to head the first speech
    // is about what depends on the answer
    case BANK:
        if (ANIM_Talking != -1) {
            if (SS_IsChannelReady(3, 8)) {
                ANIM_Talking = -1;
            }
        }

        if (INGAME_speech_control.BANK == 0) {
            if (SS_IsChannelReady(1, 8)) {
                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                strcat(speech, "_1");
                printf("speech = %s\n", speech);
                SS_PlaySoundFX(speech, 1);
                INGAME_speech_control.BANK = 1;
            }
        }

        if (round_number == 7 && INGAME_speech_control.BANK == 1) {
            if (SS_IsChannelReady(1, 8)) {
                INGAME_speech_control.BANK = 2;
                if (question_count >= 6) {
                    player1_correct = 0;
                    player2_correct = 0;

                    for (i = 0; i < 5; i++) {
                        if (player1[i] == 1) {
                            player1_correct++;
                        }
                        if (player2[i] == 1) {
                            player2_correct++;
                        }
                    }
                    printf("HEAD TO HEAD / BANK STATE RESULTS\n");
                    printf("player_1 correct = %d\n", player1_correct);
                    printf("player_2 correct = %d\n\n", player2_correct);

                    if (question_count == 6) {
                        player1_num_could_get = 2;
                        player2_num_could_get = 3;
                        if (player2_num_could_get + player2_correct == player1_correct) {
                            SS_PlayStream("ANNE_ANSWER_TO_REMAIN_IN_GAME", 1);
                        }
                        if (player2_correct + 1 > player1_num_could_get + player1_correct) {
                            SS_PlayStream("ANNE_ANSWER_CORRECT_TO_WIN", 1);
                        }
                    }
                    if (question_count == 7) {
                        player1_num_could_get = 2;
                        player2_num_could_get = 2;
                        if (player1_num_could_get + player1_correct == player2_correct) {
                            SS_PlayStream("ANNE_ANSWER_TO_REMAIN_IN_GAME", 1);
                        }
                        if (player1_correct + 1 > player2_num_could_get + player2_correct) {
                            SS_PlayStream("ANNE_ANSWER_CORRECT_TO_WIN", 1);
                        }
                    }
                    if (question_count == 8) {
                        player1_num_could_get = 1;
                        player2_num_could_get = 2;
                        if (player2_num_could_get + player2_correct == player1_correct) {
                            SS_PlayStream("ANNE_ANSWER_TO_REMAIN_IN_GAME", 1);
                        }
                        if (player1_num_could_get + player1_correct < player2_correct + 1) {
                            SS_PlayStream("ANNE_ANSWER_CORRECT_TO_WIN", 1);
                        }
                    }
                    if (question_count == 9) {
                        player1_num_could_get = 1;
                        player2_num_could_get = 1;
                        if (player1_num_could_get + player1_correct == player2_correct) {
                            SS_PlayStream("ANNE_ANSWER_TO_REMAIN_IN_GAME", 1);
                        }
                        if (player1_correct + 1 > player2_num_could_get + player2_correct) {
                            SS_PlayStream("ANNE_ANSWER_CORRECT_TO_WIN", 1);
                        }
                    }
                    if (question_count == 10) {
                        player1_num_could_get = 0;
                        player2_num_could_get = 1;
                        if (player2_num_could_get + player2_correct == player1_correct) {
                            SS_PlayStream("ANNE_ANSWER_TO_REMAIN_IN_GAME", 1);
                        }
                        if (player1_num_could_get + player1_correct < player2_correct + 1) {
                            SS_PlayStream("ANNE_ANSWER_CORRECT_TO_WIN", 1);
                        }
                    }
                }
            }
        } else if (INGAME_speech_control.BANK == 1) {
            INGAME_speech_control.BANK = 2;
        } else if (INGAME_speech_control.BANK == 2) {
            INGAME_speech_control.BANK = 3;
        }
        if (INGAME_speech_control.BANK == 3) {
            if (SS_IsChannelReady(1, 8)) {
                if (round_number >= 7) {
                    nq_ideal_y_offset = 0;
                }
                switch (question_category) {
                case 0:
                    printf("LEISURE_ENTERTAINMENT\n");
                    SS_PlayStream("ANNE_IN_ENTERTAINMENT", 1);
                    break;
                case 1:
                    printf("SCIENCE\n");
                    SS_PlayStream("ANNE_IN_SCIENCE", 1);
                    break;
                case 2:
                    printf("ARTS\n");
                    SS_PlayStream("ANNE_IN_ART", 1);
                    break;
                case 3:
                    printf("NATURE\n");
                    SS_PlayStream("ANNE_IN_NATURE", 1);
                    break;
                case 4:
                    printf("LITERATURE\n");
                    SS_PlayStream("ANNE_IN_LITERATURE", 1);
                    break;
                case 5:
                    printf("HISTORY\n");
                    SS_PlayStream("ANNE_IN_HISTORY", 1);
                    break;
                case 6:
                    printf("Geography\n");
                    SS_PlayStream("ANNE_IN_GEOGRAPHY", 1);
                    break;
                case 7:
                    printf("SPORT\n");
                    SS_PlayStream("ANNE_IN_SPORT", 1);
                    break;
                case 8:
                    printf("PEOPLE - NO SOUND\n");
                    break;
                case 9:
                    printf("POLITICS\n");
                    SS_PlayStream("ANNE_IN_POLITICS", 1);
                    break;
                case 10:
                    printf("OTHER - NO SOUND\n");
                    break;
                }

                INGAME_speech_control.BANK = 4;
            }
        }

        if (INGAME_speech_control.BANK == 4) {
            if (SS_IsChannelReady(1, 8)) {
                ans_delay = 0;
                letter_no = 2;
                letter_delay = 0;

                SS_game_state = ASK_QUESTION;
                character_speech_clock = 1250;
                INGAME_speech_control.BANK = 0;
            }
        }
        break;

    // A computer contestant decides on its answer at once
    case ASK_QUESTION:
        if (newcontestant[whose_turn].fact->player_type == 1) {
            computer_answers = 0;
            ask_human_question(whose_turn, game_clock, question_category);

            character_speech = 0;
            for (j = 0; j < 32; j++) {
                temp_answer[j] = '\0';
            }
        }

        if (newcontestant[whose_turn].fact->player_type == 2) {
            computer_answers = 1;
            computer_ans = select_computer_answer(whose_turn, question_number, num_answers, question_category,
                    question_length, game_clock, &speech_delay, &confidence);

            printf("the Confidence of this answer is %d\n", confidence);

            character_speech = 0;
        }

        if (round_number >= 7) {
            nq_ideal_y_offset = 0;
        }
        SS_game_state = REVEAL_ANSWERS;
        INGAME_speech_control.REVEAL_ANSWERS = 0;
        break;

    // The host asks for the answer
    case REVEAL_ANSWERS:
        if (INGAME_speech_control.REVEAL_ANSWERS == 0) {
            ANIM_Talking = -1;
            INGAME_speech_control.REVEAL_ANSWERS = 1;
            temp_speech = (int) (NuRandFloat() * 5.0f);
            printf("temp speech = %d\n", temp_speech);
            switch (temp_speech) {
            case 0:
                SS_PlayStream("ANNE_WHICH_ONE_IS_CORRECT", 1);
                break;
            case 1:
                SS_PlayStream("ANNE_WHICH_OF_THESE_IS_CORRECT", 1);
                break;
            case 2:
                SS_PlayStream("ANNE_SELECT_THE_CORRECT_ANSWER", 1);
                break;
            case 3:
                SS_PlayStream("ANNE_WHICH_ONE_OF_THESE_IS_RIGHT", 1);
                break;
            case 4:
                SS_PlayStream("ANNE_SELECT_THE_RIGHT_ANSWER", 1);
                break;
            }
        }

        if (INGAME_speech_control.REVEAL_ANSWERS == 1) {
            random_passing = (int) (NuRandFloat() * 100.0f);
            if (current_bank_height >= 4 || round_number >= 7) {
                random_passing = 99;
            }
            bank_speech = 0;
            random_scripts = (int) (NuRandFloat() * 6.0f);
            SCRIPT_Old_Start_Script = NULL;

            SS_game_state = WAITING_FOR_A_RESPONSE;
            AI_answered = 0;
        }
        break;

    // The player chooses with up and down, answers with cross and passes with triangle. A computer contestant plays
    // the script that fits its answer
    case WAITING_FOR_A_RESPONSE:
        if (INGAME_speech_control.REVEAL_ANSWERS == 1) {
            if (SS_IsChannelReady(1, 8)) {
                INGAME_speech_control.REVEAL_ANSWERS = 0;
            }
        }

        if (bank_timer == 0) {
            if (newcontestant[whose_turn].fact->player_type == 1) {
                ans_ideal_x_offset = 0;
                ideal_ans_x_offset_delay = 0;

                human_speech_delay--;
                character_speech_clock--;
                if (character_speech_clock <= 0 && INGAME_speech_control.REVEAL_ANSWERS == 0) {
                    if (SS_IsChannelReady(3, 8)) {
                        ANIM_Talking = -1;
                        strcpy(speech, "ANNE_TOOLONG_");

                        do {
                            SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                        } while (SI_temp == 6 || SI_temp == 1);
                        sprintf(temp_name, "%d", SI_temp);
                        strcat(speech, temp_name);
                        printf("too long speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        character_speech_clock = 1250;
                    }
                }

                if (ANIM_Talking == whose_turn && character_speech_clock > 0) {
                    if (SS_IsChannelReady(3, 8)) {
                        ANIM_Talking = -1;
                    }
                }

                if (human_speech_delay <= 0 && INGAME_speech_control.REVEAL_ANSWERS == 0) {
                    if (SS_IsChannelReady(1, 8)) {
                        human_speech_delay = 400;
                        human_confidence = MAX(human_confidence, 10) - 10;
                        ANIM_Talking = whose_turn;
                        if (human_confidence > 50) {
                            SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                            if (SI_temp <= 50) {
                                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                                strcat(speech, "_7");
                                SS_PlaySoundFX(speech, 3);
                            } else {
                                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                                strcat(speech, "_9");
                                SS_PlaySoundFX(speech, 3);
                            }
                        } else {
                            SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                            if (SI_temp >= 75) {
                                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                                strcat(speech, "_5");
                                SS_PlaySoundFX(speech, 3);
                            } else if (SI_temp >= 50 && SI_temp < 75) {
                                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                                strcat(speech, "_2");
                                SS_PlaySoundFX(speech, 3);
                            } else if (SI_temp >= 25 && SI_temp < 50) {
                                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                                strcat(speech, "_7");
                                SS_PlaySoundFX(speech, 3);
                            } else if (SI_temp <= 25) {
                                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                                strcat(speech, "_9");
                                SS_PlaySoundFX(speech, 3);
                            }
                        }
                    }
                }
                if ((pad0->paddata_db & 0x1000) && answer_highlighted == 0) {
                    SS_PlaySoundFX("ANNE_09", 2);
                }
                if ((pad0->paddata_db & 0x4000) && answer_highlighted == num_answers - 1) {
                    SS_PlaySoundFX("ANNE_09", 2);
                }
                if ((pad0->paddata_db & 0x1000) && answer_highlighted) {
                    answer_highlighted--;
                    SS_PlaySoundFX("ANNE_MENU08", 2);
                }
                if ((pad0->paddata_db & 0x4000) && answer_highlighted != num_answers - 1) {
                    answer_highlighted++;
                    SS_PlaySoundFX("ANNE_MENU08", 2);
                }

                if ((pad0->paddata_db & 0x10) && INGAME_speech_control.REVEAL_ANSWERS == 0) {
                    human_confidence = 100;
                    human_speech_delay = 300;
                    SS_game_state = PASS;

                    SS_standard_delay = 90;
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_4");
                    printf("speech = %s\n", speech);
                    SS_PlaySoundFX(speech, 3);
                    ANIM_Talking = whose_turn;
                }
                if ((pad0->paddata_db & 0x40) && INGAME_speech_control.REVEAL_ANSWERS == 0) {
                    human_confidence = 100;
                    human_speech_delay = 300;
                    SI_temp = (int) (NuRandFloat() * 100.0f) + 1;

                    if (question_count == 10 && round_number == 7) {
                        SI_temp = 10;
                    }
                    if (answer_highlighted == num_answers - 1 && SI_temp > 75) {
                        ANIM_Talking = whose_turn;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_11");
                        SS_PlayStream(speech, 3);
                        SS_PlaySoundFX("ANNE_MENU05", 2);
                    }
                    if (answer_highlighted == 0 && SI_temp > 75) {
                        ANIM_Talking = whose_turn;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_10");
                        SS_PlayStream(speech, 3);
                        SS_PlaySoundFX("ANNE_MENU05", 2);
                    } else {
                        SS_PlaySoundFX("ANNE_MENU05", 2);
                    }

                    if (answer_highlighted == correct_answer) {
                        SS_game_state = CORRECT_ANSWER;
                        current_bank_height++;
                        SS_standard_delay = 90;
                    } else {
                        SS_game_state = WRONG_ANSWER;

                        SS_standard_delay = 90;
                    }
                }
            }

            if (newcontestant[whose_turn].fact->player_type == 2) {
                if (comp_ans == 0) {
                    ideal_show_answers_for_AI = 0;
                }
                if (INGAME_speech_control.REVEAL_ANSWERS == 0) {
                    if (AI_answered != 1) {
                        if (computer_ans == 0) {
                            AI_answered = control_contestant(whose_turn, YIPEE_RIGHT, &pos_script[0][random_scripts],
                                    random_scripts);

                            state_next = YIPEE_RIGHT;
                        }

                        if (computer_ans > 0) {
                            if (random_passing > 33) {
                                AI_answered = control_contestant(whose_turn, OH_ARSE_WRONG,
                                        &neg_script[0][random_scripts], random_scripts);

                                state_next = OH_ARSE_WRONG;
                            } else {
                                AI_answered = control_contestant(whose_turn, DUNNO_PASS,
                                        &pass_script[0][random_scripts], random_scripts);

                                state_next = DUNNO_PASS;
                            }
                        }
                    }

                    if (AI_answered == 1) {
                        if (SS_IsChannelReady(3, 8)) {
                            ANIM_Talking = -1;
                            switch (state_next) {
                            case YIPEE_RIGHT:
                                SS_PlaySoundFX("ANNE_MENU05", 2);
                                SS_game_state = CORRECT_ANSWER;
                                current_bank_height++;

                                if (comp_ans == 1) {
                                    ans_ideal_x_offset_comp = 0;
                                }
                                if (comp_ans == 0) {
                                    ideal_show_answers_for_AI = 3840;
                                    ans_x_offset_delay = 0;
                                    ideal_ans_x_offset_delay = 0;
                                }

                                break;
                            case OH_ARSE_WRONG:
                                SS_PlaySoundFX("ANNE_MENU05", 2);
                                SS_game_state = WRONG_ANSWER;

                                if (comp_ans == 1) {
                                    ans_ideal_x_offset_comp = 0;
                                }
                                if (comp_ans == 0) {
                                    ideal_show_answers_for_AI = 3840;
                                    ans_x_offset_delay = 0;
                                    ideal_ans_x_offset_delay = 0;
                                }

                                break;
                            case DUNNO_PASS:
                                if (comp_ans == 0) {
                                    ideal_show_answers_for_AI = 3840;
                                }
                                SS_game_state = PASS;
                                break;
                            }
                        }
                    }
                }
            }

            if (round_number >= 7) {
                SS_standard_delay = 90;
            } else {
                SS_standard_delay = 65;
            }
        }
        break;

    // The answer was right: the sum in the chain grows, and the next contestant's turn comes
    case CORRECT_ANSWER:
        if (round_number == 7 || round_number == 8) {
            if (player_no == 1) {
                player1[round_no_head - 1] = 1;
            }
            if (player_no == 2) {
                player2[round_no_head - 1] = 1;
            }
        }

        if (computer_answers == 0) {
            ans_ideal_x_offset = 3840;
        }
        if (SS_standard_delay == 18) {
            ideal_ans_x_offset_delay = 3840;
            ans_ideal_x_offset_comp = 3840;
            nq_ideal_y_offset = 200;
        }

        if (exit_of_demo == 0 && SS_game_state != PAUSE_MENU) {
            FONT_WriteStringFlash(game_text[71], 30, 5088, 1904, 0x80000000, CENTRE);    // "'CORRECT'"
            FONT_WriteStringFlash(game_text[71], 30, 5088, 1936, 0x80000000, CENTRE);    // "'CORRECT'"
            FONT_WriteStringFlash(game_text[71], 30, 5152, 1904, 0x80000000, CENTRE);    // "'CORRECT'"
            FONT_WriteStringFlash(game_text[71], 30, 5152, 1936, 0x80000000, CENTRE);    // "'CORRECT'"
            FONT_WriteStringFlash(game_text[71], 30, 5120, 1920, 0x80808080, CENTRE);    // "'CORRECT'"
        }

        if (question_count == 10 && round_number == 7 && next_person_find == 0) {
            ans_ideal_x_offset = 3840;
            ideal_show_answers_for_AI = 3840;
            ideal_ans_x_offset_delay = 3840;
            ans_ideal_x_offset_comp = 3840;
            nq_ideal_y_offset = 200;

            player1_correct = 0;
            player2_correct = 0;

            for (i = 0; i < 5; i++) {
                if (player1[i] == 1) {
                    player1_correct++;
                }
                if (player2[i] == 1) {
                    player2_correct++;
                }
            }
            question_count = 10;
            SS_game_state = HEAD_TO_HEAD_RESULT;

            whose_turn2 = whose_turn;
            INGAME_speech_control.CORRECT = 0;
            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);

            if (whose_turn == 7) {
                whose_turn = 0;
                increment_to_first_present_character_or_max(&whose_turn);
            }

            ideal_hh_name_x_offset = 4000;
            ideal_hh_icons_x_offset = 8000;

            display_correct = 75;
            display_pass = 0;
            display_wrong = 0;
        }

        if (question_count != 10 && next_person_find == 0) {
            next_person = whose_turn;
            next_person++;
            increment_to_first_present_character_or_max(&next_person);
            if (next_person == 7) {
                next_person = 0;
                increment_to_first_present_character_or_max(&next_person);
            }

            if (round_number >= 7) {
                tph_camera_steps = 35;
                tph_camera_steps_total = 34;
            } else {
                tph_camera_steps = 25;
                tph_camera_steps_total = 24;
            }

            tph_camera_now = *ss_camera;

            if ((whose_turn == 6 && next_person == 0) || (whose_turn == 0 && next_person == 6)) {
                tph_camera_dest = camera_position[MIDDLE_POS];
            } else {
                if (next_person >= 0 && next_person < 4) {
                    tph_camera_dest = camera_position[ZOOM_OUT_LEFT];
                }
                if (next_person >= 4 && next_person < 7) {
                    tph_camera_dest = camera_position[ZOOM_OUT_RIGHT];
                }
            }
        }

        if (next_person_find > -1) {
            next_person_find--;
        }
        if (INGAME_speech_control.CORRECT == 0) {
            if (SS_IsChannelReady(3, 8)) {
                SS_PlaySoundFX("ANNE_CORRECT", 1);
                INGAME_speech_control.CORRECT = 1;
                ANIM_Talking = -1;
            }
        }

        if (SS_standard_delay) {
            SS_standard_delay--;
        } else if (INGAME_speech_control.CORRECT == 1) {
            INGAME_speech_control.CORRECT = 0;

            if (round_number == 7) {
                SS_game_state = PREPARE_QUESTION_FOR_HEAD_TO_HEAD;
            }
            if (round_number == 8) {
                SS_game_state = PREPARE_SPEECH_FOR_SUDDEN_DEATH;
            }
            if (round_number < 7) {
                SS_game_state = PREPARE_FOR_NEW_CONTESTANT;
            }
            update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, YIPEE_RIGHT);

            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);

            if (whose_turn == 7) {
                whose_turn = 0;
                increment_to_first_present_character_or_max(&whose_turn);
            }
        }
        break;

    // The answer was wrong: the chain begins again
    case WRONG_ANSWER:
        if (round_number == 7 || round_number == 8) {
            if (player_no == 1) {
                player1[round_no_head - 1] = 2;
            }
            if (player_no == 2) {
                player2[round_no_head - 1] = 2;
            }
        }

        if (computer_answers == 0) {
            ans_ideal_x_offset = 3840;
        }

        if (exit_of_demo == 0 && SS_game_state != PAUSE_MENU && SS_game_state != HEAD_TO_HEAD_RESULT) {
            FONT_WriteStringFlash(game_text[72], 30, 5088, 1904, 0x80000000, CENTRE);    // "'FAUX'"
            FONT_WriteStringFlash(game_text[72], 30, 5088, 1936, 0x80000000, CENTRE);    // "'FAUX'"
            FONT_WriteStringFlash(game_text[72], 30, 5152, 1904, 0x80000000, CENTRE);    // "'FAUX'"
            FONT_WriteStringFlash(game_text[72], 30, 5152, 1936, 0x80000000, CENTRE);    // "'FAUX'"
            FONT_WriteStringFlash(game_text[72], 30, 5120, 1920, 0x80808080, CENTRE);    // "'FAUX'"
        }

        if (question_count == 10 && round_number == 7 && next_person_find == 0) {
            ans_ideal_x_offset = 3840;
            ideal_show_answers_for_AI = 3840;
            ideal_ans_x_offset_delay = 3840;
            ans_ideal_x_offset_comp = 3840;
            nq_ideal_y_offset = 200;

            player1_correct = 0;
            player2_correct = 0;

            for (i = 0; i < 5; i++) {
                if (player1[i] == 1) {
                    player1_correct++;
                }
                if (player2[i] == 1) {
                    player2_correct++;
                }
            }
            question_count = 10;
            SS_game_state = HEAD_TO_HEAD_RESULT;
            ideal_hh_name_x_offset = 4000;
            ideal_hh_icons_x_offset = 8000;

            whose_turn2 = whose_turn;
            INGAME_speech_control.WRONG = 0;
            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);

            if (whose_turn == 7) {
                whose_turn = 0;
                increment_to_first_present_character_or_max(&whose_turn);
            }

            display_correct = 0;
            display_pass = 0;
            display_wrong = 75;
        }

        if (question_count != 10 && next_person_find == 0) {
            next_person = whose_turn;
            next_person++;
            increment_to_first_present_character_or_max(&next_person);
            if (next_person == 7) {
                next_person = 0;
                increment_to_first_present_character_or_max(&next_person);
            }
            if (round_number >= 7) {
                tph_camera_steps = 35;
                tph_camera_steps_total = 34;
            } else {
                tph_camera_steps = 25;
                tph_camera_steps_total = 24;
            }

            tph_camera_now = *ss_camera;

            if ((whose_turn == 6 && next_person == 0) || (whose_turn == 0 && next_person == 6)) {
                tph_camera_dest = camera_position[MIDDLE_POS];
            } else {
                if (next_person >= 0 && next_person < 4) {
                    tph_camera_dest = camera_position[ZOOM_OUT_LEFT];
                }
                if (next_person >= 4 && next_person < 7) {
                    tph_camera_dest = camera_position[ZOOM_OUT_RIGHT];
                }
            }
        }

        if (next_person_find > -1) {
            next_person_find--;
        }
        if (INGAME_speech_control.WRONG == 0 && SS_game_state != HEAD_TO_HEAD_RESULT) {
            if (SS_IsChannelReady(3, 8)) {
                SS_PlaySoundFX("ANNE_WRONG", 1);
                INGAME_speech_control.WRONG = 1;
                ANIM_Talking = -1;
            }
        }

        if (SS_standard_delay == 18) {
            ideal_ans_x_offset_delay = 3840;
            ans_ideal_x_offset_comp = 3840;
            nq_ideal_y_offset = 200;
        }

        if (SS_standard_delay) {
            SS_standard_delay--;
        } else if (INGAME_speech_control.WRONG == 1) {
            INGAME_speech_control.WRONG = 0;
            if (newcontestant[whose_turn].fact->category_correct[question_category] > 92) {
                contestant_topic[newcontestant[whose_turn].index] = question_category;
            }
            if (round_number == 7) {
                SS_game_state = PREPARE_QUESTION_FOR_HEAD_TO_HEAD;
            }
            if (round_number == 8) {
                SS_game_state = PREPARE_SPEECH_FOR_SUDDEN_DEATH;
            }
            if (round_number < 7) {
                SS_game_state = PREPARE_FOR_NEW_CONTESTANT;
            }
            update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, OH_ARSE_WRONG);
            current_bank_height = 0;

            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);

            if (whose_turn == 7) {
                whose_turn = 0;
                increment_to_first_present_character_or_max(&whose_turn);
            }
        }
        break;

    // No answer. It counts as a wrong one
    case PASS:
        if (round_number == 7 || round_number == 8) {
            if (player_no == 1) {
                player1[round_no_head - 1] = 2;
            }
            if (player_no == 2) {
                player2[round_no_head - 1] = 2;
            }
        }

        if (exit_of_demo == 0 && SS_game_state != PAUSE_MENU) {
            FONT_WriteStringFlash(game_text[73], 30, 5088, 1904, 0x80000000, CENTRE);    // "'PASSE'"
            FONT_WriteStringFlash(game_text[73], 30, 5088, 1936, 0x80000000, CENTRE);    // "'PASSE'"
            FONT_WriteStringFlash(game_text[73], 30, 5152, 1904, 0x80000000, CENTRE);    // "'PASSE'"
            FONT_WriteStringFlash(game_text[73], 30, 5152, 1936, 0x80000000, CENTRE);    // "'PASSE'"
            FONT_WriteStringFlash(game_text[73], 30, 5120, 1920, 0x80808080, CENTRE);    // "'PASSE'"
        }

        if (question_count == 10 && round_number == 7 && next_person_find == 0) {
            ans_ideal_x_offset = 3840;
            ideal_show_answers_for_AI = 3840;
            ideal_ans_x_offset_delay = 3840;
            ans_ideal_x_offset_comp = 3840;
            nq_ideal_y_offset = 200;

            player1_correct = 0;
            player2_correct = 0;

            for (i = 0; i < 5; i++) {
                if (player1[i] == 1) {
                    player1_correct++;
                }
                if (player2[i] == 1) {
                    player2_correct++;
                }
            }
            question_count = 10;
            SS_game_state = HEAD_TO_HEAD_RESULT;
            ideal_hh_name_x_offset = 4000;
            ideal_hh_icons_x_offset = 8000;

            whose_turn2 = whose_turn;

            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);

            if (whose_turn == 7) {
                whose_turn = 0;
                increment_to_first_present_character_or_max(&whose_turn);
            }

            display_correct = 0;
            display_pass = 75;
            display_wrong = 0;
        }

        if (question_count != 10 && next_person_find == 0) {
            next_person = whose_turn;
            next_person++;
            increment_to_first_present_character_or_max(&next_person);
            if (next_person == 7) {
                next_person = 0;
                increment_to_first_present_character_or_max(&next_person);
            }
            if (round_number >= 7) {
                tph_camera_steps = 35;
                tph_camera_steps_total = 34;
            } else {
                tph_camera_steps = 25;
                tph_camera_steps_total = 24;
            }

            tph_camera_now = *ss_camera;

            if ((whose_turn == 6 && next_person == 0) || (whose_turn == 0 && next_person == 6)) {
                tph_camera_dest = camera_position[MIDDLE_POS];
            } else {
                if (next_person >= 0 && next_person < 4) {
                    tph_camera_dest = camera_position[ZOOM_OUT_LEFT];
                }
                if (next_person >= 4 && next_person < 7) {
                    tph_camera_dest = camera_position[ZOOM_OUT_RIGHT];
                }
            }
        }

        if (next_person_find > -1) {
            next_person_find--;
        }
        if (SS_standard_delay == 18) {
            nq_ideal_y_offset = 200;
        }
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            ANIM_Talking = -1;
            if (round_number == 7) {
                SS_game_state = PREPARE_QUESTION_FOR_HEAD_TO_HEAD;
            }
            if (round_number == 8) {
                SS_game_state = PREPARE_SPEECH_FOR_SUDDEN_DEATH;
            }
            if (round_number < 7) {
                SS_game_state = PREPARE_FOR_NEW_CONTESTANT;
            }
            update_with_contestant_answer(whose_turn, game_clock, current_bank_height + 1, DUNNO_PASS);
            current_bank_height = 0;

            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);
            if (whose_turn == 7) {
                whose_turn = 0;
                increment_to_first_present_character_or_max(&whose_turn);
            }

            ANIM_Talking = -1;
        }

        if (computer_answers == 0) {
            ans_ideal_x_offset = 3840;
        }
        break;

    // The end of a round: the host comments on the sum, a film leads over to the votes, and the camera goes round.
    // Behind round 6 the head to head follows
    case TIME_OVER:
        ideal_clock_x_offset = 2400;
        ideal_bank_x_offset = 2400;
        nq_ideal_y_offset = 200;
        ans_ideal_x_offset = 3840;
        ans_ideal_x_offset_comp = 3840;
        ideal_show_answers_for_AI = 3840;
        ANIM_Talking = -1;

        time_over_timer++;

        SS_NuRndrRect2di(1376, total_y_offset + 2880, 8192, 512, 0x80808080, toms_material[43]);

        if (round_number == 6) {
            FONT_WriteNumberStringFlash(total_banked, game_text[89], 18, 5104, total_y_offset + 2976, 0x8080807F,
                    CENTRE);
        } else {
            FONT_WriteNumberStringFlash(bank_amounts[0], game_text[89], 18, 5104, total_y_offset + 2976, 0x8080807F,
                    CENTRE);
        }

        if (scroll_once == 1) {
            LIGHT_Strobe = LIGHT_STUDIO_BLUE_GREEN;
            ideal_total_y_offset = 0;
            calc_bbc_links();
            scroll_once = 0;
        }

        for (i = 0; i < 7; i++) {
            newcontestant[i].voted_for = -1;
        }

        if (INGAME_speech_control.TIME_OVER == 0) {
            if (SS_IsChannelReady(0, 8)) {
                SS_StopChannel(1);
                SS_StopChannel(2);

                SS_StopChannel(4);
                SS_StopChannel(5);
                SS_SetAllChannelsFree();

                INGAME_speech_control.TIME_OVER = 1;

                if (bank_amounts[7] / 100 * 45 > bank_amounts[0] || bank_amounts[7] / 100 * 70 <= bank_amounts[0]) {
                    SS_PlayStream("ANNE_TIME_UP", 1);
                }
            }
        }

        if (INGAME_speech_control.TIME_OVER == 1) {
            if (SS_IsChannelReady(1, 8)) {
                INGAME_speech_control.TIME_OVER = 2;

                if (bank_amounts[7] / 100 * 70 <= bank_amounts[0]) {
                    SS_PlayStream("ANNE_END_OF_ROUND_7", 1);
                }
                if (round_number < 6 && bank_amounts[7] / 100 * 45 <= bank_amounts[0]
                        && bank_amounts[7] / 100 * 70 > bank_amounts[0]) {
                    switch (start_championship_round) {
                    case 0:
                        SS_PlayStream("ANNE_END_OF_ROUND_2", 1);
                        break;
                    case 1:
                        SS_PlayStream("ANNE_END_OF_ROUND_9", 1);
                        break;
                    case 2:
                        SS_PlayStream("ANNE_END_OF_ROUND_12", 1);
                        break;
                    case 3:
                        SS_PlayStream("ANNE_END_OF_ROUND_14", 1);
                        break;
                    default:
                        SS_PlayStream("ANNE_END_OF_ROUND_2", 1);
                        break;
                    }
                } else if (bank_amounts[7] / 100 * 45 <= bank_amounts[0] && bank_amounts[7] / 100 * 70 > bank_amounts[0]
                        && round_number >= 6) {
                    SS_PlayStream("ANNE_END_OF_ROUND_5", 1);
                }
                if (round_number >= 3 && bank_amounts[7] / 100 * 25 <= bank_amounts[0]
                        && bank_amounts[7] / 100 * 45 > bank_amounts[0]) {
                    SI_temp = (int) (NuRandFloat() * 80.0f);
                    if (SI_temp < 10) {
                        SS_PlayStream("ANNE_END_OF_ROUND_6", 1);
                    } else if (SI_temp >= 10 && SI_temp < 19) {
                        SS_PlayStream("ANNE_END_OF_ROUND_5", 1);
                    } else if (SI_temp >= 20 && SI_temp < 29) {
                        SS_PlayStream("ANNE_INSULT_3", 1);
                    } else if (SI_temp >= 30 && SI_temp < 39) {
                        SS_PlayStream("ANNE_INSULT_5", 1);
                    } else if (SI_temp >= 40 && SI_temp < 49) {
                        SS_PlayStream("ANNE_INSULT_8", 1);
                    } else if (SI_temp >= 50 && SI_temp < 59) {
                        SS_PlayStream("ANNE_INSULT_10", 1);
                    } else if (SI_temp >= 60 && SI_temp < 69) {
                        SS_PlayStream("ANNE_INSULT_16", 1);
                    } else if (SI_temp >= 70 && SI_temp < 79) {
                        SS_PlayStream("ANNE_INSULT_19", 1);
                    }
                }
                if (round_number < 3 && bank_amounts[7] / 100 * 25 <= bank_amounts[0]
                        && bank_amounts[7] / 100 * 45 > bank_amounts[0]) {
                    SI_temp = (int) (NuRandFloat() * 80.0f);
                    if (SI_temp < 10) {
                        SS_PlayStream("ANNE_END_OF_ROUND_5", 1);
                    } else if (SI_temp >= 10 && SI_temp < 19) {
                        SS_PlayStream("ANNE_END_OF_ROUND_4", 1);
                    } else if (SI_temp >= 20 && SI_temp < 29) {
                        SS_PlayStream("ANNE_INSULT_3", 1);
                    } else if (SI_temp >= 30 && SI_temp < 39) {
                        SS_PlayStream("ANNE_INSULT_5", 1);
                    } else if (SI_temp >= 40 && SI_temp < 49) {
                        SS_PlayStream("ANNE_INSULT_8", 1);
                    } else if (SI_temp >= 50 && SI_temp < 59) {
                        SS_PlayStream("ANNE_INSULT_10", 1);
                    } else if (SI_temp >= 60 && SI_temp < 69) {
                        SS_PlayStream("ANNE_INSULT_16", 1);
                    } else if (SI_temp >= 70 && SI_temp < 79) {
                        SS_PlayStream("ANNE_INSULT_19", 1);
                    }
                }
                if (bank_amounts[7] / 100 * 10 <= bank_amounts[0] && bank_amounts[7] / 100 * 25 > bank_amounts[0]) {
                    SI_temp = (int) (NuRandFloat() * 80.0f);
                    if (SI_temp < 10) {
                        SS_PlayStream("ANNE_END_OF_ROUND_5", 1);
                    } else if (SI_temp >= 10 && SI_temp < 19) {
                        SS_PlayStream("ANNE_END_OF_ROUND_4", 1);
                    } else if (SI_temp >= 20 && SI_temp < 29) {
                        SS_PlayStream("ANNE_INSULT_3", 1);
                    } else if (SI_temp >= 30 && SI_temp < 39) {
                        SS_PlayStream("ANNE_INSULT_5", 1);
                    } else if (SI_temp >= 40 && SI_temp < 49) {
                        SS_PlayStream("ANNE_INSULT_8", 1);
                    } else if (SI_temp >= 50 && SI_temp < 59) {
                        SS_PlayStream("ANNE_INSULT_10", 1);
                    } else if (SI_temp >= 60 && SI_temp < 69) {
                        SS_PlayStream("ANNE_INSULT_16", 1);
                    } else if (SI_temp >= 70 && SI_temp < 79) {
                        SS_PlayStream("ANNE_INSULT_19", 1);
                    }
                }
                if (bank_amounts[7] / 100 * 10 > bank_amounts[0]) {
                    SS_PlayStream("ANNE_END_OF_ROUND_4", 1);
                }
            }
        }

        if ((round_number == 6 && INGAME_speech_control.TIME_OVER == 2) || INGAME_speech_control.TIME_OVER == 100) {
            INGAME_speech_control.TIME_OVER = 100;
            if (SS_IsChannelReady(1, 8)) {
                SS_game_state = HEAD_TO_HEAD;
                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                SS_StopChannel(0);
                SS_StopChannel(1);
                SS_StopChannel(2);
                SS_StopChannel(3);
                SS_StopChannel(4);
                SS_StopChannel(5);

                ideal_total_y_offset = 0;
                INGAME_speech_control.TIME_OVER = 0;
            }
        }

        if (INGAME_speech_control.TIME_OVER == 2) {
            if (SS_IsChannelReady(1, 8)) {
                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                INGAME_speech_control.TIME_OVER = 3;
            }
        }

        if (INGAME_speech_control.TIME_OVER == 3) {
            if (SS_IsChannelReady(1, 8)) {
                if (someone_banked == 1) {
                    SS_PlayStream("ANNE_END_OF_ROUND_17", 1);
                }
                INGAME_speech_control.TIME_OVER = 4;
            }
        }

        if (INGAME_speech_control.TIME_OVER == 4) {
            if (Playing_Mpeg == 0) {
                Playing_Mpeg = 1;
            }
            if (SS_IsChannelReady(1, 8)) {
                ideal_alpha = 128;
                ideal_total_y_offset = 2400;
                if (status_of_fade == 1 && Playing_Mpeg == 1) {
                    temp = (int) (NuRandFloat() * 36.0f) + 1;
                    if (temp <= 15) {
                        strcpy(speech, "MPEG\\PAL\\FR_512\\VOTING\\VOTE1\\VOTING");
                    }
                    if (temp > 15 && temp <= 30) {
                        strcpy(speech, "MPEG\\PAL\\FR_512\\VOTING\\VOTE2\\VOTING");
                    }
                    if (temp > 30) {
                        strcpy(speech, "MPEG\\PAL\\FR_512\\VOTING\\VOTE3\\VOTING");
                    }

                    time_of_sting = 0;

                    sprintf(temp_name, "%d", temp);
                    strcat(speech, temp_name);
                    strcat(speech, ".PSS");
                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    SS_StopChannel(3);
                    SS_StopChannel(4);
                    SS_PlayMPEG(speech);
                    INGAME_speech_control.TIME_OVER = 5;
                    ideal_alpha = 0;
                    Playing_Mpeg = 2;
                }
            }
        }

        if (status_of_fade == 2 && Playing_Mpeg == 2) {
            if (INGAME_speech_control.TIME_OVER == 5) {
                if (SS_IsChannelReady(1, 8)) {
                    SS_PlayStream("JBBANK_1", 1);
                    INGAME_speech_control.TIME_OVER = 6;
                }
            }

            if (INGAME_speech_control.TIME_OVER == 6) {
                if (SS_IsChannelReady(1, 8)) {
                    INGAME_speech_control.TIME_OVER = 7;
                }
            }

            if (INGAME_speech_control.TIME_OVER == 7) {
                if (SS_IsChannelReady(1, 8)) {
                    LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                    LIGHT_State = LIGHT_STUDIO_RED;
                    Playing_Mpeg = 0;
                    camera_speed = NORMAL;

                    jb_vote_intro = 0;
                    SS_game_state = JB_VOTE_INTRO;

                    whose_turn = 0;
                    increment_to_first_present_character_or_max(&whose_turn);
                    SS_standard_delay = 60;
                    INGAME_speech_control.TIME_OVER = 0;
                    Music_Playing = 1;
                    SS_PlayStream("TRACK_1", 0);
                    Music_Playing = 0;
                }
            }
        }

        if (time_over_timer == 143) {
            if (whose_turn < 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 501;
                tph_camera_steps_total = 500;
                tph_camera_dest = camera_position[PANNING_POS3];
            }
            if (whose_turn >= 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 501;
                tph_camera_steps_total = 500;
                tph_camera_dest = camera_position[PANNING_POS4];
            }
        }

        if (INGAME_speech_control.TIME_OVER >= 5) {
            time_of_sting++;
        }
        if (time_of_sting == 1 && round_number != 6) {
            random_pan_b4vote = (int) (NuRandFloat() * 100.0f);

            if (random_pan_b4vote > 50) {
                ideal_camera_position = camera_position[TIME_TO_VOTE_OFF_1];
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
                camera_speed = NORMAL;

                tph_camera_steps = 205;
                tph_camera_steps_total = 204;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_2];
            }
            if (random_pan_b4vote <= 50) {
                ideal_camera_position = camera_position[TIME_TO_VOTE_OFF_2];
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
                camera_speed = NORMAL;

                tph_camera_steps = 205;
                tph_camera_steps_total = 204;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_1];
            }
        }

        if (time_of_sting == 220) {
            animate_timer = 1;
        }
        if (time_of_sting == 293 && round_number != 6) {
            LIGHT_Strobe = LIGHT_STUDIO_RED_BLACK;
            camera_speed = NORMAL;
            tph_camera_steps = 22;
            tph_camera_steps_total = 21;
            tph_camera_now = *ss_camera;
            tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_3];
        }
        break;

    // The same when the bank is full
    case TARGET_REACHED:
        time_over_timer++;
        ideal_show_answers_for_AI = 3840;
        ideal_clock_x_offset = 2400;

        SS_NuRndrRect2di(1376, total_y_offset + 2880, 8192, 512, 0x80808080, toms_material[43]);

        if (round_number == 6) {
            FONT_WriteNumberStringFlash(total_banked, game_text[89], 18, 5104, total_y_offset + 2976, 0x8080807F,
                    CENTRE);
        } else {
            FONT_WriteNumberStringFlash(bank_amounts[0], game_text[89], 18, 5104, total_y_offset + 2976, 0x8080807F,
                    CENTRE);
        }
        ideal_bank_x_offset = 2400;
        nq_ideal_y_offset = 200;
        ans_ideal_x_offset = 3840;
        ans_ideal_x_offset_comp = 3840;

        game_clock = -1;

        if (scroll_once == 1) {
            LIGHT_Strobe = LIGHT_STUDIO_BLUE_GREEN;
            ideal_total_y_offset = 0;
            calc_bbc_links();
            scroll_once = 0;
        }

        if (INGAME_speech_control.TARGET_REACHED == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SS_StopChannel(0);

                SS_StopChannel(2);

                SS_StopChannel(4);
                SS_StopChannel(5);
                SS_SetAllChannelsFree();
                INGAME_speech_control.TARGET_REACHED = 1;
                if (current_bank_height >= 7) {
                    SS_PlaySoundFX("ANNE_CORRECT", 1);
                }
                current_bank_height = 0;
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 1) {
            if (SS_IsChannelReady(1, 8)) {
                INGAME_speech_control.TARGET_REACHED = 2;
                switch (start_championship_round) {
                case 0:
                    if (bank_amounts[0] >= 2500) {
                        SS_PlayStream("TARGET_2500", 1);
                    }
                    break;
                case 1:
                    if (bank_amounts[0] >= 10000) {
                        SS_PlayStream("TARGET_10000", 1);
                    }
                    break;
                case 2:
                    if (bank_amounts[0] >= 30000) {
                        SS_PlayStream("TARGET_30000", 1);
                    }
                    break;
                case 3:
                    if (bank_amounts[0] >= 125000) {
                        SS_PlayStream("TARGET_125000", 1);
                    }
                    break;
                default:
                    if (bank_amounts[0] >= 2500) {
                        SS_PlayStream("TARGET_2500", 1);
                    }
                    break;
                }
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 2 && round_number >= 6) {
            if (SS_IsChannelReady(1, 8)) {
                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                LIGHT_State = LIGHT_STUDIO_GREEN;
                INGAME_speech_control.TARGET_REACHED = 6;
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 2 && round_number < 6) {
            if (SS_IsChannelReady(1, 15)) {
                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                LIGHT_State = LIGHT_STUDIO_GREEN;
                SS_PlayStream("ANNE_END_OF_ROUND_17", 1);
                INGAME_speech_control.TARGET_REACHED = 3;
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 3 && round_number < 6) {
            if (Playing_Mpeg == 0) {
                Playing_Mpeg = 1;
            }
            if (SS_IsChannelReady(1, 8)) {
                ideal_total_y_offset = 2400;
                ideal_alpha = 128;
                if (status_of_fade == 1 && Playing_Mpeg == 1) {
                    temp = (int) (NuRandFloat() * 30.0f) + 1;
                    if (temp <= 15) {
                        strcpy(speech, "MPEG\\PAL\\FR_512\\VOTING\\VOTE1\\VOTING");
                    }
                    if (temp > 15) {
                        strcpy(speech, "MPEG\\PAL\\FR_512\\VOTING\\VOTE2\\VOTING");
                    }
                    time_of_sting = 0;

                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    SS_StopChannel(3);
                    SS_StopChannel(4);
                    sprintf(temp_name, "%d", temp);
                    strcat(speech, temp_name);
                    strcat(speech, ".PSS");
                    SS_PlayMPEG(speech);
                    INGAME_speech_control.TARGET_REACHED = 4;
                    ideal_alpha = 0;
                    Playing_Mpeg = 2;
                }
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 4) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("JBBANK_1", 1);
                INGAME_speech_control.TARGET_REACHED = 5;
                ideal_total_y_offset = 2400;
            }
        }

        if (round_number < 6 && INGAME_speech_control.TARGET_REACHED == 5 && Playing_Mpeg == 2 && status_of_fade == 2) {
            if (SS_IsChannelReady(1, 8)) {
                ideal_total_y_offset = 2400;

                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                LIGHT_State = LIGHT_STUDIO_RED;
                INGAME_speech_control.TARGET_REACHED = 6;
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 6) {
            if (round_number >= 6) {
                LIGHT_State = LIGHT_STUDIO_GREEN;
            } else {
                LIGHT_State = LIGHT_STUDIO_RED;
            }
            if (SS_IsChannelReady(1, 8)) {
                ANIM_Talking = -1;
                for (i = 0; i < 7; i++) {
                    newcontestant[i].voted_for = -1;
                }

                INGAME_speech_control.TARGET_REACHED = 0;

                jb_vote_intro = 0;

                if (round_number == 6) {
                    SS_game_state = HEAD_TO_HEAD;
                    SS_StopChannel(0);
                    SS_StopChannel(1);
                    SS_StopChannel(2);
                    LIGHT_State = LIGHT_STUDIO_GREEN;
                } else {
                    SS_game_state = JB_VOTE_INTRO;
                    LIGHT_State = LIGHT_STUDIO_RED;
                    Music_Playing = 1;
                    SS_PlayStream("TRACK_1", 0);
                    Music_Playing = 0;
                    whose_turn = 0;
                    increment_to_first_present_character_or_max(&whose_turn);
                }
            }
        }

        if (time_over_timer == 145) {
            if (whose_turn < 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 521;
                tph_camera_steps_total = 520;
                tph_camera_dest = camera_position[PANNING_POS3];
            }
            if (whose_turn >= 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 521;
                tph_camera_steps_total = 520;
                tph_camera_dest = camera_position[PANNING_POS4];
            }
        }

        if (INGAME_speech_control.TARGET_REACHED >= 4) {
            time_of_sting++;
        }
        if (time_of_sting == 1) {
            random_pan_b4vote = (int) (NuRandFloat() * 100.0f);

            if (random_pan_b4vote > 50) {
                ideal_camera_position = camera_position[TIME_TO_VOTE_OFF_1];
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
                camera_speed = NORMAL;

                tph_camera_steps = 205;
                tph_camera_steps_total = 204;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_2];
            }
            if (random_pan_b4vote <= 50) {
                ideal_camera_position = camera_position[TIME_TO_VOTE_OFF_2];
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
                camera_speed = NORMAL;

                tph_camera_steps = 205;
                tph_camera_steps_total = 204;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_1];
            }
        }
        if (time_of_sting == 170) {
            animate_timer = 1;
        }
        if (time_of_sting == 241) {
            LIGHT_Strobe = LIGHT_STUDIO_RED_BLACK;
            camera_speed = NORMAL;
            tph_camera_steps = 22;
            tph_camera_steps_total = 21;
            tph_camera_now = *ss_camera;
            tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_3];
        }
        break;

    // In one of four cases the announcer opens the votes
    case JB_VOTE_INTRO:
        if (jb_vote_intro == 0) {
            SI_temp = (int) (NuRandFloat() * 100.0f);
            if (SI_temp <= 25) {
                printf("\n\n JB vote intro b4 show_stats \n\n");
                SI_temp = (int) (NuRandFloat() * 99.0f) + 1;
                if (SI_temp <= 50) {
                    SS_PlayStream("JB_VOTE_1", 1);
                } else {
                    SS_PlayStream("JB_VOTE_2", 1);
                }
            }
            jb_vote_intro = 1;
        }

        if (jb_vote_intro == 1) {
            if (SS_IsChannelReady(1, 8)) {
                jb_vote_intro = 2;
            }
        }

        if (jb_vote_intro == 2) {
            SS_game_state = NEXT_CHARACTER_TO_VOTE;
        }
        break;

    // The camera goes to the next one who votes
    case NEXT_CHARACTER_TO_VOTE:
        camera_speed = NORMAL;

        tph_camera_steps = 45;
        tph_camera_steps_total = 44;
        tph_camera_now = ideal_camera_position;

        tph_camera_dest = camera_position[whose_turn + PLAYER1_INGAME];

        LIGHT_State = LIGHT_STUDIO_RED;
        SS_game_state = PREPARE_TO_VOTE;
        SS_standard_delay = 1;
        character_speech_clock = 1250;
        break;

    case PREPARE_TO_VOTE:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            voting_bar_timer = 25;

            if (newcontestant[whose_turn].fact->player_type == 1) {
                SS_game_state = HUMAN_VOTING;
            }

            if (newcontestant[whose_turn].fact->player_type == 2) {
                SS_game_state = AI_VOTING;
                newcontestant[whose_turn].fact->clock = 0;
            }
        }
        break;

    // The player votes with the button that stands beside a name
    case HUMAN_VOTING:
        {
            int no_of_votables = 0;
            int votables[6];

            for (i = 0; i < 7; i++) {
                if (newcontestant[i].fact->player_type && i != whose_turn) {
                    votables[no_of_votables] = i;
                    no_of_votables++;
                }
            }

            get_user_input(votables, no_of_votables);

            if (voting_bar_timer < 0) {
                if (no_of_votables == 2) {
                    if (pad0->paddata_db & 0x10) {
                        newcontestant[whose_turn].voted_for = votables[0];
                    }
                    if (pad0->paddata_db & 0x80) {
                        newcontestant[whose_turn].voted_for = votables[1];
                    }
                }
                if (no_of_votables == 3) {
                    if (pad0->paddata_db & 0x10) {
                        newcontestant[whose_turn].voted_for = votables[0];
                    }
                    if (pad0->paddata_db & 0x80) {
                        newcontestant[whose_turn].voted_for = votables[1];
                    }
                    if (pad0->paddata_db & 0x20) {
                        newcontestant[whose_turn].voted_for = votables[2];
                    }
                }
                if (no_of_votables == 4) {
                    if (pad0->paddata_db & 0x10) {
                        newcontestant[whose_turn].voted_for = votables[0];
                    }
                    if (pad0->paddata_db & 0x80) {
                        newcontestant[whose_turn].voted_for = votables[1];
                    }
                    if (pad0->paddata_db & 0x20) {
                        newcontestant[whose_turn].voted_for = votables[2];
                    }
                    if (pad0->paddata_db & 0x40) {
                        newcontestant[whose_turn].voted_for = votables[3];
                    }
                }
                if (no_of_votables == 5) {
                    if (pad0->paddata_db & 0x10) {
                        newcontestant[whose_turn].voted_for = votables[0];
                    }
                    if (pad0->paddata_db & 0x80) {
                        newcontestant[whose_turn].voted_for = votables[1];
                    }
                    if (pad0->paddata_db & 0x20) {
                        newcontestant[whose_turn].voted_for = votables[2];
                    }
                    if (pad0->paddata_db & 0x40) {
                        newcontestant[whose_turn].voted_for = votables[3];
                    }
                    if (pad0->paddata_db & 0x2000) {
                        newcontestant[whose_turn].voted_for = votables[4];
                    }
                }
                if (no_of_votables == 6) {
                    if (pad0->paddata_db & 0x10) {
                        newcontestant[whose_turn].voted_for = votables[0];
                    }
                    if (pad0->paddata_db & 0x80) {
                        newcontestant[whose_turn].voted_for = votables[1];
                    }
                    if (pad0->paddata_db & 0x20) {
                        newcontestant[whose_turn].voted_for = votables[2];
                    }
                    if (pad0->paddata_db & 0x40) {
                        newcontestant[whose_turn].voted_for = votables[3];
                    }
                    if (pad0->paddata_db & 0x2000) {
                        newcontestant[whose_turn].voted_for = votables[4];
                    }
                    if (pad0->paddata_db & 0x8000) {
                        newcontestant[whose_turn].voted_for = votables[5];
                    }
                }
            }
            character_speech_clock--;

            if (character_speech_clock <= 0) {
                strcpy(speech, "ANNE_TOOLONG_");

                do {
                    SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                } while (SI_temp == 6 || SI_temp == 1);
                sprintf(temp_name, "%d", SI_temp);
                strcat(speech, temp_name);
                printf("too long speech = %s\n", speech);
                SS_PlayStream(speech, 1);

                character_speech_clock = 1250;
            }

            if (newcontestant[whose_turn].voted_for != -1 && newcontestant[whose_turn].fact->animation != WRITING) {
                newcontestant[whose_turn].fact->clock = 0;
                valid_button_press = 1;
                SS_PlaySoundFX("ANNE_09", 1);

                voting_ideal_x_offset = 300;
            }

            if (newcontestant[whose_turn].fact->clock == 70 && newcontestant[whose_turn].fact->animation == WRITING) {
                voting_ideal_y_offset = 50;

                voting_name_y_offset = 50;

                valid_button_press = 0;
                whose_turn++;
                increment_to_first_present_character_or_max(&whose_turn);

                if (whose_turn == 7) {
                    SS_game_state = CALCULATE_WEAKEST_LINK;
                    SS_standard_delay = 120;

                    tph_camera_steps = 85;
                    tph_camera_steps_total = 84;
                    tph_camera_now = ideal_camera_position;
                    tph_camera_dest = camera_position[FACE_ALL];
                } else {
                    SS_game_state = NEXT_CHARACTER_TO_VOTE;
                    SS_standard_delay = 60;
                    printf("in HUMAN_VOTING next character\n");
                }
            }

            break;
        }

    // A computer contestant votes
    case AI_VOTING:
        if (newcontestant[whose_turn].fact->clock == 90) {
            voting_ideal_y_offset = 50;
            voting_ideal_x_offset = 300;
            voting_name_y_offset = 50;
            voting_x_offset = 300;
        }
        if (newcontestant[whose_turn].fact->clock == 90) {
            for (lp = 0; lp < 7; lp++) {
                if (newcontestant[lp].fact->player_type && lp != whose_turn) {
                    newcontestant[lp].voteable = 1;
                } else {
                    newcontestant[lp].voteable = 0;
                }
            }

            select_contestant_to_vote(whose_turn, round_number);

            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);
            if (whose_turn == 7) {
                SS_game_state = CALCULATE_WEAKEST_LINK;
                SS_standard_delay = 120;

                tph_camera_steps = 85;
                tph_camera_steps_total = 84;
                tph_camera_now = ideal_camera_position;
                tph_camera_dest = camera_position[FACE_ALL];
            } else {
                SS_game_state = NEXT_CHARACTER_TO_VOTE;
            }
        }

        voting_ideal_x_offset = 300;
        break;

    // Counts the votes. joint_weakest_links gets everybody who has the most
    case CALCULATE_WEAKEST_LINK:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            camera_speed = NORMAL;

            for (i = 0; i < 7; i++) {
                newcontestant[i].votes = 0;
            }

            // BUG: voted_for of a contestant who has left is -1, and this counts it in front of the table
            for (i = 0; i < 7; i++) {
                newcontestant[newcontestant[i].voted_for].votes++;
            }

            highest_votes = 0;
            for (i = 0; i < 7; i++) {
                if (newcontestant[i].votes > highest_votes) {
                    highest_votes = newcontestant[i].votes;
                }
            }
            number_of_joint_weakest_links = 0;
            for (i = 0; i < 7; i++) {
                if (newcontestant[i].votes == highest_votes) {
                    joint_weakest_links[number_of_joint_weakest_links] = i;
                    number_of_joint_weakest_links++;
                }
            }

            SS_standard_delay = 1;
            SS_game_state = SHOW_STATS;
            printf("CALCULATING WEAKEST LINK\n");
            JB_Pre_SHOW_STATS = 1;
        }
        break;

    // The announcer names the weakest and the strongest link of the round, and the one who banked most, while the
    // camera shows them. track_playing counts the steps
    case SHOW_STATS:
        fade_speed = 4;

        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            camera_speed = NORMAL;

            if (track_playing == 0) {
                begin_fade = 1;
                track_playing = 1;
            }

            if (track_playing == 1) {
                if (SS_IsChannelReady(1, 8)) {
                    if (begin_fade == 1) {
                        alpha_fade = 128;
                        begin_fade = 0;
                    }

                    ideal_alpha = 0;
                    ideal_camera_position = camera_position[weakest_link + PLAYER1_FULL];
                    whose_turn = weakest_link;
                    ss_camera->pos.x = ideal_camera_position.pos.x;
                    ss_camera->pos.y = ideal_camera_position.pos.y;
                    ss_camera->pos.z = ideal_camera_position.pos.z;
                    ss_camera->rot.x = ideal_camera_position.rot.x;
                    ss_camera->rot.y = ideal_camera_position.rot.y;
                    ss_camera->rot.z = ideal_camera_position.rot.z;

                    if (alpha_fade <= 0) {
                        strcpy(speech, "JB_WEAK_");
                        strcat(speech, newcontestant[whose_turn].fact->sound_bank);
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        track_playing = 2;
                    }
                }
            }

            if (track_playing == 2) {
                begin_fade = 1;
                track_playing = 3;
            }

            if (track_playing == 3) {
                if (SS_IsChannelReady(1, 8)) {
                    if (begin_fade == 1) {
                        alpha_fade = 128;
                        begin_fade = 0;
                    }

                    ideal_alpha = 0;
                    whose_turn = strongest_link;
                    ideal_camera_position = camera_position[strongest_link + PLAYER1_FULL];
                    ss_camera->pos.x = ideal_camera_position.pos.x;
                    ss_camera->pos.y = ideal_camera_position.pos.y;
                    ss_camera->pos.z = ideal_camera_position.pos.z;
                    ss_camera->rot.x = ideal_camera_position.rot.x;
                    ss_camera->rot.y = ideal_camera_position.rot.y;
                    ss_camera->rot.z = ideal_camera_position.rot.z;

                    if (alpha_fade <= 0) {
                        strcpy(speech, "JB_STRON_");
                        strcat(speech, newcontestant[whose_turn].fact->sound_bank);
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        track_playing = 4;
                    }
                }
            }

            if (track_playing == 4) {
                begin_fade = 1;
                track_playing = 5;
            }

            if (track_playing == 5) {
                if (SS_IsChannelReady(1, 8)) {
                    if (someone_banked == 1) {
                        if (bankmost_link == strongest_link) {
                            begin_fade = 0;
                        }

                        if (begin_fade == 1) {
                            alpha_fade = 128;
                            begin_fade = 0;
                        }

                        whose_turn = bankmost_link;
                        ideal_alpha = 0;
                        ideal_camera_position = camera_position[bankmost_link + PLAYER1_FULL];
                        ss_camera->pos.x = ideal_camera_position.pos.x;
                        ss_camera->pos.y = ideal_camera_position.pos.y;
                        ss_camera->pos.z = ideal_camera_position.pos.z;
                        ss_camera->rot.x = ideal_camera_position.rot.x;
                        ss_camera->rot.y = ideal_camera_position.rot.y;
                        ss_camera->rot.z = ideal_camera_position.rot.z;

                        if (alpha_fade <= 0) {
                            strcpy(speech, "JB_BANK_");
                            strcat(speech, newcontestant[whose_turn].fact->sound_bank);
                            printf("speech = %s\n", speech);
                            SS_PlayStream(speech, 1);
                            track_playing = 6;
                        }
                    } else {
                        track_playing = 6;
                    }
                }
            }

            if (track_playing == 6) {
                begin_fade = 1;
                track_playing = 7;
            }

            if (track_playing == 7) {
                if (SS_IsChannelReady(1, 8)) {
                    if (begin_fade == 1) {
                        alpha_fade = 128;
                        begin_fade = 0;
                    }

                    ideal_alpha = 0;
                    for (i = 0; i < 7; i++) {
                        newcontestant[i].fact->animation = REST;
                    }
                    SS_game_state = VOTING_OVER;
                    whose_turn = 0;
                    increment_to_first_present_character_or_max(&whose_turn);
                    track_playing = 0;

                    pan_camera = (int) (NuRandFloat() * 2.0f + 1.0f);

                    time_of_sting = 0;

                    if (pan_camera == 1) {
                        ideal_camera_position = camera_position[PANNING_ONE];
                        ss_camera->pos.x = ideal_camera_position.pos.x;
                        ss_camera->pos.y = ideal_camera_position.pos.y;
                        ss_camera->pos.z = ideal_camera_position.pos.z;
                        ss_camera->rot.x = ideal_camera_position.rot.x;
                        ss_camera->rot.y = ideal_camera_position.rot.y;
                        ss_camera->rot.z = ideal_camera_position.rot.z;
                    }
                    if (pan_camera == 2) {
                        ideal_camera_position = camera_position[PANNING_TWO];
                        ss_camera->pos.x = ideal_camera_position.pos.x;
                        ss_camera->pos.y = ideal_camera_position.pos.y;
                        ss_camera->pos.z = ideal_camera_position.pos.z;
                        ss_camera->rot.x = ideal_camera_position.rot.x;
                        ss_camera->rot.y = ideal_camera_position.rot.y;
                        ss_camera->rot.z = ideal_camera_position.rot.z;
                    }
                }
            }
        }

        if (pan_camera == 1) {
            tph_camera_steps = 461;
            tph_camera_steps_total = 460;
            tph_camera_now = camera_position[PANNING_ONE];
            tph_camera_dest = camera_position[PANNING_TWO];
            pan_camera = 0;
        }
        if (pan_camera == 2) {
            tph_camera_steps = 461;
            tph_camera_steps_total = 460;
            tph_camera_now = camera_position[PANNING_TWO];
            tph_camera_dest = camera_position[PANNING_ONE];
            pan_camera = 0;
        }
        break;

    // The host ends the voting
    case VOTING_OVER:
        time_of_sting++;
        fade_speed = 2;

        if (time_of_sting == 210) {
            camera_speed = NORMAL;
            tph_camera_steps = 17;
            tph_camera_steps_total = 16;
            tph_camera_now = *ss_camera;
            tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_3];
        }

        jb_vote_intro = 0;
        if (INGAME_speech_control.VOTING_OVER == 0) {
            if (SS_IsChannelReady(1, 8)) {
                temp_speech = (int) (NuRandFloat() * 10.0f) + 3;
                sprintf(temp_name, "%d", temp_speech);
                strcpy(speech, "JB_VOTE_");
                strcat(speech, temp_name);
                SS_PlayStream(speech, 1);
                INGAME_speech_control.VOTING_OVER = 1;
            }
        }

        if (INGAME_speech_control.VOTING_OVER == 1) {
            time_of_sting = 0;
            if (SS_IsChannelReady(1, 8)) {
                time_of_sting = 0;
                LIGHT_Strobe = LIGHT_STUDIO_RED_BLACK;
                SS_PlayStream("ANNE_VOTING_2", 1);
                INGAME_speech_control.VOTING_OVER = 2;
            }
        }

        jb_vote_intro = 0;

        if (INGAME_speech_control.VOTING_OVER == 2) {
            if (SS_IsChannelReady(1, 8)) {
                LIGHT_Strobe = LIGHT_STUDIO_NO_STROBE;
                SS_PlayStream("JBBANK_2", 1);
                INGAME_speech_control.VOTING_OVER = 3;
            }
        }

        if (INGAME_speech_control.VOTING_OVER == 3) {
            if (SS_IsChannelReady(1, 8)) {
                ANIM_Talking = -1;
                INGAME_speech_control.VOTING_OVER = 0;
                track_playing = 0;
                LIGHT_State = LIGHT_STUDIO_RED;
                SS_game_state = NEXT_CHARACTER_TO_REVEAL;

                tph_camera_steps = 35;
                tph_camera_steps_total = 34;
                tph_camera_now = *ss_camera;
                tph_camera_dest = camera_position[whose_turn + PLAYER1];

                SS_standard_delay = 75;

                camera_speed = NORMAL;
            }
        }
        break;

    // One after the other shows the vote
    case NEXT_CHARACTER_TO_REVEAL:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            tph_camera_steps = 45;
            tph_camera_steps_total = 44;
            tph_camera_now = ideal_camera_position;

            tph_camera_dest = camera_position[whose_turn + PLAYER1];
            SS_game_state = PREPARE_TO_REVEAL;
            SS_standard_delay = 1;
        }
        break;

    case PREPARE_TO_REVEAL:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            voting_bar_timer = 25;

            SS_game_state = VOTE_REVEAL;
            INGAME_speech_control.VOTE_REVEAL = 0;
        }
        break;

    // The contestant says who got the vote. After the last one either somebody is voted off, or the strongest link has
    // to decide
    case VOTE_REVEAL:
        if (newcontestant[whose_turn].fact->clock >= 70) {
            if (INGAME_speech_control.VOTE_REVEAL == 0) {
                strcpy(speech, "JBBANK_");
                strcat(speech, newcontestant[newcontestant[whose_turn].voted_for].fact->sound_bank);
                printf("speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                INGAME_speech_control.VOTE_REVEAL = 1;
            }
        }

        if (newcontestant[whose_turn].fact->clock == 95) {
            voting_ideal_y_offset = 50;
        }

        if (newcontestant[whose_turn].fact->clock == 110) {
            whose_turn++;
            increment_to_first_present_character_or_max(&whose_turn);
            INGAME_speech_control.VOTE_REVEAL = 0;
            if (whose_turn == 7) {
                if (number_of_joint_weakest_links == 1) {
                    SS_game_state = START_ABUSE;
                    camera_speed = SLOW;
                    speed_of_camera = 17;
                    SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                    if (SI_temp <= 75) {
                        number_of_contestants_to_abuse = 1;
                    } else {
                        number_of_contestants_to_abuse = 2;
                    }
                    if (abuse == 2) {
                        number_of_contestants_to_abuse = 2;
                    }
                    abuse_complete = 3;
                    voted_off_weakest_link = joint_weakest_links[0];
                    SS_standard_delay = 120;

                    tph_camera_steps = 45;
                    tph_camera_steps_total = 44;
                    tph_camera_now = ideal_camera_position;
                    tph_camera_dest = camera_position[FACE_ALL];
                } else {
                    SS_game_state = STRONGEST_LINK_DECIDES;

                    INGAME_speech_control.VOTE_REVEAL = -1;
                    SS_PlayStream("ANNE_VOTING_15", 1);
                    number_of_contestants_to_abuse = 1;
                    tph_camera_steps = 45;
                    tph_camera_steps_total = 44;
                    tph_camera_now = ideal_camera_position;
                    tph_camera_dest = camera_position[FACE_ALL];

                    SS_standard_delay = 180;
                    counter = 100;
                    begin_animation = 0;
                }
            } else {
                SS_game_state = NEXT_CHARACTER_TO_REVEAL;
                SS_standard_delay = 1;
            }
        }
        break;

    // A tie: the strongest link chooses among those who have the most votes
    case STRONGEST_LINK_DECIDES:
        whose_turn = strongest_link;

        initial_height = 880;
        initial_height2 = 896;

        if (INGAME_speech_control.VOTE_REVEAL == -1) {
            if (SS_IsChannelReady(1, 8)) {
                tph_camera_steps = 35;
                tph_camera_steps_total = 34;
                tph_camera_now = ideal_camera_position;
                tph_camera_dest = camera_position[strongest_link + PLAYER1];

                INGAME_speech_control.VOTE_REVEAL = 0;
                INGAME_speech_control.STRONGEST_LINK_DECIDES = 0;
                strongest_link_old_vote = newcontestant[strongest_link].voted_for;
            }
        }

        if (INGAME_speech_control.STRONGEST_LINK_DECIDES == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("ANNE_VOTING_16", 1);
                INGAME_speech_control.STRONGEST_LINK_DECIDES = 1;
            }
        }

        if (INGAME_speech_control.STRONGEST_LINK_DECIDES == 1) {
            if (SS_IsChannelReady(1, 8)) {
                INGAME_speech_control.STRONGEST_LINK_DECIDES = 2;
            }
        }
        if (INGAME_speech_control.STRONGEST_LINK_DECIDES == 2) {
            if (newcontestant[strongest_link].fact->player_type == 2) {
                if (counter == 60) {
                vote_again:
                    temp = (int) (NuRandFloat() * number_of_joint_weakest_links);

                    // seven tests for the same statement
                    if (temp == 0) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }
                    if (temp == 1) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }
                    if (temp == 2) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }
                    if (temp == 3) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }
                    if (temp == 4) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }
                    if (temp == 5) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }
                    if (temp == 6) {
                        voted_off_weakest_link = joint_weakest_links[temp];
                    }

                    newcontestant[strongest_link].voted_for = voted_off_weakest_link;

                    if (voted_off_weakest_link == strongest_link) {
                        goto vote_again;
                    }
                }

                counter--;

                if (counter == 0) {
                    newcontestant[strongest_link].fact->animation = PRESS_BUTTON;
                    newcontestant[strongest_link].fact->clock = 0;
                    begin_animation = 1;
                }

                if (begin_animation == 1) {
                    if (newcontestant[whose_turn].fact->clock == 54) {
                        strcpy(speech, "JBBANK_");
                        strcat(speech, newcontestant[newcontestant[whose_turn].voted_for].fact->sound_bank);
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        if (strongest_link_old_vote != newcontestant[strongest_link].voted_for) {
                            strongest_link_vote = -1;
                        } else {
                            strongest_link_vote = newcontestant[strongest_link].voted_for;
                        }
                    }

                    if (newcontestant[strongest_link].fact->status_of_animation == ANI_COMPLETE) {
                        newcontestant[strongest_link].fact->animation = REST;
                        voting_ideal_y_offset = 50;

                        SS_game_state = START_ABUSE;
                        camera_speed = SLOW;
                        speed_of_camera = 17;

                        number_of_contestants_to_abuse = 1;

                        INGAME_speech_control.STRONGEST_LINK_DECIDES = 0;
                        abuse_complete = 3;
                        SS_standard_delay = 120;

                        tph_camera_steps = 45;
                        tph_camera_steps_total = 44;
                        tph_camera_now = ideal_camera_position;

                        tph_camera_dest = camera_position[FACE_ALL];
                    }
                }
            }

            if (newcontestant[strongest_link].fact->player_type == 1) {
                if (begin_animation == 0) {
                    newcontestant[strongest_link].voted_for = -1;
                    voting_ideal_y_offset = 0;
                    voting_ideal_x_offset = 0;
                }

                number_of_joint_weakest_links = 0;
                for (i = 0; i < 7; i++) {
                    if (newcontestant[i].votes == highest_votes) {
                        joint_weakest_links[number_of_joint_weakest_links] = i;
                        number_of_joint_weakest_links++;
                    }
                }

                for (i = 0; i < number_of_joint_weakest_links; i++) {
                    if (joint_weakest_links[i] == strongest_link) {
                        joint_weakest_links[i] = -1;
                        number_of_joint_weakest_links--;
                    }
                }

                k = 0;

                for (i = 0; i < 7; i++) {
                    if (joint_weakest_links[i] != -1) {
                        new_joint_weakest_links[k] = joint_weakest_links[i];
                        k++;
                    }
                }

                get_user_input(new_joint_weakest_links, number_of_joint_weakest_links);

                if (newcontestant[whose_turn].voted_for == -1) {
                    if (number_of_joint_weakest_links == 1) {
                        if (pad0->paddata_db & 0x10) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[0];
                        }
                    }
                    if (number_of_joint_weakest_links == 2) {
                        if (pad0->paddata_db & 0x10) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[0];
                        }
                        if (pad0->paddata_db & 0x80) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[1];
                        }
                    }
                    if (number_of_joint_weakest_links == 3) {
                        if (pad0->paddata_db & 0x10) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[0];
                        }
                        if (pad0->paddata_db & 0x80) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[1];
                        }
                        if (pad0->paddata_db & 0x20) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[2];
                        }
                    }
                    if (number_of_joint_weakest_links == 4) {
                        if (pad0->paddata_db & 0x10) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[0];
                        }
                        if (pad0->paddata_db & 0x80) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[1];
                        }
                        if (pad0->paddata_db & 0x20) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[2];
                        }
                        if (pad0->paddata_db & 0x40) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[3];
                        }
                    }
                    if (number_of_joint_weakest_links == 5) {
                        if (pad0->paddata_db & 0x10) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[0];
                        }
                        if (pad0->paddata_db & 0x80) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[1];
                        }
                        if (pad0->paddata_db & 0x20) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[2];
                        }
                        if (pad0->paddata_db & 0x40) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[3];
                        }
                        if (pad0->paddata_db & 0x2000) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[4];
                        }
                    }
                    if (number_of_joint_weakest_links == 6) {
                        if (pad0->paddata_db & 0x10) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[0];
                        }
                        if (pad0->paddata_db & 0x80) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[1];
                        }
                        if (pad0->paddata_db & 0x20) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[2];
                        }
                        if (pad0->paddata_db & 0x40) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[3];
                        }
                        if (pad0->paddata_db & 0x2000) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[4];
                        }
                        if (pad0->paddata_db & 0x8000) {
                            newcontestant[whose_turn].voted_for = new_joint_weakest_links[5];
                        }
                    }
                }
                if (newcontestant[strongest_link].voted_for != -1 && begin_animation != 1) {
                    voted_off_weakest_link = newcontestant[strongest_link].voted_for;
                    newcontestant[strongest_link].fact->animation = PRESS_BUTTON;
                    newcontestant[strongest_link].fact->clock = 0;
                    begin_animation = 1;
                    SS_PlaySoundFX("ANNE_09", 1);
                }

                if (begin_animation == 1) {
                    if (newcontestant[strongest_link].fact->clock == 90) {
                        voting_ideal_y_offset = 50;
                        voting_ideal_x_offset = 300;
                    }

                    if (newcontestant[whose_turn].fact->clock == 54) {
                        strcpy(speech, "JBBANK_");
                        strcat(speech, newcontestant[newcontestant[whose_turn].voted_for].fact->sound_bank);
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        if (strongest_link_old_vote != newcontestant[strongest_link].voted_for) {
                            strongest_link_vote = -1;
                        } else {
                            strongest_link_vote = newcontestant[strongest_link].voted_for;
                        }
                    }

                    if (newcontestant[strongest_link].fact->status_of_animation == ANI_COMPLETE) {
                        newcontestant[strongest_link].fact->animation = REST;
                        SS_game_state = START_ABUSE;
                        camera_speed = SLOW;
                        speed_of_camera = 17;

                        number_of_contestants_to_abuse = 1;
                        INGAME_speech_control.STRONGEST_LINK_DECIDES = 0;
                        abuse_complete = 3;
                        SS_standard_delay = 120;

                        tph_camera_steps = 45;
                        tph_camera_steps_total = 44;
                        tph_camera_now = ideal_camera_position;

                        tph_camera_dest = camera_position[FACE_ALL];
                    }
                }
            }
        }
        break;

    // The host asks one or two of those who voted against the weakest link for their reasons, and then talks to the
    // weakest link. abuse_complete goes from 3 (choose whom to ask) over 2 (ask) and 1 (the weakest link) to 0
    case START_ABUSE:
        LIGHT_State = LIGHT_STUDIO_GREEN;

        if (abuse_countdown >= 60) {
            Music_Playing = 1;
            SS_PlayStream("TRACK32", 0);

            Music_Playing = 0;
        }

        abuse_countdown--;

        if (abuse_countdown == 0) {
            break;
        } else if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            camera_speed = NORMAL;

            if (abuse_complete == 3) {
                how_many_votes = 0;
                for (i = 0; i < 7; i++) {
                    if (newcontestant[i].voted_for == voted_off_weakest_link && newcontestant[i].fact->player_type) {
                        voted_for_weakest_link[how_many_votes] = i;
                        how_many_votes++;
                    }
                }

                temp = 0;
                SI_temp = voted_for_weakest_link[0];
                if (how_many_votes >= 3) {
                    for (i = 0; i < how_many_votes; i++) {
                        if (voted_for_weakest_link[i] == weakest_link) {
                            SI_temp = voted_for_weakest_link[i];
                            break;
                        } else if (newcontestant[voted_for_weakest_link[i]].questions_wrong > temp) {
                            temp = newcontestant[voted_for_weakest_link[i]].questions_wrong;
                            SI_temp = voted_for_weakest_link[i];
                        }
                    }

                    votee = SI_temp;
                } else if (how_many_votes == 2) {
                    temp = (int) (NuRandFloat() * 100.0f);
                    if (temp <= 50) {
                        votee = voted_for_weakest_link[0];
                    }
                    if (temp > 50) {
                        votee = voted_for_weakest_link[1];
                    }
                } else {
                    votee = voted_for_weakest_link[0];
                }
                abuse_complete = 2;
                begin_fade = 1;
            }

            if (abuse_complete == 2 && number_of_contestants_to_abuse) {
                if (begin_fade == 1) {
                    alpha_fade = 128;
                    begin_fade = 0;
                }

                ideal_alpha = 0;
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;

                abuse_complete = get_abuse_votees_of_weakest_link(votee);

                if (abuse_complete == 1 && number_of_contestants_to_abuse - 1 > 0) {
                    number_of_contestants_to_abuse--;
                    abuse_complete = 2;
                    old_votee = votee;

                    begin_fade = 1;
                    how_many_votes = 0;
                    for (i = 0; i < 7; i++) {
                        if (newcontestant[i].voted_for == voted_off_weakest_link
                                && newcontestant[i].fact->player_type) {
                            voted_for_weakest_link[how_many_votes] = i;
                            how_many_votes++;
                        }
                    }
                    temp = 0;
                    SI_temp = voted_for_weakest_link[0];

                    do {
                        if (how_many_votes >= 3) {
                            for (i = 0; i < how_many_votes; i++) {
                                if (votee != voted_for_weakest_link[i] && voted_for_weakest_link[i] == weakest_link) {
                                    SI_temp = voted_for_weakest_link[i];
                                    break;
                                } else if (votee != voted_for_weakest_link[i]
                                        && newcontestant[voted_for_weakest_link[i]].questions_wrong >= temp) {
                                    temp = newcontestant[voted_for_weakest_link[i]].questions_wrong;
                                    SI_temp = voted_for_weakest_link[i];
                                }
                            }

                            votee = SI_temp;
                        } else {
                            if (how_many_votes == 2) {
                                temp = (int) (NuRandFloat() * 100.0f);
                                if (temp <= 50) {
                                    votee = voted_for_weakest_link[0];
                                }
                                if (temp > 50) {
                                    votee = voted_for_weakest_link[1];
                                }
                                continue;
                            }
                            votee = voted_for_weakest_link[0];
                        }
                    } while (votee == old_votee);
                }
            }

            if (abuse_complete == 1 && begin_fade == 0) {
                printf("set fade vars\n");
                ideal_alpha = 128;
                begin_fade = 1;
                SI_temp = (int) (NuRandFloat() * 100.0f);
                if (newcontestant[voted_off_weakest_link].fact->player_type == 1 && (SI_temp < 33 || abuse == 2)) {
                    playing_abuse_mpeg = 1;
                } else {
                    playing_abuse_mpeg = 2;
                }
            }

            if (playing_abuse_mpeg == 1 && status_of_fade == 1) {
                SS_StopChannel(0);
                SS_StopChannel(1);
                SS_StopChannel(2);
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "JOSETTE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT1A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "PATRICK")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT2.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "GERARD")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT2A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "MARIE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT3A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "MAGGIE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT4.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "CAROLE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT4A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "ROBERT")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT5A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "CYRIL")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT6.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "SEBASTIEN")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT6A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "NICOLE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT7.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "GUILLAUME")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT7A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "BERNARD")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT8A.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "GAUTIER")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT1\\INSULT9.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "VIRGINIE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT11.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "DIANE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT12.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "EMMA")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT13.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "JEAN_MARC")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT16.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "JOCELYNE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT17.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "BRIGITTE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT19.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "CAROLINE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT20.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "ANTOINE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT21.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "WILLIAM")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT22.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "NATHALIE")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT23.PSS");
                }
                if (!strcmp(newcontestant[voted_off_weakest_link].fact->sound_bank, "FRANCOIS")) {
                    SS_PlayMPEG("MPEG\\PAL\\FR_512\\INSULT\\INSULT2\\INSULT24.PSS");
                }
                Music_Playing = 1;
                SS_PlayStream("TRACK_1", 0);
                Music_Playing = 0;
                playing_abuse_mpeg = 2;
            }

            if (abuse_complete == 1 && playing_abuse_mpeg == 2) {
                ideal_alpha = 0;
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
                abuse_complete = get_abuse_voted_off_weakest_link();
            }

            if (abuse_complete == 0) {
                if (SS_IsChannelReady(1, 8)) {
                    playing_abuse_mpeg = 0;
                    Playing_Mpeg = 0;
                    SS_standard_delay = 180;
                    track_playing = 0;
                    begin_fade = 0;
                    set_camera = 1;
                    SS_game_state = GOODBYE;

                    LIGHT_State = LIGHT_STUDIO_BLACK;
                    if (track_playing == 0) {
                        Music_Playing = 1;
                        SS_PlayStream("TRACK_2", 0);
                        Music_Playing = 0;
                        track_playing = 1;
                    }

                    begin_alpha = 65;
                    whose_turn = voted_off_weakest_link;
                }
            }
        }
        break;

    // SS_DrawCharacters() goes on to the walk of shame when the contestant is ready to go
    case GOODBYE:
        break;

    // The weakest link leaves and says something that fits the mood. Without a player left the game is over
    case WALK_OF_SHAME:
        if (set_camera == 1) {
            get_camera_speed();
            tph_camera_steps_total = tph_camera_steps - 1;
            tph_camera_now = *ss_camera;
            set_camera = 0;
        }

        if (INGAME_speech_control.WALK_OF_SHAME == 0) {
            if (newcontestant[voted_off_weakest_link].EMOTION_actual_perception_of_self_worth >= 128) {
                strcpy(speech, newcontestant[voted_off_weakest_link].fact->sound_bank);
                strcat(speech, "_BADLOSER");
                SS_PlayStream(speech, 1);
                INGAME_speech_control.WALK_OF_SHAME = 1;
            } else if (newcontestant[voted_off_weakest_link].EMOTION_actual_outward_emotion >= 128) {
                strcpy(speech, newcontestant[voted_off_weakest_link].fact->sound_bank);
                strcat(speech, "_ANGRY");
                SS_PlayStream(speech, 1);
                INGAME_speech_control.WALK_OF_SHAME = 1;
            } else {
                strcpy(speech, newcontestant[voted_off_weakest_link].fact->sound_bank);
                strcat(speech, "_GDLOSER");
                SS_PlayStream(speech, 1);
                INGAME_speech_control.WALK_OF_SHAME = 1;
            }
        }
        newcontestant[voted_off_weakest_link].ss_object.pos.z -= 0.001f;

        if (newcontestant[whose_turn].fact->status_of_animation == ANI_COMPLETE && begin_alpha > 0
                && newcontestant[whose_turn].fact->animation != REST) {
            newcontestant[whose_turn].fact->player_type = 0;
            ideal_alpha = 128;
            begin_alpha--;
            pan_camera = 1;
        }

        if (status_of_fade == 1 && pan_camera == 1) {
            if (whose_turn < 4) {
                ideal_camera_position = camera_position[WOS_PAN_RIGHT_ONE];
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
            }

            if (whose_turn >= 4) {
                ideal_camera_position = camera_position[WOS_PAN_LEFT_ONE];
                ss_camera->pos.x = ideal_camera_position.pos.x;
                ss_camera->pos.y = ideal_camera_position.pos.y;
                ss_camera->pos.z = ideal_camera_position.pos.z;
                ss_camera->rot.x = ideal_camera_position.rot.x;
                ss_camera->rot.y = ideal_camera_position.rot.y;
                ss_camera->rot.z = ideal_camera_position.rot.z;
            }

            draw_anne = 0;
            pan_camera = 2;
            tph_camera_now = *ss_camera;
        }

        if (pan_camera == 2) {
            tph_camera_steps = 361;
            tph_camera_steps_total = 360;

            if (whose_turn < 4) {
                tph_camera_dest = camera_position[WOS_PAN_RIGHT_TWO];
            }
            if (whose_turn >= 4) {
                tph_camera_dest = camera_position[WOS_PAN_LEFT_TWO];
            }
            pan_camera = 0;

            ideal_alpha = 0;
        }

        if (newcontestant[whose_turn].fact->status_of_animation == ANI_COMPLETE
                && INGAME_speech_control.WALK_OF_SHAME == 1 && begin_alpha == 0) {
            if (SS_IsChannelReady(1, 8)) {
                ideal_alpha = 128;
                ideal_alpha = 128;
                for (i = 0; i < 7; i++) {
                    if (newcontestant[i].fact->player_type == 1) {
                        human_left = 1;
                    } else {
                        human_left = 0;
                    }
                    if (human_left == 1) {
                        break;
                    }
                }
                if (human_left == 0 && status_of_fade == 1) {
                    SI_WALK_FADE = 0;

                    for (SI_temp = 0; SI_temp < 48; SI_temp++) {
                        SS_StopChannel(SI_temp);
                    }

                    if (demo_mode == 1) {
                        exit_of_demo = 1;
                        show_credits = 1;
                    } else {
                        SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;
                        current_bank_height = 0;
                        show_credits = 0;
                        game_mode = SINGLE_PLAYER;
                    }

                    alpha_fade = 128;
                } else if (status_of_fade == 1) {
                    draw_anne = 1;
                    SS_game_state = NEXT_ROUND;
                    Playing_Mpeg = 0;

                    animation_finished = 0;

                    calc_bbc_links();
                    track_playing = 0;
                }
            }
        }
        break;

    // The strongest link begins the next round
    case NEXT_ROUND:
        INGAME_speech_control.BANK = 0;
        INGAME_speech_control.character_introduction = 0;
        INGAME_speech_control.CORRECT = 0;
        INGAME_speech_control.REVEAL_ANSWERS = 0;
        INGAME_speech_control.STRONGEST_LINK_DECIDES = 0;
        INGAME_speech_control.START_THE_CLOCK = 0;
        INGAME_speech_control.TARGET_REACHED = 0;
        INGAME_speech_control.TIME_OVER = 0;
        INGAME_speech_control.VOTE_REVEAL = 0;
        INGAME_speech_control.VOTING_OVER = 0;
        INGAME_speech_control.WALK_OF_SHAME = 0;
        INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
        INGAME_speech_control.WRONG = 0;
        round_number++;
        round_intro = 0;
        Playing_Mpeg = 0;
        SS_standard_delay = 0;
        SS_game_state = LETS_PLAY;
        SS_StopChannel(0);
        SS_StopChannel(1);
        track_playing = 0;
        whose_turn = strongest_link;
        camera_speed = NORMAL;
        next_round = 1;

        if (strongest_link < 3) {
            ideal_camera_position = camera_position[PANNING_POS2];
            ss_camera->pos.x = ideal_camera_position.pos.x;
            ss_camera->pos.y = ideal_camera_position.pos.y;
            ss_camera->pos.z = ideal_camera_position.pos.z;
            ss_camera->rot.x = ideal_camera_position.rot.x;
            ss_camera->rot.y = ideal_camera_position.rot.y;
            ss_camera->rot.z = ideal_camera_position.rot.z;
            tph_camera_now = *ss_camera;
            tph_camera_steps = 371;
            tph_camera_steps_total = 370;
            tph_camera_dest = camera_position[PANNING_POS1];
        }

        if (strongest_link >= 3) {
            ideal_camera_position = camera_position[PANNING_POS1];
            ss_camera->pos.x = ideal_camera_position.pos.x;
            ss_camera->pos.y = ideal_camera_position.pos.y;
            ss_camera->pos.z = ideal_camera_position.pos.z;
            ss_camera->rot.x = ideal_camera_position.rot.x;
            ss_camera->rot.y = ideal_camera_position.rot.y;
            ss_camera->rot.z = ideal_camera_position.rot.z;
            tph_camera_now = *ss_camera;
            tph_camera_steps = 371;
            tph_camera_steps_total = 370;
            tph_camera_dest = camera_position[PANNING_POS2];
        }
        break;

    // The two who are left play against each other. They get the places 2 and 4
    case HEAD_TO_HEAD:
        ans_ideal_x_offset_comp = 3840;

        no_time_limit = 1;
        round_number = 7;
        player1_correct = 0;
        player2_correct = 0;

        SS_NuRndrRect2di(1376, total_y_offset + 2880, 8192, 512, 0x80808080, toms_material[43]);
        // game_text[89] is the euro sign
        FONT_WriteNumberStringFlash(total_banked, game_text[89], 18, 5120, total_y_offset + 2976, 0x8080807F, CENTRE);

        if (INGAME_speech_control.TARGET_REACHED == 0) {
            INGAME_speech_control.TARGET_REACHED = 2;
        }

        if (INGAME_speech_control.TARGET_REACHED == 2) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("ANNE_END_OF_ROUND_18", 1);
                INGAME_speech_control.TARGET_REACHED = 3;
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 3) {
            if (SS_IsChannelReady(1, 8)) {
                calc_bbc_links();
                current_bank_height = 0;

                increment_to_first_present_character_or_max(&whose_turn);
                INGAME_speech_control.TARGET_REACHED = 4;
                answer_highlighted = 0;

                SS_standard_delay = 150;
                countdown1 = -1;
                countdown2 = -1;
                temp2 = (int) (NuRandFloat() * 2.0f);
                voting_ideal_y_offset = 0;
                who_starts_ideal_x_offset = 0;
                SS_StopChannel(0);
                SS_StopChannel(1);
                SS_StopChannel(2);
                begin_fade = 1;
                ideal_alpha = 128;
                ideal_total_y_offset = 2400;
            }
        }

        if (INGAME_speech_control.TARGET_REACHED == 4 && status_of_fade == 1) {
            newcontestant_struct temp_player;

            SS_StopChannel(0);
            SS_StopChannel(1);
            SS_StopChannel(2);
            SS_StopChannel(3);
            SS_StopChannel(4);
            SI_temp = (int) (NuRandFloat() * 100.0f) + 1;    // not used: there is only one film
            SS_PlayMPEG("MPEG\\PAL\\FR_512\\H2H1.PSS");
            INGAME_speech_control.BANK = 0;
            ideal_alpha = 0;

            for (i = 0; i < 7; i++) {
                if (newcontestant[i].fact->player_type) {
                    temp_player = newcontestant[i];
                    newcontestant[i] = newcontestant[0];
                    newcontestant[0] = temp_player;
                    break;
                }
            }

            for (i = 6; i >= 0; i--) {
                if (newcontestant[i].fact->player_type) {
                    temp_player = newcontestant[i];
                    newcontestant[i] = newcontestant[6];
                    newcontestant[6] = temp_player;
                    break;
                }
            }

            temp_player = newcontestant[0];
            newcontestant[0] = newcontestant[2];
            newcontestant[2] = temp_player;

            temp_player = newcontestant[6];
            newcontestant[6] = newcontestant[4];
            newcontestant[4] = temp_player;

            calc_bbc_links();

            Music_Playing = 1;
            SS_PlayStream("TRACK_H2H", 0);
            Music_Playing = 0;

            INGAME_speech_control.TARGET_REACHED = 0;
            SS_game_state = WHO_STARTS_IN_HEAD_TO_HEAD;

            character_speech_clock = 1250;

            voting_name_y_offset = 50;
            voting_ideal_y_offset = 60;
            who_starts_ideal_x_offset = 300;
            who_starts_x_offset = 300;
        }
        break;

    // The strongest link says who begins
    case WHO_STARTS_IN_HEAD_TO_HEAD:
        ideal_alpha = 0;
        camera_speed = NORMAL;

        if (status_of_fade == 2) {
            voting_ideal_y_offset = 0;
            who_starts_ideal_x_offset = 0;
        }

        character_speech_clock--;

        if (character_speech_clock <= 0 && INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD > 0 && h2h_speech == 0) {
            if (SS_IsChannelReady(1, 8)) {
                strcpy(speech, "ANNE_TOOLONG_");

                do {
                    SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                } while (SI_temp == 6 || SI_temp == 1);
                sprintf(temp_name, "%d", SI_temp);
                strcat(speech, temp_name);
                printf("too long speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                character_speech_clock = 1250;
            }
        }

        if (INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("ANNE_STRONGEST_LINK_DECIDES", 1);
                INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 1;
            }
        }

        if (INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD == 1) {
            if (SS_IsChannelReady(1, 8)) {
                INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 2;
            }
        }
        if (newcontestant[strongest_link].fact->player_type == 1) {
            ideal_camera_position = camera_position[strongest_link + PLAYER1_INGAME];
        }
        if (newcontestant[strongest_link].fact->player_type == 2) {
            ideal_camera_position = camera_position[strongest_link + PLAYER1_COMPUTER];
        }

        ss_camera->pos.x = ideal_camera_position.pos.x;
        ss_camera->pos.y = ideal_camera_position.pos.y;
        ss_camera->pos.z = ideal_camera_position.pos.z;
        ss_camera->rot.x = ideal_camera_position.rot.x;
        ss_camera->rot.y = ideal_camera_position.rot.y;
        ss_camera->rot.z = ideal_camera_position.rot.z;

        whose_turn = strongest_link;

        if (newcontestant[strongest_link].fact->player_type == 1) {
            SS_NuRndrRect2di((who_starts_x_offset + 430) * 16, 1280, 4096, 512, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di((who_starts_x_offset + 440) * 16, 1328, 352, 176, 0.75f, 0.0f, 1.0f, 1.0f, 0x80808080,
                    toms_material[34]);

            // "Garder la main"
            FONT_WriteStringFlash(game_text[80], 16, (who_starts_x_offset + 480) * 16, 1344, 0x80808080, LEFT_JUSTIFY);

            SS_NuRndrRect2di((who_starts_x_offset + 430) * 16, 1632, 4096, 512, 0x80808080, toms_material[37]);

            SS_NuRndrRectUV2di((who_starts_x_offset + 440) * 16, 1680, 352, 176, 0.5f, 0.0f, 0.75f, 1.0f, 0x80808080,
                    toms_material[34]);

            // "Laisser la main"
            FONT_WriteStringFlash(game_text[81], 16, (who_starts_x_offset + 480) * 16, 1696, 0x80808080, LEFT_JUSTIFY);

            // h2h_pressed keeps the two answers apart: 10 none yet, 11 to go first, 9 to go second
            if (((pad0->paddata_db & 0x10) || countdown1 >= 0) && h2h_pressed >= 10) {
                h2h_pressed = 11;

                voting_ideal_y_offset = 60;
                who_starts_ideal_x_offset = 300;

                if (answer_hh_x_offset < answer_hh_ideal_x_offset) {
                    answer_hh_x_offset += 30;
                }
                if (answer_hh_x_offset > answer_hh_ideal_x_offset) {
                    answer_hh_x_offset -= 30;
                }
                SS_NuRndrRect2di((answer_hh_x_offset + 270) * 16, 1984, 6912, 512, 0x80808080, toms_material[37]);

                // "Je garde la main"
                FONT_WriteStringFlash(game_text[82], 16, (answer_hh_x_offset + 280) * 16, 2048, 0x80808080,
                        LEFT_JUSTIFY);

                if (h2h_speech == 0) {
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_H2H1");
                    SS_PlayStream(speech, 3);

                    SS_PlaySoundFX("ANNE_MENU05", 2);

                    Music_Playing = 1;
                    SS_PlayStream("TRACK_H2H", 0);
                    Music_Playing = 0;

                    h2h_speech = 1;
                    ANIM_Talking = whose_turn;
                }

                if (SS_IsChannelReady(3, 8)) {
                    ANIM_Talking = -1;
                }

                if (countdown1 == -1) {
                    countdown1 = 100;
                    answer_hh_ideal_x_offset = 0;
                }

                if (countdown1 == 40) {
                    answer_hh_ideal_x_offset = 400;
                }
                if (countdown1 == 0) {
                    head_to_head_player1 = strongest_link;
                    for (i = 0; i < 7; i++) {
                        if (i != strongest_link && newcontestant[i].fact->player_type) {
                            head_to_head_player2 = i;
                        }
                    }
                    ANIM_Talking = -1;
                    SS_standard_delay = 5;
                    SS_game_state = LIGHTS_FOR_FINAL_ROUND;
                    whose_turn = head_to_head_player1;
                    INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
                }
                countdown1--;
            }

            if (((pad0->paddata_db & 0x80) || countdown2 >= 0) && h2h_pressed <= 10) {
                h2h_pressed = 9;

                voting_ideal_y_offset = 60;
                who_starts_ideal_x_offset = 300;

                if (answer_hh_x_offset < answer_hh_ideal_x_offset) {
                    answer_hh_x_offset += 30;
                }
                if (answer_hh_x_offset > answer_hh_ideal_x_offset) {
                    answer_hh_x_offset -= 30;
                }
                SS_NuRndrRect2di((answer_hh_x_offset + 270) * 16, 1984, 6912, 512, 0x80808080, toms_material[37]);

                // "Je laisse la main"
                FONT_WriteStringFlash(game_text[83], 16, (answer_hh_x_offset + 280) * 16, 2048, 0x80808080,
                        LEFT_JUSTIFY);

                if (h2h_speech == 0) {
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_H2H2");
                    SS_PlayStream(speech, 3);
                    SS_PlaySoundFX("ANNE_MENU05", 2);
                    Music_Playing = 1;
                    SS_PlayStream("TRACK_H2H", 0);
                    Music_Playing = 0;
                    h2h_speech = 1;
                    ANIM_Talking = whose_turn;
                }

                if (SS_IsChannelReady(3, 8)) {
                    ANIM_Talking = -1;
                }
                if (countdown2 == -1) {
                    countdown2 = 100;
                    answer_hh_ideal_x_offset = 0;
                }

                if (countdown2 == 40) {
                    answer_hh_ideal_x_offset = 400;
                }
                if (countdown2 == 0) {
                    head_to_head_player2 = strongest_link;
                    for (i = 0; i < 7; i++) {
                        if (i != strongest_link && newcontestant[i].fact->player_type) {
                            head_to_head_player1 = i;
                        }
                    }
                    ANIM_Talking = -1;
                    SS_standard_delay = 5;
                    SS_game_state = LIGHTS_FOR_FINAL_ROUND;
                    whose_turn = head_to_head_player1;
                    INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
                }
                countdown2--;
            }
        }

        if (newcontestant[strongest_link].fact->player_type == 2
                && INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD == 2) {
            voting_ideal_y_offset = 60;

            if (temp2 == 0) {
                if (h2h_speech == 0) {
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_H2H1");
                    SS_PlayStream(speech, 3);
                    h2h_speech = 1;
                    ANIM_Talking = whose_turn;
                    SS_PlaySoundFX("ANNE_MENU05", 2);
                    Music_Playing = 1;
                    SS_PlayStream("TRACK_H2H", 0);
                    Music_Playing = 0;
                }

                if (SS_IsChannelReady(3, 8)) {
                    ANIM_Talking = -1;
                }
                if (SS_standard_delay) {
                    SS_standard_delay--;
                } else {
                    h2h_speech = 0;
                    ANIM_Talking = -1;
                    head_to_head_player1 = strongest_link;
                    for (i = 0; i < 7; i++) {
                        if (i != strongest_link && newcontestant[i].fact->player_type) {
                            head_to_head_player2 = i;
                        }
                    }
                    SS_standard_delay = 5;
                    SS_game_state = LIGHTS_FOR_FINAL_ROUND;
                    whose_turn = head_to_head_player1;
                    INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
                }
            } else {
                if (h2h_speech == 0) {
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_H2H2");

                    SS_PlayStream(speech, 3);

                    SS_PlaySoundFX("ANNE_MENU05", 2);
                    h2h_speech = 1;
                    ANIM_Talking = whose_turn;
                    Music_Playing = 1;
                    SS_PlayStream("TRACK_H2H", 0);
                    Music_Playing = 0;
                }

                if (SS_IsChannelReady(3, 8)) {
                    ANIM_Talking = -1;
                }
                if (SS_standard_delay) {
                    SS_standard_delay--;
                } else {
                    h2h_speech = 0;
                    ANIM_Talking = -1;
                    head_to_head_player2 = strongest_link;
                    for (i = 0; i < 7; i++) {
                        if (i != strongest_link && newcontestant[i].fact->player_type) {
                            head_to_head_player1 = i;
                        }
                    }
                    SS_standard_delay = 1;
                    SS_game_state = LIGHTS_FOR_FINAL_ROUND;
                    whose_turn = head_to_head_player1;
                    INGAME_speech_control.WHO_STARTS_IN_HEAD_TO_HEAD = 0;
                }
            }
        }
        break;

    // A jingle while the lights change
    case LIGHTS_FOR_FINAL_ROUND:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            h2h_pressed = 10;

            if (temp_sting != 5021) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 31;
                tph_camera_steps_total = 30;
                tph_camera_dest = camera_position[FACE_ALL];
                SS_StopChannel(1);
                SS_PlayStream("STING_H2H", 2);
                temp_sting = 5021;
            }

            if (SS_IsChannelReady(2, 1) && temp_sting == 5021) {
                SS_game_state = PREPARE_QUESTION_FOR_HEAD_TO_HEAD;

                INGAME_speech_control.BANK = 0;
                SS_StopChannel(2);
                SS_StopChannel(3);
                Music_Playing = 1;
                SS_PlayStream("TRACK_H2H", 0);
                Music_Playing = 0;
                temp_sting = 0;
            }
        }
        break;

    // The next question of the head to head, five for each. The game is decided when one can't catch up any more
    case PREPARE_QUESTION_FOR_HEAD_TO_HEAD:
        ideal_hh_name_x_offset = 0;
        ideal_hh_icons_x_offset = 0;

        draw_banks_clock = 0;
        question_count++;

        if (question_count % 2 == 0) {
            player_no = 2;
        } else {
            player_no = 1;
        }
        if (player_no == 1) {
            round_no_head++;
        }
        SS_game_state = PREPARE_FOR_NEW_CONTESTANT;

        if (question_count >= 6) {
            player1_correct = 0;
            player2_correct = 0;

            for (i = 0; i < 5; i++) {
                if (player1[i] == 1) {
                    player1_correct++;
                }
                if (player2[i] == 1) {
                    player2_correct++;
                }
            }
            printf("player_1 correct = %d\n", player1_correct);
            printf("player_2 correct = %d\n\n", player2_correct);

            if (question_count == 6) {
                player1_num_could_get = 2;
                player2_num_could_get = 3;
                if (player2_num_could_get + player2_correct < player1_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
                if (player1_num_could_get + player1_correct < player2_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
            }

            if (question_count == 7) {
                player1_num_could_get = 2;
                player2_num_could_get = 2;
                if (player1_num_could_get + player1_correct < player2_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
                if (player2_num_could_get + player2_correct < player1_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
            }

            if (question_count == 8) {
                player1_num_could_get = 1;
                player2_num_could_get = 2;
                if (player1_num_could_get + player1_correct < player2_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
                if (player2_num_could_get + player2_correct < player1_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
            }

            if (question_count == 9) {
                player1_num_could_get = 1;
                player2_num_could_get = 1;
                if (player1_num_could_get + player1_correct < player2_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
                if (player2_num_could_get + player2_correct < player1_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
            }

            if (question_count == 10) {
                player1_num_could_get = 0;
                player2_num_could_get = 1;
                if (player1_num_could_get + player1_correct < player2_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
                if (player2_num_could_get + player2_correct < player1_correct) {
                    SS_game_state = HEAD_TO_HEAD_RESULT;
                    ideal_hh_name_x_offset = 4000;
                    ideal_hh_icons_x_offset = 8000;
                }
            }
        }
        break;

    // The winner, or a tie
    case HEAD_TO_HEAD_RESULT:
        if (player1_correct == player2_correct) {
            if (whose_turn2 < 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 101;
                tph_camera_steps_total = 100;
                tph_camera_dest = camera_position[SUDDEN_DEATH_LEFT];
            }
            if (whose_turn2 >= 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 101;
                tph_camera_steps_total = 100;
                tph_camera_dest = camera_position[SUDDEN_DEATH_RIGHT];
            }

            if (SS_IsChannelReady(1, 8)) {
                SS_StopChannel(1);
                SS_StopChannel(2);
                SS_StopChannel(3);
                SS_StopChannel(4);
                SS_PlayStream("ANNE_SUDDEN_DEATH_RULES_STING", 1);
                SS_game_state = SUDDEN_DEATH;

                SS_standard_delay = 240;
                sudden_death_rules = 1;
                sudden_death_count = 0;
            }
        }

        if (player1_correct > player2_correct) {
            player_wins_sequence(head_to_head_player1, head_to_head_player2, ss_camera);
        }

        if (player2_correct > player1_correct) {
            player_wins_sequence(head_to_head_player2, head_to_head_player1, ss_camera);
        }
        break;

    // The host explains how the tie is broken: pairs of questions until one is right and the other wrong
    case SUDDEN_DEATH:
        sudden_death_count++;

        if (sudden_death_count == 135) {
            if (whose_turn2 < 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 1001;
                tph_camera_steps_total = 1000;
                tph_camera_dest = camera_position[SUDDEN_DEATH_RIGHT];
            }
            if (whose_turn2 >= 4) {
                tph_camera_now = *ss_camera;
                tph_camera_steps = 1201;
                tph_camera_steps_total = 1200;
                tph_camera_dest = camera_position[SUDDEN_DEATH_LEFT];
            }
        }

        if (sudden_death_count == 790) {
            camera_speed = NORMAL;
            tph_camera_steps = 22;
            tph_camera_steps_total = 21;
            tph_camera_now = *ss_camera;
            tph_camera_dest = camera_position[TIME_TO_VOTE_OFF_3];
            Music_Playing = 1;
            SS_PlayStream("TRACK_H2H", 0);
            Music_Playing = 0;
        }

        round_number = 8;
        draw_banks_clock = 0;
        player1_correct = 0;
        player2_correct = 0;

        if (sudden_death_rules == 1) {
            if (SS_IsChannelReady(1, 8)) {
                sudden_death_rules = 0;
            }
        }

        if (sudden_death_rules == 0) {
            question_count = 10;
            answer_highlighted = 0;
            round_no_head = 0;

            for (i = 0; i < 5; i++) {
                player1[i] = 0;
                player2[i] = 0;
            }

            SS_game_state = PREPARE_SPEECH_FOR_SUDDEN_DEATH;
            camera_speed = NORMAL;
            sudden_death_anne_speech = 0;
            SS_standard_delay = 50;
        }
        break;

    // Before the second question of a pair the host says what depends on it
    case PREPARE_SPEECH_FOR_SUDDEN_DEATH:
        if (sudden_death_anne_speech == 0) {
            question_count++;

            if (question_count % 2 == 0) {
                player_no = 2;
            } else {
                player_no = 1;
            }
            if (player_no == 1) {
                round_no_head++;
            }

            sudden_death_anne_speech = 1;
        }

        if (player_no == 2 && sudden_death_anne_speech == 1) {
            if (SS_IsChannelReady(1, 8)) {
                strcpy(speech, newcontestant[head_to_head_player2].fact->sound_bank);
                strcat(speech, "_1");
                SS_PlaySoundFX(speech, 1);
                sudden_death_anne_speech = 2;
            }
        } else if (player_no == 2 && sudden_death_anne_speech == 2) {
            if (SS_IsChannelReady(1, 8)) {
                if (player1[round_no_head - 1] != 1) {
                    SS_PlayStream("ANNE_ANSWER_CORRECT_TO_WIN", 1);
                } else {
                    SS_PlayStream("ANNE_ANSWER_TO_REMAIN_IN_GAME", 1);
                }
                sudden_death_anne_speech = 3;
            }
        } else if (sudden_death_anne_speech == 3 && player_no == 2) {
            if (SS_IsChannelReady(1, 8)) {
                SS_game_state = PREPARE_QUESTION_FOR_SUDDEN_DEATH;
                sudden_death_anne_speech = 0;
            }
        } else if (player_no != 2) {
            SS_game_state = PREPARE_QUESTION_FOR_SUDDEN_DEATH;
            sudden_death_anne_speech = 0;
        }
        break;

    // Before each new pair the answers so far are counted
    case PREPARE_QUESTION_FOR_SUDDEN_DEATH:
        if (round_no_head == 3) {
            round_no_head = 1;
            player1_correct = 0;
            player2_correct = 0;
        }

        if (player_no == 1) {
            for (i = 0; i < 5; i++) {
                if (player1[i] == 1) {
                    player1_correct++;
                }
                if (player2[i] == 1) {
                    player2_correct++;
                }
            }
            SS_game_state = SUDDEN_DEATH_RESULT;
        } else {
            SS_game_state = PREPARE_FOR_NEW_CONTESTANT;
        }
        break;

    case SUDDEN_DEATH_RESULT:
        if (player1_correct == player2_correct) {
            SS_game_state = PREPARE_FOR_NEW_CONTESTANT;
            for (i = 0; i < 5; i++) {
                player1[i] = 0;
                player2[i] = 0;
            }
        }

        if (player1_correct > player2_correct) {
            player_wins_sequence(head_to_head_player1, head_to_head_player2, ss_camera);
            ideal_hh_name_x_offset = 4000;
        }

        if (player2_correct > player1_correct) {
            player_wins_sequence(head_to_head_player2, head_to_head_player1, ss_camera);
            ideal_hh_name_x_offset = 4000;
        }
        break;

    // The end of a tournament: a film for the sum that was won
    case COMPLETED_GAME:
        if (Playing_Mpeg == 0) {
            ideal_alpha = 128;
            Playing_Mpeg = 1;
        }
        if (Playing_Mpeg == 1 && status_of_fade == 1) {
            for (SI_temp = 0; SI_temp < 48; SI_temp++) {
                SS_StopChannel(SI_temp);
            }

            Playing_Mpeg = 0;

            if (total_banked == 1000000) {
                SS_PlayMPEG("MPEG\\PAL\\FR_512\\OUTRO.PSS");
            } else if (total_banked < 500000) {
                SS_PlayMPEG("MPEG\\PAL\\FR_512\\CHAMP1.PSS");
            } else {
                SS_PlayMPEG("MPEG\\PAL\\FR_512\\CHAMP2.PSS");
            }
            ideal_alpha = 0;
            SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;
            show_credits = 1;
            game_clock = -1;
        }
        break;

    default:
        break;
    }

    // Without a pad the game goes to the pause menu, except for a demo
    if (CONTROL_No_Pad == 1) {
        if (demo_mode == 0) {
            SS_NuRndrRect2di(1088, 432, 8320, 512, 0x80808080, toms_material[6]);
            // "Insérez une manette dans le port de manette N°1"
            FONT_WriteStringFlash(game_text[85], 16, 5216, 480, 0x80808080, CENTRE);
        }

        if (demo_mode == 0 && SS_game_state != PAUSE_MENU && status_of_fade == 2) {
            SS_PlaySoundFX("ANNE_MENU08", 1);
            store_SS_game_state = SS_game_state;
            SS_game_state = PAUSE_MENU;
            triggered_this_frame = 1;
            pause_option = 0;
            confirm = 0;
        }

        if (demo_mode == 0 && SS_game_state == PAUSE_MENU && status_of_fade == 2) {
            SS_PlaySoundFX("ANNE_MENU08", 1);
            pause_option = 0;
            confirm = 0;
        }
    }

    // The demo: any button but the direction pad ends it
    if (demo_mode == 1) {
        demo_flash++;

        if (demo_flash > 40 && exit_of_demo == 0) {
            FONT_WriteStringFlash(game_text[84], 25, 5088, 1344, 0x80000000, CENTRE);    // "MODE DEMO"
            FONT_WriteStringFlash(game_text[84], 25, 5088, 1376, 0x80000000, CENTRE);    // "MODE DEMO"
            FONT_WriteStringFlash(game_text[84], 25, 5152, 1344, 0x80000000, CENTRE);    // "MODE DEMO"
            FONT_WriteStringFlash(game_text[84], 25, 5152, 1376, 0x80000000, CENTRE);    // "MODE DEMO"
            FONT_WriteStringFlash(game_text[84], 25, 5120, 1360, 0x80808080, CENTRE);    // "MODE DEMO"
        }
        if (demo_flash > 80) {
            demo_flash = 0;
        }

        if ((pad0->paddata_db & 0x10) || (pad0->paddata_db & 0x80) || (pad0->paddata_db & 0x20)
                || (pad0->paddata_db & 0x40) || (pad0->paddata_db & 0x800) || (pad0->paddata_db & 0x100)
                || (pad0->paddata_db & 8) || (pad0->paddata_db & 2) || (pad0->paddata_db & 4)
                || (pad0->paddata_db & 1)) {
            exit_of_demo = 1;
            ideal_alpha = 128;
        }

        if (exit_of_demo == 1) {
            ideal_clock_x_offset = 2400;
            ideal_bank_x_offset = 2400;
            nq_ideal_y_offset = 200;
            ans_ideal_x_offset = 3840;
            ans_ideal_x_offset_comp = 3840;
            ideal_alpha = 128;
            if (status_of_fade == 1) {
                for (SI_temp = 0; SI_temp < 48; SI_temp++) {
                    SS_StopChannel(SI_temp);
                }

                SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY;
                game_mode = SINGLE_PLAYER;
                exit_of_demo = 0;
                demo_mode = 0;
                current_bank_height = 0;
            }
        }
    }

    // The chain of money at the left. The sums below the one that has been reached move together. temp_height is where
    // they are now, in lines
    if (SS_game_state >= START_THE_GAME && SS_game_state <= TARGET_REACHED && draw_banks_clock == 1) {
        if (current_bank_height >= 6) {
            SS_NuRndrRect2di(480 - bank_x_offset, 464, 2048, 512, 0x80808080, toms_material[10]);
        } else {
            SS_NuRndrRect2di(480 - bank_x_offset, 464, 2048, 512, 0x80808080, toms_material[20]);
        }

        // the sums of a later round of the championship are longer
        if (start_championship_round > 0 && game_mode == TOURNAMENT) {
            FONT_WriteNumberStringFlash(bank_amounts[7], game_text[89], 16, 1376 - bank_x_offset, 512, 0x80808080,
                    CENTRE);
        } else {
            FONT_WriteNumberStringFlash(bank_amounts[7], game_text[89], 20, 1376 - bank_x_offset, 496, 0x80808080,
                    CENTRE);
        }

        for (i = 0; i < 6; i++) {
            if (current_bank_height > i) {
                ideal_height_bank[i] = 154 - i * 11;
            } else {
                ideal_height_bank[i] = 154 - i * 20;
            }
            if (current_bank_height == i) {
                temp_material = toms_material[19];
            } else {
                temp_material = toms_material[18];
            }
            if (temp_height[i] < ideal_height_bank[i]) {
                temp_height[i] += 3;
            }
            if (temp_height[i] > ideal_height_bank[i]) {
                temp_height[i] -= 3;
            }
            SS_NuRndrRect2di(672 - bank_x_offset, temp_height[i] * 16, 2048, 512, 0x80808080, temp_material);

            if (current_bank_height == i) {
                FONT_WriteNumberFlash(bank_amounts[i + 1], 16, 1344 - bank_x_offset, (temp_height[i] + 3) * 16,
                        0x8080807F, CENTRE);
            } else {
                FONT_WriteNumberFlash(bank_amounts[i + 1], 16, 1344 - bank_x_offset, (temp_height[i] + 3) * 16,
                        0x80494848, CENTRE);
            }
        }

        // the bank below it flashes while the player can bank
        if (current_bank_height > 0 && bank_timer && who_banks == 1) {
            bank_flash++;

            if (bank_flash > 12) {
                SS_NuRndrRect2di(480 - bank_x_offset, 2816, 2048, 512, 0x80808080, toms_material[21]);

                // game_text[89] is the euro sign
                FONT_WriteNumberStringFlash(bank_amounts[0], game_text[89], 16, 1344 - bank_x_offset, 2880,
                        0x80808080, CENTRE);
            }

            if (bank_flash > 24) {
                bank_flash = 0;
            }
        } else if (newcontestant[whose_turn].fact->player_type == 1 && current_bank_height > 0 && bank_timer
                && who_banks == 0) {
            bank_flash++;

            if (bank_flash > 12) {
                SS_NuRndrRect2di(480 - bank_x_offset, 2816, 2048, 512, 0x80808080, toms_material[21]);

                // game_text[89] is the euro sign
                FONT_WriteNumberStringFlash(bank_amounts[0], game_text[89], 16, 1344 - bank_x_offset, 2880,
                        0x80808080, CENTRE);
            }

            if (bank_flash > 24) {
                bank_flash = 0;
            }
        } else {
            SS_NuRndrRect2di(480 - bank_x_offset, 2816, 2048, 512, 0x80808080, toms_material[21]);

            // game_text[89] is the euro sign
            FONT_WriteNumberStringFlash(bank_amounts[0], game_text[89], 16, 1344 - bank_x_offset, 2880, 0x80808080,
                    CENTRE);
        }
    }

    // The clock at the right
    if (SS_game_state >= START_THE_CLOCK && SS_game_state <= TARGET_REACHED && draw_banks_clock == 1) {
        SS_NuRndrRect2di(clock_x_offset + 8080, 2944, 1280, 640, 0x80808080, toms_material[17]);

        game_minutes = game_clock / 3000;
        game_seconds = game_clock / 50 - game_minutes * 60;

        FONT_WriteNumberFlash(game_minutes, 16, clock_x_offset + 8384, 3008, 0x80808080, LEFT_JUSTIFY);
        if (game_seconds >= 10) {
            FONT_WriteStringNumberFlash(":", game_seconds, 16, clock_x_offset + 8624, 3008, 0x80808080, LEFT_JUSTIFY);
        } else {
            FONT_WriteStringNumberFlash(":0", game_seconds, 16, clock_x_offset + 8624, 3008, 0x80808080, LEFT_JUSTIFY);
        }
    }

    // 1 when the picture is black, 2 when nothing covers it
    status_of_fade = SS_Fade_Slow();
}
