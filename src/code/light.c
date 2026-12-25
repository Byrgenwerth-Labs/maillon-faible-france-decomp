// light.c -- the light of the studio: contestants, pods, Anne, the beams and the floor, in the colours blue,
// green, red and black. Each light has an ideal, which follows from the state of the game, and moves towards
// it step by step

#include "common.h"

// Scripts for the times when the lights flash. LIGHT_ReadScript reads one command after the other, each of these bits:
//      1, 2, 4, 8  the studio gets black, red, blue or green
//      0x10        a beam that isn't drawn wanders along, by turns above and below
//      0x20        the beams behind the contestants are drawn only from frame 4 on
//      0x40, 0x80  these beams get darker or brighter, and the script waits until six of them are done
//      0x100       back to the start of the loop, unless the script is to end
//      0x200       the start of the loop
//      0x400       slow: the beams move by 0.2 frames
//      0x800       fast: by 0.5 frames
//      0x1000      the end
//      0x2000      the contestants' floor keeps its colour. No script has it
//      0x4000      all beams are red, too, while the studio is black
short LIGHT_Script_StartRound[] = { 0x800, 0x40, 0x200, 0x88, 0x48, 0x84, 0x44, 0x100, 0x1000 };
short LIGHT_Script_EndOfRound[] = { 0x800, 0x40, 0x200, 0x88, 0x48, 0x84, 0x44, 0x100, 0x1008, 0 };
short LIGHT_Script_PrepareToVote[] = { 0x800, 0x40, 0x200, 0x20, 0x82, 0x4041, 0x100, 0x1002 };
short LIGHT_Script_VotingOver[] = { 0x400, 0x200, 0x42, 0x10, 0x100, 0x1000, 0 };
short LIGHT_Script_Empty[] = { 0x1000 };

// what LIGHT_DetermineGameStatus has found out for one contestant, with the pod and the beams there
short LIGHT_Dimming_Contestant = 0;
short LIGHT_Highlighting_Contestant = 0;
short LIGHT_Dont_Highlight_Pod = 0;
short LIGHT_Keep_Red_Lights = 0;
short LIGHT_Beam_Behind_Player_White = 0;
short LIGHT_Show_Name_On_Pod = 0;
short LIGHT_Show_Neon_Glow = 0;
short LIGHT_Show_Voted_For = 0;
short LIGHT_Show_WK_Logo = 0;
short LIGHT_Half_Light = 0;
short LIGHT_Sway_Top_Beam = 0;
short LIGHT_Static_Top_Beam = 0;
short LIGHT_Grow_Beam = 0;
short LIGHT_Dim_Beam = 0;
short LIGHT_Sway_Low_Beam = 0;
short LIGHT_Static_Low_Beam = 0;
short LIGHT_Dont_Draw_Top_Beam = 0;
short LIGHT_Dont_Draw_Low_Beam = 0;

short LIGHT_IsPaused = 0;
short old_whose_turn = 0;
short LIGHT_transition = 18;
short LIGHT_ideal_transition = 18;
float anne_current_frame = 0.0f;
short anne_current_animation = 0;
int anne_change_still_anim_counter = 0;
short LIGHT_State;
short LIGHT_old_state;
short LIGHT_Strobe;
struct LIGHT_Scripting_structure LIGHT_Script;
short LIGHT_Temp_State;
short LIGHT_transition_temp;
short LIGHT_frame_delay;
float ideal_floor_amb_x;    // this and the next six aren't used
float ideal_floor_amb_y;
float ideal_floor_amb_z;
float old_floor_amb_x;
float old_floor_amb_y;
float old_floor_amb_z;
float spot_light_frame;
float spot_light_offset;
struct low_light_structure light_beam[7];
struct low_light_structure top_light_beam[7];
struct character_light_structure character_light[7];
struct character_light_structure pod_light[7];
struct ideal_amb_structure LIGHT_amb_crowd;
struct ideal_amb_structure LIGHT_amb_centre;
struct ideal_amb_structure LIGHT_amb_contestant_stage;
struct ideal_amb_structure LIGHT_amb_fullbright;
struct ideal_amb_structure LIGHT_amb_segment;

/*
================
LIGHT_DetermineNewLightValues

Moves three values (red, green and blue) by one step towards their ideals, unless they are nearer than that.
They stand still in the pause.
================
*/
void LIGHT_DetermineNewLightValues(float *ideal, float *actual, float step)
{
    short i;

    if (LIGHT_IsPaused == 0) {
        for (i = 0; i < 3; i++) {
            if (*ideal + step <= *actual) {
                *actual = *ideal + step < *actual ? *actual - step : *actual;
            } else if (*ideal - step > *actual) {
                *actual = *ideal - step > *actual ? *actual + step : *actual;
            }

            ideal++;
            actual++;
        }
    }
}

/*
================
LIGHT_DetermineGameStatus

Sets the global switches of the light (LIGHT_Dimming_Contestant to LIGHT_Dont_Draw_Low_Beam) and
LIGHT_Temp_State for contestant i, from the state of the game or, while the lights flash, from the script. Has
to be called before the other functions with a contestant's number.
================
*/
void LIGHT_DetermineGameStatus(short i)
{
    short j;
    short IsPaused;

    IsPaused = 0;
    LIGHT_Beam_Behind_Player_White = 0;
    LIGHT_Dimming_Contestant = 0;
    LIGHT_Highlighting_Contestant = 0;
    LIGHT_Dont_Highlight_Pod = 0;
    LIGHT_Keep_Red_Lights = 0;
    LIGHT_Show_Name_On_Pod = 0;
    LIGHT_Show_Neon_Glow = 0;
    LIGHT_Show_Voted_For = 0;
    LIGHT_Show_WK_Logo = 0;
    LIGHT_Half_Light = 0;
    LIGHT_Sway_Top_Beam = 0;
    LIGHT_Static_Top_Beam = 0;
    LIGHT_Grow_Beam = 0;
    LIGHT_Dim_Beam = 0;
    LIGHT_Sway_Low_Beam = 0;
    LIGHT_Static_Low_Beam = 0;
    LIGHT_Dont_Draw_Top_Beam = 0;
    LIGHT_Dont_Draw_Low_Beam = 0;
    LIGHT_Temp_State = LIGHT_State;

    // while the game is paused, light it as it was before
    if (SS_game_state == PAUSE_MENU) {
        IsPaused = 1;
        SS_game_state = store_SS_game_state;
    }

    // before the first round: put everything back
    if (SS_game_state < GET_READY_FOR_THE_ROUND) {
        for (j = 0; j < 7; j++) {
            character_light[j].highlighting_value = 4.0f;
            character_light[j].dimming_value = 1.0f;

            top_light_beam[j].frame_rate = 0.2f;
            light_beam[j].frame_rate = 0.2f;
            // BUG: this tests i, not j, so all seven beams get the same
            if (i % 2 == 0) {
                light_beam[j].DiffSwingOffset = 0;
            } else {
                light_beam[j].DiffSwingOffset = 1;
            }
        }
        LIGHT_Script.CurrentLightingScript = LIGHT_Script_Empty;
        LIGHT_Script.CurrentCommand = LIGHT_Script.CurrentLightingScript;
        LIGHT_Script.AlternateLightBeam = 0;
        LIGHT_Script.BeamSwitchFrame = 0;
        LIGHT_Script.CurrentTopLight = 0;
        LIGHT_Script.CurrentBottomLight = 0;
        old_whose_turn = whose_turn;
    }

    // in green light every other contestant is blue
    if (LIGHT_Temp_State == LIGHT_STUDIO_GREEN && i % 2 == 0) {
        LIGHT_Temp_State = LIGHT_STUDIO_BLUE;
    }
    if ((SS_game_state >= GET_READY_FOR_THE_ROUND || SS_game_state == PAUSE_MENU)
            && newcontestant[i].fact->player_type) {
        LIGHT_Show_Name_On_Pod = 1;
    }
    if ((SS_game_state >= GET_READY_FOR_THE_ROUND || SS_game_state == PAUSE_MENU)
            && newcontestant[i].fact->player_type) {
        LIGHT_Show_Neon_Glow = 1;
    }

    if (LIGHT_Script.KeepRedLights == 1) {
        LIGHT_Keep_Red_Lights = 1;
    }

    // whether the contestant shows a vote
    if ((i != whose_turn && SS_game_state == STRONGEST_LINK_DECIDES && SS_game_state != GOODBYE
            && SS_game_state != WALK_OF_SHAME && newcontestant[i].fact->player_type)
            || (SS_game_state != STRONGEST_LINK_DECIDES
            && ((SS_game_state >= NEXT_CHARACTER_TO_REVEAL && newcontestant[i].fact->player_type && i < whose_turn
            && SS_game_state <= VOTE_REVEAL)
            || (SS_game_state == VOTE_REVEAL && i == whose_turn && newcontestant[whose_turn].fact->clock >= 54)
            || (SS_game_state >= START_ABUSE && SS_game_state <= WALK_OF_SHAME && SS_game_state != SHOW_STATS
            && SS_game_state != CALCULATE_WEAKEST_LINK && SS_game_state != GOODBYE && SS_game_state != WALK_OF_SHAME
            && newcontestant[i].fact->player_type)))
            || (SS_game_state == STRONGEST_LINK_DECIDES && i == strongest_link
            && newcontestant[strongest_link].fact->clock >= 55
            && newcontestant[strongest_link].fact->animation == PRESS_BUTTON)) {
        LIGHT_Show_Voted_For = 1;
    }

    if (SS_game_state >= PAUSE_MENU) {
        LIGHT_Show_WK_Logo = 1;
    }

    // while a script runs, the beams do what it says
    if (LIGHT_Strobe == LIGHT_STUDIO_STROBING) {
        LIGHT_Half_Light = 1;
        if (LIGHT_Script.BeamStatus == 1) {
            LIGHT_Dim_Beam = 1;
        }
        if (LIGHT_Script.BeamStatus == 2) {
            LIGHT_Grow_Beam = 1;
        }
        if (LIGHT_Script.AlternateLightBeam == 1 && LIGHT_Script.CurrentTopLight == i) {
            LIGHT_Dont_Draw_Top_Beam = 1;
        }
        if (LIGHT_Script.AlternateLightBeam == 2 && LIGHT_Script.CurrentBottomLight == i) {
            LIGHT_Dont_Draw_Low_Beam = 1;
        }
    }

    if (LIGHT_Strobe != LIGHT_STUDIO_STROBING) {
        if (SS_game_state == START_THE_CLOCK || SS_game_state == TARGET_REACHED || SS_game_state == TIME_OVER) {
            LIGHT_Dim_Beam = 1;
        }

        if (i == whose_turn && SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= VOTE_REVEAL
                && light_beam[i].frame >= 0.1) {
            LIGHT_Beam_Behind_Player_White = 1;
        }
        if (i == whose_turn && (SS_game_state == SHOW_STATS || SS_game_state == CALCULATE_WEAKEST_LINK)
                && light_beam[i].frame >= 0.1) {
            LIGHT_Beam_Behind_Player_White = 1;
        }

        if (SS_game_state != SHOW_STATS && SS_game_state != CALCULATE_WEAKEST_LINK
                && ((SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= WALK_OF_SHAME)
                || (SS_game_state >= MEET_NEXT_CHARACTER && SS_game_state <= SAY_SPEECH))) {
            LIGHT_Sway_Top_Beam = 1;
            top_light_beam[i].frame_rate = 0.5f;
        } else {
            LIGHT_Static_Top_Beam = 1;
        }

        if (SS_game_state >= GOODBYE && SS_game_state <= WALK_OF_SHAME) {
            LIGHT_Sway_Low_Beam = 1;
        }

        // the contestant whose turn is over gets darker
        if (i == old_whose_turn && old_whose_turn != whose_turn
                && ((SS_game_state >= GET_READY_FOR_THE_ROUND && SS_game_state <= SAY_SPEECH)
                || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
                || (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= VOTING_OVER)
                || (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= START_ABUSE)
                || (SS_game_state == SHOW_STATS && track_playing < 8)
                || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= WALK_OF_SHAME)
                || (SS_game_state >= HEAD_TO_HEAD && SS_game_state < END_OF_MAIN_GAME
                && SS_game_state != HEAD_TO_HEAD))) {
            LIGHT_Dimming_Contestant = 1;
            LIGHT_Dim_Beam = 1;
            light_beam[i].frame_rate = 0.4f;
        }

        // when it is dark, the next one may get brighter
        if ((LIGHT_Dimming_Contestant == 1 && character_light[old_whose_turn].dimming_value >= 4.0f
                && light_beam[old_whose_turn].frame <= 0.0f)
                || SS_game_state == START_THE_CLOCK || SS_game_state == GET_READY_FOR_THE_ROUND) {
            old_whose_turn = whose_turn < 7 ? whose_turn : 0;
        }

        if (i == whose_turn && old_whose_turn == whose_turn && character_light[i].highlighting_value > 0.0f
                && ((SS_game_state >= GET_READY_FOR_THE_ROUND && SS_game_state <= SAY_SPEECH)
                || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
                || (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= HUMAN_VOTING)
                || (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= START_ABUSE)
                || (SS_game_state == SHOW_STATS && track_playing < 8)
                || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= WALK_OF_SHAME)
                || (SS_game_state >= HEAD_TO_HEAD && SS_game_state < END_OF_MAIN_GAME
                && SS_game_state != HEAD_TO_HEAD))) {
            LIGHT_Highlighting_Contestant = 1;
            LIGHT_Grow_Beam = 1;
            light_beam[i].frame_rate = 0.2f;
        }

        if (LIGHT_Highlighting_Contestant == 1 && SS_game_state >= GOODBYE && SS_game_state <= WALK_OF_SHAME) {
            LIGHT_Dont_Highlight_Pod = 1;
        }

        if (SS_game_state == VOTING_OVER) {
            LIGHT_Keep_Red_Lights = 1;
        }

        // everybody else is dark
        if (SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED || SS_game_state == LETS_PLAY
                || SS_game_state == START_THE_CLOCK || SS_game_state == JB_VOTE_INTRO || SS_game_state == VOTING_OVER
                || SS_game_state == HEAD_TO_HEAD || SS_game_state == SUDDEN_DEATH || SS_game_state == GOODBYE
                || SS_game_state == WALK_OF_SHAME || (i != whose_turn && i != old_whose_turn)
                || (i == whose_turn && old_whose_turn != whose_turn) || SS_game_state < START_THE_GAME) {
            LIGHT_Half_Light = 1;
        }

        if (LIGHT_Grow_Beam == 0 && LIGHT_Dim_Beam == 0 && LIGHT_Sway_Low_Beam == 0) {
            LIGHT_Static_Low_Beam = 1;
        }
    }

    if (IsPaused) {
        SS_game_state = PAUSE_MENU;
    }
}

/*
================
LIGHT_HalfLightCharacter

Makes the light of contestant i darker: down to a quarter for the one whose turn is over, from a quarter up to
the full light for the one whose turn it is, a quarter for all others. The factors move on with each call, but
not in the pause.
================
*/
void LIGHT_HalfLightCharacter(short i)
{
    if (LIGHT_Highlighting_Contestant) {
        character_light[i].dimming_value = 1.0f;
        character_light[i].dir_light[0][0] /= character_light[i].highlighting_value;
        character_light[i].dir_light[0][1] /= character_light[i].highlighting_value;
        character_light[i].dir_light[0][2] /= character_light[i].highlighting_value;
        character_light[i].ideal_amb[0] /= character_light[i].highlighting_value;
        character_light[i].ideal_amb[1] /= character_light[i].highlighting_value;
        character_light[i].ideal_amb[2] /= character_light[i].highlighting_value;
        if (SS_game_state != PAUSE_MENU) {
            character_light[i].highlighting_value = character_light[i].highlighting_value > 1.1
                    ? character_light[i].highlighting_value - 0.2 : 1.0f;
        }
    } else if (LIGHT_Dimming_Contestant) {
        character_light[i].highlighting_value = 4.0f;
        character_light[i].dir_light[0][0] /= character_light[i].dimming_value;
        character_light[i].dir_light[0][1] /= character_light[i].dimming_value;
        character_light[i].dir_light[0][2] /= character_light[i].dimming_value;
        character_light[i].ideal_amb[0] /= character_light[i].dimming_value;
        character_light[i].ideal_amb[1] /= character_light[i].dimming_value;
        character_light[i].ideal_amb[2] /= character_light[i].dimming_value;
        if (SS_game_state != PAUSE_MENU) {
            character_light[i].dimming_value = character_light[i].dimming_value < 4.0f
                    ? character_light[i].dimming_value + 0.2 : 4.0f;
        }
    } else if (LIGHT_Half_Light) {
        character_light[i].ideal_amb[0] /= 4.0f;
        character_light[i].ideal_amb[1] /= 4.0f;
        character_light[i].ideal_amb[2] /= 4.0f;
        character_light[i].dir_light[0][0] /= 4.0f;
        character_light[i].dir_light[0][1] /= 4.0f;
        character_light[i].dir_light[0][2] /= 4.0f;
    }
}

/*
================
LIGHT_CharacterRGB

Sets the ideal light for contestant i in the colour of LIGHT_Temp_State, and the directions of the three
lights
================
*/
void LIGHT_CharacterRGB(short i)
{
    float angle;
    float range;

    switch (LIGHT_Temp_State) {
    case LIGHT_STUDIO_BLUE:
        character_light[i].dir_light[0][0] = 0.0317f;
        character_light[i].dir_light[0][1] = 0.0308f;
        character_light[i].dir_light[0][2] = 0.0219f;
        character_light[i].ideal_dir_light[1][0] = 0.009f;
        character_light[i].ideal_dir_light[1][1] = 0.0166f;
        character_light[i].ideal_dir_light[1][2] = 0.0271f;
        character_light[i].ideal_dir_light[2][0] = 0.009f;
        character_light[i].ideal_dir_light[2][1] = 0.0166f;
        character_light[i].ideal_dir_light[2][2] = 0.0271f;
        character_light[i].ideal_amb[0] = 0.91f;
        character_light[i].ideal_amb[1] = 1.03f;
        character_light[i].ideal_amb[2] = 1.1f;
        break;
    case LIGHT_STUDIO_GREEN:
        character_light[i].dir_light[0][0] = 0.0317f;
        character_light[i].dir_light[0][1] = 0.0308f;
        character_light[i].dir_light[0][2] = 0.0219f;
        character_light[i].ideal_dir_light[1][0] = 0.009f;
        character_light[i].ideal_dir_light[1][1] = 0.0259f;
        character_light[i].ideal_dir_light[1][2] = 0.0241f;
        character_light[i].ideal_dir_light[2][0] = 0.009f;
        character_light[i].ideal_dir_light[2][1] = 0.0259f;
        character_light[i].ideal_dir_light[2][2] = 0.0241f;
        character_light[i].ideal_amb[0] = 0.91f;
        character_light[i].ideal_amb[1] = 1.1f;
        character_light[i].ideal_amb[2] = 1.03f;
        break;
    case LIGHT_STUDIO_BLACK:
        character_light[i].dir_light[0][0] = 0.025f;
        character_light[i].dir_light[0][1] = 0.0241f;
        character_light[i].dir_light[0][2] = 0.0171f;
        character_light[i].ideal_dir_light[1][0] = 0.004f;
        character_light[i].ideal_dir_light[1][1] = 0.004f;
        character_light[i].ideal_dir_light[1][2] = 0.004f;
        character_light[i].ideal_dir_light[2][0] = 0.004f;
        character_light[i].ideal_dir_light[2][1] = 0.004f;
        character_light[i].ideal_dir_light[2][2] = 0.004f;
        character_light[i].ideal_amb[0] = 0.5f;
        character_light[i].ideal_amb[1] = 0.5f;
        character_light[i].ideal_amb[2] = 0.5f;
        if (draw_anne == 0) {
            character_light[i].ideal_amb[0] = 2.5f;
            character_light[i].ideal_amb[1] = 2.5f;
            character_light[i].ideal_amb[2] = 3.1f;
        }
        break;
    case LIGHT_STUDIO_RED:
        character_light[i].dir_light[0][0] = 0.0317f;
        character_light[i].dir_light[0][1] = 0.0308f;
        character_light[i].dir_light[0][2] = 0.0219f;
        character_light[i].ideal_dir_light[1][0] = 0.0279f;
        character_light[i].ideal_dir_light[1][1] = 0.0046f;
        character_light[i].ideal_dir_light[1][2] = 0.0023f;
        character_light[i].ideal_dir_light[2][0] = 0.0279f;
        character_light[i].ideal_dir_light[2][1] = 0.0046f;
        character_light[i].ideal_dir_light[2][2] = 0.0023f;
        character_light[i].ideal_amb[0] = 0.95f;
        character_light[i].ideal_amb[1] = 0.88f;
        character_light[i].ideal_amb[2] = 0.88f;
        if (LIGHT_Beam_Behind_Player_White) {
            character_light[i].dir_light[0][0] = 0.0317f;
            character_light[i].dir_light[0][1] = 0.0308f;
            character_light[i].dir_light[0][2] = 0.0219f;
            character_light[i].ideal_dir_light[1][0] = 0.0317f;
            character_light[i].ideal_dir_light[1][1] = 0.0317f;
            character_light[i].ideal_dir_light[1][2] = 0.0278f;
            character_light[i].ideal_dir_light[2][0] = 0.0317f;
            character_light[i].ideal_dir_light[2][1] = 0.0317f;
            character_light[i].ideal_dir_light[2][2] = 0.0278f;
            character_light[i].ideal_amb[0] = 0.5f;
            character_light[i].ideal_amb[1] = 0.5f;
            character_light[i].ideal_amb[2] = 0.5f;
        }
        break;
    }

    // one light from the front and two from the sides
    range = 2.0f;
    angle = (i - 3) * 6000.0f;
    light_dirs[0].x = (range + 32.0f) * NuTrigTable[(int) (angle - 32768.0f) & 0xFFFF];
    light_dirs[0].y = 0.0f;
    light_dirs[0].z = (range + 32.0f) * NuTrigTable[(int) (angle - 32768.0f + 16384.0f) & 0xFFFF];
    light_dirs[1].x = (range + 32.0f) * NuTrigTable[(int) (angle + 9102.0f) & 0xFFFF];
    light_dirs[1].y = newcontestant[i].ss_object.pos.y - 2.0f;
    light_dirs[1].z = (range + 32.0f) * NuTrigTable[(int) (angle + 9102.0f + 16384.0f) & 0xFFFF];
    light_dirs[2].x = (range + 32.0f) * NuTrigTable[(int) (angle - 9102.0f) & 0xFFFF];
    light_dirs[2].y = newcontestant[i].ss_object.pos.y - 2.0f;
    light_dirs[2].z = (range + 32.0f) * NuTrigTable[(int) (angle - 9102.0f + 16384.0f) & 0xFFFF];
    LIGHT_HalfLightCharacter(i);
}

/*
================
LIGHT_LightCharacter

Sets the lights for contestant i, for the next object that is drawn without lights of its own. The colour is
that of the studio; the one whose turn it is is bright, all others are dark.
================
*/
void LIGHT_LightCharacter(int i)
{
    LIGHT_DetermineGameStatus((short) i);
    LIGHT_CharacterRGB((short) i);

    LIGHT_DetermineNewLightValues(character_light[i].ideal_dir_light[1], character_light[i].dir_light[1], 0.001f);
    LIGHT_DetermineNewLightValues(character_light[i].ideal_dir_light[2], character_light[i].dir_light[2], 0.001f);
    LIGHT_DetermineNewLightValues(character_light[i].ideal_amb, character_light[i].amb, 0.1f);
    light_cols[0].r = character_light[i].dir_light[0][0];
    light_cols[0].g = character_light[i].dir_light[0][1];
    light_cols[0].b = character_light[i].dir_light[0][2];
    light_cols[1].r = character_light[i].dir_light[1][0];
    light_cols[1].g = character_light[i].dir_light[1][1];
    light_cols[1].b = character_light[i].dir_light[1][2];
    light_cols[2].r = character_light[i].dir_light[2][0];
    light_cols[2].g = character_light[i].dir_light[2][1];
    light_cols[2].b = character_light[i].dir_light[2][2];
    light_amb.x = character_light[i].amb[0];
    light_amb.y = character_light[i].amb[1];
    light_amb.z = character_light[i].amb[2];
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuRndrSetAmbientLight(&light_amb);
}

/*
================
LIGHT_HalfLightPod

Makes the light of pod i darker, by the factors of its contestant. In the farewell the pod stays dark.
================
*/
void LIGHT_HalfLightPod(short i)
{
    if (LIGHT_Highlighting_Contestant && LIGHT_Dont_Highlight_Pod == 0) {
        pod_light[i].dimming_value = 1.0f;
        pod_light[i].dir_light[0][0] /= character_light[i].highlighting_value;
        pod_light[i].dir_light[0][1] /= character_light[i].highlighting_value;
        pod_light[i].dir_light[0][2] /= character_light[i].highlighting_value;
        pod_light[i].ideal_amb[0] /= character_light[i].highlighting_value;
        pod_light[i].ideal_amb[1] /= character_light[i].highlighting_value;
        pod_light[i].ideal_amb[2] /= character_light[i].highlighting_value;
    } else if (LIGHT_Dimming_Contestant) {
        pod_light[i].highlighting_value = 4.0f;
        pod_light[i].dir_light[0][0] /= character_light[i].dimming_value;
        pod_light[i].dir_light[0][1] /= character_light[i].dimming_value;
        pod_light[i].dir_light[0][2] /= character_light[i].dimming_value;
        pod_light[i].ideal_amb[0] /= character_light[i].dimming_value;
        pod_light[i].ideal_amb[1] /= character_light[i].dimming_value;
        pod_light[i].ideal_amb[2] /= character_light[i].dimming_value;
    } else if (LIGHT_Half_Light) {
        pod_light[i].ideal_amb[0] /= 4.0f;
        pod_light[i].ideal_amb[1] /= 4.0f;
        pod_light[i].ideal_amb[2] /= 4.0f;
        pod_light[i].dir_light[0][0] /= 4.0f;
        pod_light[i].dir_light[0][1] /= 4.0f;
        pod_light[i].dir_light[0][2] /= 4.0f;
    }
}

/*
================
LIGHT_BitsRGB

Sets the ideal light for pod i in the colour of LIGHT_Temp_State, and the directions of the three lights
================
*/
void LIGHT_BitsRGB(short i)
{
    float range;
    float angle;

    switch (LIGHT_Temp_State) {
    case LIGHT_STUDIO_BLUE:
        pod_light[i].dir_light[0][0] = 0.0192f;
        pod_light[i].dir_light[0][1] = 0.0182f;
        pod_light[i].dir_light[0][2] = 0.0132f;
        pod_light[i].ideal_dir_light[1][0] = 0.009f;
        pod_light[i].ideal_dir_light[1][1] = 0.0166f;
        pod_light[i].ideal_dir_light[1][2] = 0.0271f;
        pod_light[i].ideal_dir_light[2][0] = 0.009f;
        pod_light[i].ideal_dir_light[2][1] = 0.0166f;
        pod_light[i].ideal_dir_light[2][2] = 0.0271f;
        pod_light[i].ideal_amb[0] = 0.99f;
        pod_light[i].ideal_amb[1] = 1.1f;
        pod_light[i].ideal_amb[2] = 1.06f;
        break;
    case LIGHT_STUDIO_GREEN:
        pod_light[i].dir_light[0][0] = 0.0192f;
        pod_light[i].dir_light[0][1] = 0.0182f;
        pod_light[i].dir_light[0][2] = 0.0132f;
        pod_light[i].ideal_dir_light[1][0] = 0.009f;
        pod_light[i].ideal_dir_light[1][1] = 0.0259f;
        pod_light[i].ideal_dir_light[1][2] = 0.0241f;
        pod_light[i].ideal_dir_light[2][0] = 0.009f;
        pod_light[i].ideal_dir_light[2][1] = 0.0259f;
        pod_light[i].ideal_dir_light[2][2] = 0.0241f;
        pod_light[i].ideal_amb[0] = 0.99f;
        pod_light[i].ideal_amb[1] = 1.17f;
        pod_light[i].ideal_amb[2] = 0.99f;
        break;
    case LIGHT_STUDIO_BLACK:
        pod_light[i].dir_light[0][0] = 0.025f;
        pod_light[i].dir_light[0][1] = 0.025f;
        pod_light[i].dir_light[0][2] = 0.023f;
        pod_light[i].ideal_dir_light[1][0] = 0.004f;
        pod_light[i].ideal_dir_light[1][1] = 0.004f;
        pod_light[i].ideal_dir_light[1][2] = 0.004f;
        pod_light[i].ideal_dir_light[2][0] = 0.004f;
        pod_light[i].ideal_dir_light[2][1] = 0.004f;
        pod_light[i].ideal_dir_light[2][2] = 0.004f;
        pod_light[i].ideal_amb[0] = 0.5f;
        pod_light[i].ideal_amb[1] = 0.5f;
        pod_light[i].ideal_amb[2] = 0.5f;
        if (draw_anne == 0) {
            pod_light[i].ideal_amb[0] = 1.7f;
            pod_light[i].ideal_amb[1] = 1.7f;
            pod_light[i].ideal_amb[2] = 2.9f;
        }
        break;
    case LIGHT_STUDIO_RED:
        pod_light[i].dir_light[0][0] = 0.0192f;
        pod_light[i].dir_light[0][1] = 0.0182f;
        pod_light[i].dir_light[0][2] = 0.0132f;
        pod_light[i].ideal_dir_light[1][0] = 0.0279f;
        pod_light[i].ideal_dir_light[1][1] = 0.0046f;
        pod_light[i].ideal_dir_light[1][2] = 0.0023f;
        pod_light[i].ideal_dir_light[2][0] = 0.0279f;
        pod_light[i].ideal_dir_light[2][1] = 0.0046f;
        pod_light[i].ideal_dir_light[2][2] = 0.0023f;
        pod_light[i].ideal_amb[0] = 1.03f;
        pod_light[i].ideal_amb[1] = 0.95f;
        pod_light[i].ideal_amb[2] = 0.84f;
        if (LIGHT_Beam_Behind_Player_White) {
            pod_light[i].dir_light[0][0] = 0.0317f;
            pod_light[i].dir_light[0][1] = 0.0308f;
            pod_light[i].dir_light[0][2] = 0.0219f;
            pod_light[i].ideal_dir_light[1][0] = 0.0317f;
            pod_light[i].ideal_dir_light[1][1] = 0.0317f;
            pod_light[i].ideal_dir_light[1][2] = 0.0278f;
            pod_light[i].ideal_dir_light[2][0] = 0.0317f;
            pod_light[i].ideal_dir_light[2][1] = 0.0317f;
            pod_light[i].ideal_dir_light[2][2] = 0.0278f;
            pod_light[i].ideal_amb[0] = 0.5f;
            pod_light[i].ideal_amb[1] = 0.5f;
            pod_light[i].ideal_amb[2] = 0.5f;
        }
        break;
    }
    range = 2.0f;
    angle = i * 6000.0f;
    light_dirs[0].x = (range + 32.0f) * NuTrigTable[(int) (angle - 49152.0f) & 0xFFFF];
    light_dirs[0].y = 30.0f;
    light_dirs[0].z = (range + 32.0f) * NuTrigTable[(int) (angle - 49152.0f + 16384.0f) & 0xFFFF];
    angle = i * 5825;
    light_dirs[1].x = (range + 32.0f) * NuTrigTable[(int) (angle - 21845.0f) & 0xFFFF];
    light_dirs[1].y = 3.0f;
    light_dirs[1].z = (range + 32.0f) * NuTrigTable[(int) (angle - 21845.0f + 16384.0f) & 0xFFFF];
    light_dirs[2].x = (range + 32.0f) * NuTrigTable[(int) (angle - 14563.0f) & 0xFFFF];
    light_dirs[2].y = 3.0f;
    light_dirs[2].z = (range + 32.0f) * NuTrigTable[(int) (angle - 14563.0f + 16384.0f) & 0xFFFF];
    LIGHT_HalfLightPod(i);
}

/*
================
LIGHT_DrawBits

Draws the seven pods with their reflection, name and glow, and on each the logo or the vote of its contestant
================
*/
void LIGHT_DrawBits(void)
{
    float angle;
    float range;
    short i;

    for (i = 3; i < 10; i++) {
        LIGHT_DetermineGameStatus(i - 3);
        LIGHT_BitsRGB(i - 3);
        range = 2.0f;
        angle = (i - 5) * 5957 - 182;
        light_cols[0].r = 0.0f;
        light_cols[0].g = 0.0f;
        light_cols[0].b = 0.0f;
        light_cols[1].r = 0.0f;
        light_cols[1].g = 0.0f;
        light_cols[1].b = 0.0f;
        light_cols[2].r = 0.0f;
        light_cols[2].g = 0.0f;
        light_cols[2].b = 0.0f;

        // the name on the pod
        if (LIGHT_Show_Name_On_Pod) {
            newcontestant[i - 3].pod_name.pos.x = NuTrigTable[(int) angle & 0xFFFF] * 0.11f;
            newcontestant[i - 3].pod_name.pos.y = 1.03f - 1.0f;
            newcontestant[i - 3].pod_name.pos.z = NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF] * 0.11f;
            newcontestant[i - 3].pod_name.rot.x = 0.0f;
            newcontestant[i - 3].pod_name.rot.y = angle - 5825.0f;
            newcontestant[i - 3].pod_name.rot.z = 123.0f;
            newcontestant[i - 3].pod_name.scale.x = 1.0f;
            newcontestant[i - 3].pod_name.scale.y = 1.0f;
            newcontestant[i - 3].pod_name.scale.z = 1.0f;
            light_amb.x = 2.0f;
            light_amb.y = 2.0f;
            light_amb.z = 2.0f;
            SS_DrawObject(&newcontestant[i - 3].pod_name, NULL, 0.0f);
        }

        // the glow of the name
        if (LIGHT_Show_Neon_Glow) {
            NeonGlow_object.pos.x = NuTrigTable[(int) angle & 0xFFFF] * 0.08f;
            NeonGlow_object.pos.y = 1.14f - 1.0f;
            NeonGlow_object.pos.z = NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF] * 0.08f;
            NeonGlow_object.rot.x = 0.0f;
            NeonGlow_object.rot.y = angle - 5825.0f;
            NeonGlow_object.rot.z = 120.0f;
            NeonGlow_object.scale.x = 1.0f;
            NeonGlow_object.scale.y = 1.0f;
            NeonGlow_object.scale.z = 1.0f;
            light_amb.x = 1.0f;
            light_amb.y = 1.0f;
            light_amb.z = 1.0f;
            SS_DrawObject(&NeonGlow_object, NULL, 0.0f);
        }

        // the vote that the contestant shows, or else the logo
        if (LIGHT_Show_Voted_For) {
            vote_object[newcontestant[i - 3].voted_for].pos.x = 0.0f;
            vote_object[newcontestant[i - 3].voted_for].pos.y = 1.06f - 1.0f;
            vote_object[newcontestant[i - 3].voted_for].pos.z = 0.0f;
            vote_object[newcontestant[i - 3].voted_for].rot.x = 0.0f;
            vote_object[newcontestant[i - 3].voted_for].rot.y = angle - 5825.0f;
            vote_object[newcontestant[i - 3].voted_for].rot.z = 78.0f;
            vote_object[newcontestant[i - 3].voted_for].scale.x = 1.0f;
            vote_object[newcontestant[i - 3].voted_for].scale.y = 1.0f;
            vote_object[newcontestant[i - 3].voted_for].scale.z = 1.0f;
            light_amb.x = 1.0f;
            light_amb.y = 1.0f;
            light_amb.z = 1.0f;
            SS_DrawObject(&vote_object[newcontestant[i - 3].voted_for], NULL, 0.0f);
        } else if (LIGHT_Show_WK_Logo) {
            logo_object.pos.x = 0.0f;
            logo_object.pos.y = 1.06f - 1.0f;
            logo_object.pos.z = 0.0f;
            logo_object.rot.x = 0.0f;
            logo_object.rot.y = angle - 5825.0f;
            logo_object.rot.z = 78.0f;
            logo_object.scale.x = 1.0f;
            logo_object.scale.y = 1.0f;
            logo_object.scale.z = 1.0f;

            logo_object.pos.x = 0.0f;
            logo_object.pos.y = 0.99f - 1.0f;
            logo_object.pos.z = 0.0f;
            logo_object.rot.x = 0.0f;
            logo_object.rot.y = angle - 1.0f - 5825.0f;
            logo_object.rot.z = 78.0f;
            logo_object.scale.x = 1.004f;
            logo_object.scale.y = 1.004f;
            logo_object.scale.z = 1.004f;

            light_amb.x = 1.0f;
            light_amb.y = 1.0f;
            light_amb.z = 1.0f;
            SS_DrawObject(&logo_object, NULL, 0.0f);
        }

        // the pod, and once more upside down as its reflection in the floor
        LIGHT_DetermineNewLightValues(pod_light[i - 3].ideal_dir_light[1], pod_light[i - 3].dir_light[1], 0.001f);
        LIGHT_DetermineNewLightValues(pod_light[i - 3].ideal_dir_light[2], pod_light[i - 3].dir_light[2], 0.001f);
        LIGHT_DetermineNewLightValues(pod_light[i - 3].ideal_amb, pod_light[i - 3].amb, 0.1f);
        light_cols[0].r = pod_light[i - 3].dir_light[0][0];
        light_cols[0].g = pod_light[i - 3].dir_light[0][1];
        light_cols[0].b = pod_light[i - 3].dir_light[0][2];
        light_cols[1].r = pod_light[i - 3].dir_light[1][0];
        light_cols[1].g = pod_light[i - 3].dir_light[1][1];
        light_cols[1].b = pod_light[i - 3].dir_light[1][2];
        light_cols[2].r = pod_light[i - 3].dir_light[2][0];
        light_cols[2].g = pod_light[i - 3].dir_light[2][1];
        light_cols[2].b = pod_light[i - 3].dir_light[2][2];
        light_amb.x = pod_light[i - 3].amb[0];
        light_amb.y = pod_light[i - 3].amb[1];
        light_amb.z = pod_light[i - 3].amb[2];
        angle = (i - 5) * 5957 - 182;
        pod_object.pos.x = 0.0f;
        pod_object.pos.y = 0.0f;
        pod_object.pos.z = 0.0f;
        pod_object.rot.x = 0.0f;
        pod_object.rot.y = angle - 5825.0f;
        pod_object.rot.z = 0.0f;
        pod_object.scale.x = 1.0f;
        pod_object.scale.y = 1.0f;
        pod_object.scale.z = 1.0f;
        SS_DrawObject(&pod_object, NULL, 0.0f);

        pod_object.pos.x = 0.0f;
        pod_object.pos.y = 0.0f;
        pod_object.pos.z = 0.0f;
        pod_object.rot.x = 180.0f;
        pod_object.rot.z = NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF] - 32768.0f;
        pod_object.scale.x = 1.0f;
        pod_object.scale.y = 1.0f;
        pod_object.scale.z = 1.0f;
        SS_DrawObject(&pod_object, NULL, 0.0f);
    }
}

/*
================
LIGHT_DrawAnne

Chooses what Anne does, turns her to a contestant or to the camera, and draws her with her plinth and her
reflection. guess: her animations 2 and 3 turn her, 4 and 8 lead into a pose, and 7 and 11 lead out of it
again. Does nothing before the game has started.
================
*/
void LIGHT_DrawAnne(void)
{
    static float ideal_rot_y;
    static short anne_face_player;
    static short anne_old_whose_turn = -1;
    float temp;

    if (SS_game_state < START_THE_GAME && SS_game_state != PAUSE_MENU) {
        return;
    }
    if (anne_old_whose_turn + 1 < 6 && anne_old_whose_turn >= 5 && SS_game_state == WAITING_FOR_A_RESPONSE) {
        if (newcontestant[anne_old_whose_turn + 1].fact->player_type == 0) {
            anne_object.rot.y = newcontestant[2].ss_object.rot.y;
            anne_current_animation = 0;
            anne_current_frame = 0.0f;
            anne_plinth_object.rot.y = anne_object.rot.y;
        }
    } else if (anne_old_whose_turn == 6 && SS_game_state == WAITING_FOR_A_RESPONSE) {
        anne_object.rot.y = newcontestant[2].ss_object.rot.y;
        anne_current_animation = 0;
        anne_current_frame = 0.0f;
        anne_plinth_object.rot.y = anne_object.rot.y;
    }

    // Anne turns to the camera, or to the contestant whose turn it is
    if ((SS_game_state == SHOW_STATS || SS_game_state == GET_READY_FOR_THE_ROUND || SS_game_state == LETS_PLAY
            || SS_game_state == START_THE_CLOCK || SS_game_state == VOTING_OVER || SS_game_state == GOODBYE
            || SS_game_state == VOTE_REVEAL || SS_game_state == CALCULATE_WEAKEST_LINK || SS_game_state == WALK_OF_SHAME
            || SS_game_state == NEXT_ROUND || SS_game_state == HEAD_TO_HEAD_RESULT || SS_game_state == TIME_OVER
            || SS_game_state == TARGET_REACHED || SS_game_state == LIGHTS_FOR_FINAL_ROUND
            || SS_game_state == JB_VOTE_INTRO)
            && (anne_face_player == 0 && SS_game_state != PAUSE_MENU)) {
        ideal_rot_y = newcontestant[3].ss_object.rot.y;
        if (ideal_rot_y < anne_object.rot.y) {
            anne_current_animation = 3;
        }
        if (ideal_rot_y > anne_object.rot.y) {
            anne_current_animation = 2;
        }
        if (anne_object.rot.y == ideal_rot_y) {
            anne_current_animation = 0;
        }
        anne_current_frame = 0.0f;
        anne_plinth_object.rot.y = anne_object.rot.y;
        anne_face_player = 1;
        anne_old_whose_turn = -1;
    } else if (anne_old_whose_turn != whose_turn && whose_turn < 7 && SS_game_state != PAUSE_MENU
            && ((SS_game_state >= MEET_NEXT_CHARACTER && SS_game_state <= SAY_SPEECH)
            || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
            || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= GOODBYE)
            || SS_game_state == PREPARE_SPEECH_FOR_SUDDEN_DEATH)) {
        anne_old_whose_turn = whose_turn;
        ideal_rot_y = newcontestant[whose_turn].ss_object.rot.y;
        if (ideal_rot_y < anne_object.rot.y) {
            anne_current_animation = 3;
        }
        if (ideal_rot_y > anne_object.rot.y) {
            anne_current_animation = 2;
        }
        anne_current_frame = 0.0f;

        anne_plinth_object.rot.y = anne_object.rot.y;
        anne_face_player = 0;
    }

    if ((anne_current_animation == 3 || anne_current_animation == 2)
            && (anne_current_frame < 46.0f && anne_current_frame > 10.0f && SS_game_state != PAUSE_MENU)) {
        if (anne_current_animation == 3 && anne_object.rot.y > ideal_rot_y) {
            anne_object.rot.y -= 182.0f;
            anne_plinth_object.rot.y -= 182.0f;
        }

        if (anne_object.rot.y == ideal_rot_y) {
            temp = NuRandFloat() * 100.0f;
            if (temp <= 49.0f) {
                anne_current_animation = 8;
            } else {
                anne_current_animation = 4;
            }
            anne_current_frame = 0.0f;
            anne_change_still_anim_counter = 0;
        }
        if (anne_current_animation == 2 && anne_object.rot.y < ideal_rot_y) {
            anne_object.rot.y += 182.0f;
            anne_plinth_object.rot.y += 182.0f;
        }
    }

    // the turn is over: go on with another animation when she stands right
    if (anne_current_frame >= 46.0f && SS_game_state != PAUSE_MENU
            && (anne_current_animation == 2 || anne_current_animation == 3)) {
        anne_current_frame = 0.0f;
        if (anne_object.rot.y < ideal_rot_y && anne_object.rot.y + 182.0f > ideal_rot_y) {
            if (SS_game_state != TIME_OVER && SS_game_state != LIGHTS_FOR_FINAL_ROUND
                    && SS_game_state != START_THE_CLOCK && SS_game_state >= PREPARE_FOR_NEW_CONTESTANT
                    && SS_game_state <= JB_VOTE_INTRO) {
                anne_current_animation = 1;
            } else if (SS_game_state >= START_ABUSE && SS_game_state <= WALK_OF_SHAME) {
                anne_current_animation = 8;
            } else {
                temp = NuRandFloat() * 100.0f;
                if (temp <= 49.0f) {
                    anne_current_animation = 8;
                } else {
                    anne_current_animation = 4;
                }
                anne_change_still_anim_counter = 0;
            }
            anne_current_frame = 0.0f;
        }

        if (anne_object.rot.y > ideal_rot_y && anne_object.rot.y - 182.0f < ideal_rot_y) {
            if (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= JB_VOTE_INTRO) {
                anne_current_animation = 1;
            } else if (SS_game_state >= START_ABUSE && SS_game_state <= WALK_OF_SHAME) {
                anne_current_animation = 8;
            } else {
                temp = NuRandFloat() * 100.0f;
                if (temp <= 49.0f) {
                    anne_current_animation = 8;
                } else {
                    anne_current_animation = 4;
                }
                anne_change_still_anim_counter = 0;
            }
            anne_current_frame = 0.0f;
        }
    }

    if (anne_face_player == 1 && anne_current_frame >= 75.0f
            && (anne_current_animation == 0 || anne_current_animation == 1)
            && (SS_game_state == TARGET_REACHED || SS_game_state == TIME_OVER || SS_game_state == SHOW_STATS
            || SS_game_state == VOTING_OVER)) {
        temp = NuRandFloat() * 100.0f;
        if (temp <= 49.0f) {
            anne_current_animation = 8;
        } else {
            anne_current_animation = 4;
        }
        anne_change_still_anim_counter = 0;
        anne_current_frame = 0.0f;
    }

    if (SS_game_state < START_THE_CLOCK && SS_game_state != PAUSE_MENU) {
        anne_change_still_anim_counter = 0;
        anne_current_frame = 0.0f;
        anne_current_animation = 0;
        anne_object.rot.y = newcontestant[3].ss_object.rot.y;
        anne_plinth_object.rot.y = anne_object.rot.y;
        anne_old_whose_turn = -1;
    }

    if (anne_current_animation == 1 && anne_current_frame >= 75.0f && SS_game_state >= PREPARE_FOR_NEW_CONTESTANT
            && SS_game_state <= WAITING_FOR_A_RESPONSE) {
        temp = NuRandFloat() * 100.0f;
        if (temp <= 49.0f) {
            anne_current_animation = 8;
        } else {
            anne_current_animation = 4;
        }
        anne_change_still_anim_counter = 0;
        anne_current_frame = 0.0f;
    }

    if ((anne_current_animation == 4 || anne_current_animation == 8)
            && (anne_current_frame >= 75.0f && SS_game_state >= PREPARE_FOR_NEW_CONTESTANT
            && SS_game_state <= WAITING_FOR_A_RESPONSE)) {
        anne_current_frame = 75.0f;
    } else if (anne_current_animation == 4 && SS_game_state >= CORRECT_ANSWER && SS_game_state <= PASS
            && anne_current_frame > 70.0f) {
        anne_current_animation = 7;
        anne_current_frame = 0.0f;
    } else if (anne_current_animation == 8 && SS_game_state >= CORRECT_ANSWER && SS_game_state <= PASS
            && anne_current_frame > 70.0f) {
        anne_current_animation = 11;
        anne_current_frame = 0.0f;
    }

    if ((anne_current_animation == 7 || anne_current_animation == 11)
            && (anne_face_player == 0 && anne_current_frame > 70.0f)) {
        anne_current_animation = 0;
        anne_current_frame = 0.0f;
    }

    if (anne_current_animation == 8 && SS_game_state >= START_ABUSE && anne_old_whose_turn != whose_turn
            && anne_current_frame > 75.0f) {
        anne_current_animation = 11;
        anne_current_frame = 0.0f;
    } else if (anne_current_animation == 11 && anne_current_frame >= 75.0f && SS_game_state >= START_ABUSE
            && SS_game_state <= STRONGEST_LINK_DECIDES && anne_old_whose_turn == whose_turn) {
        anne_current_animation = 11;
        anne_current_frame = 75.0f;
    } else if (SS_game_state >= GOODBYE && anne_current_animation == 8 && anne_current_frame > 75.0f) {
        anne_current_animation = 11;
        anne_current_frame = 0.0f;
    }

    if (SS_game_state != PAUSE_MENU) {
        anne_change_still_anim_counter++;
    }
    if (anne_current_frame >= 75.0f && anne_face_player == 1 && anne_change_still_anim_counter >= 301) {
        anne_current_frame = 0.0f;
        anne_change_still_anim_counter = 0;
        if (anne_current_animation == 8) {
            anne_current_animation = 11;
        } else if (anne_current_animation == 11) {
            temp = NuRandFloat() * 100.0f;
            if (temp <= 49.0f) {
                anne_current_animation = 8;
            } else {
                anne_current_animation = 4;
            }
        } else if (anne_current_animation == 4) {
            anne_current_animation = 7;
        } else if (anne_current_animation == 7) {
            temp = NuRandFloat() * 100.0f;
            if (temp <= 49.0f) {
                anne_current_animation = 8;
            } else {
                anne_current_animation = 4;
            }
        }
    }

    // her lights turn with her
    light_amb.x = 0.9f;
    light_amb.y = 0.9f;
    light_amb.z = 0.9f;

    light_cols[0].r = 0.02815f;
    light_cols[0].g = 0.02675f;
    light_cols[0].b = 0.0169f;
    light_cols[1].r = 0.02545f;
    light_cols[1].g = 0.02495f;
    light_cols[1].b = 0.0205f;
    light_cols[2].r = 0.02545f;
    light_cols[2].g = 0.02495f;
    light_cols[2].g = 0.02495f;    // the original sets it twice
    light_cols[2].b = 0.0205f;

    if (LIGHT_State == LIGHT_STUDIO_BLACK && LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE && SS_game_state >= GOODBYE
            && SS_game_state <= WALK_OF_SHAME) {
        light_cols[0].r = 0.0f;
        light_cols[0].g = 0.0f;
        light_cols[0].b = 0.0f;
        light_cols[1].r = 0.0f;
        light_cols[1].g = 0.0f;
        light_cols[1].b = 0.0f;
        light_cols[2].r = 0.0f;
        light_cols[2].g = 0.0f;
        light_cols[2].b = 0.0f;
    }

    light_dirs[0].x = NuTrigTable[(int) (anne_object.rot.y + -16384.0f) & 0xFFFF] * 32.0f;
    light_dirs[0].y = -40.0f;
    light_dirs[0].z = NuTrigTable[(int) (anne_object.rot.y + -16384.0f + 16384.0f) & 0xFFFF] * 32.0f;

    light_dirs[1].x = NuTrigTable[(int) (anne_object.rot.y + 9102.0f) & 0xFFFF] * 32.0f;
    light_dirs[1].y = 15.0f;
    light_dirs[1].z = NuTrigTable[(int) (anne_object.rot.y + 9102.0f + 16384.0f) & 0xFFFF] * 32.0f;
    light_dirs[2].x = NuTrigTable[(int) (anne_object.rot.y - 32768.0f) & 0xFFFF] * 32.0f;
    light_dirs[2].y = 15.0f;
    light_dirs[2].z = NuTrigTable[(int) (anne_object.rot.y - 32768.0f + 16384.0f) & 0xFFFF] * 32.0f;
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuRndrSetAmbientLight(&light_amb);

    anne_object.rot.z = 0.0f;
    anne_object.rot.x = 0.0f;
    anne_object.pos.y = 0.0f;

    if (draw_anne == 1) {
        SS_DrawObject(&anne_object, anne_anim_ptr[anne_current_animation], anne_current_frame);
        SS_DrawObject(&anne_plinth_object, NULL, 0.0f);
    }

    // the reflection in the floor
    anne_object.rot.x = -32768.0f;
    temp = anne_object.pos.y;
    anne_object.pos.y = -2.0f;
    SS_DrawObject(&anne_object, anne_anim_ptr[anne_current_animation], anne_current_frame);
    anne_object.pos.y = temp;
    if (SS_game_state != PAUSE_MENU) {
        if (anne_current_animation == 2 || anne_current_animation == 3) {
            anne_current_frame = anne_current_frame < 75.0f ? anne_current_frame + 1.5 : 0.0f;
        } else if (anne_face_player == 1) {
            anne_current_frame = anne_current_frame < 75.0f ? anne_current_frame + 0.5 : 75.0f;
        } else if (SS_game_state >= CORRECT_ANSWER && SS_game_state <= PASS) {
            anne_current_frame = anne_current_frame < 75.0f ? anne_current_frame + 1.5 : 75.0f;
        } else {
            anne_current_frame = anne_current_frame < 75.0f ? anne_current_frame + 1.0f : 75.0f;
        }
    }
}

/*
================
LIGHT_TopLightBeamsRGB

Sets the ideal colour of beam i from above
================
*/
void LIGHT_TopLightBeamsRGB(short i)
{
    switch (LIGHT_Temp_State) {
    case LIGHT_STUDIO_BLUE:
        top_light_beam[i].ideal_amb[0] = 0.73f;
        top_light_beam[i].ideal_amb[1] = 1.499999f;
        top_light_beam[i].ideal_amb[2] = 2.269998f;
        break;
    case LIGHT_STUDIO_GREEN:
        top_light_beam[i].ideal_amb[0] = 0.73f;
        top_light_beam[i].ideal_amb[1] = 2.609998f;
        top_light_beam[i].ideal_amb[2] = 2.429998f;
        break;
    case LIGHT_STUDIO_BLACK:
        top_light_beam[i].ideal_amb[0] = 0.9f;
        top_light_beam[i].ideal_amb[1] = 0.9f;
        top_light_beam[i].ideal_amb[2] = 0.9f;
        if (LIGHT_Keep_Red_Lights) {
            top_light_beam[i].ideal_amb[0] = 3.079998f;
            top_light_beam[i].ideal_amb[1] = 0.0f;
            top_light_beam[i].ideal_amb[2] = 0.58f;
        }
        break;
    case LIGHT_STUDIO_RED:
        top_light_beam[i].ideal_amb[0] = 3.079998f;
        top_light_beam[i].ideal_amb[1] = 0.0f;
        top_light_beam[i].ideal_amb[2] = 0.58f;
        break;
    }
}

/*
================
LIGHT_TopLightBeamsCalcAnim

Chooses the next frame of beam i from above. It sways through the frames 0 to 100, every other beam backwards,
or stands still in frame 0.
================
*/
void LIGHT_TopLightBeamsCalcAnim(short i)
{
    if (LIGHT_Sway_Top_Beam) {
        if (i % 2 == 0) {
            top_light_beam[i].animation = 3;
            top_light_beam[i].frame_rate = -0.5f;
        } else {
            top_light_beam[i].animation = 4;
            top_light_beam[i].frame_rate = 0.5f;
        }
        if (SS_game_state != PAUSE_MENU) {
            top_light_beam[i].frame += top_light_beam[i].frame_rate;
            if (top_light_beam[i].frame < 0.0f) {
                top_light_beam[i].frame = 100.0f;
            }
            if (top_light_beam[i].frame > 100.0f) {
                top_light_beam[i].frame = 0.0f;
            }
        }
    } else if (LIGHT_Static_Top_Beam) {
        top_light_beam[i].frame = 0.0f;
        top_light_beam[i].animation = 0;
    }
}

/*
================
LIGHT_LightBeamsRGB

Sets the ideal colour of the beam behind contestant i
================
*/
void LIGHT_LightBeamsRGB(short i)
{
    switch (LIGHT_Temp_State) {
    case LIGHT_STUDIO_BLUE:
        light_beam[i].ideal_amb[0] = 0.73f;
        light_beam[i].ideal_amb[1] = 1.499999f;
        light_beam[i].ideal_amb[2] = 2.269998f;
        break;
    case LIGHT_STUDIO_GREEN:
        light_beam[i].ideal_amb[0] = 0.73f;
        light_beam[i].ideal_amb[1] = 2.609998f;
        light_beam[i].ideal_amb[2] = 2.429998f;

        light_beam[i].ideal_amb[0] = 0.44f;
        light_beam[i].ideal_amb[1] = 0.73f;
        light_beam[i].ideal_amb[2] = 0.42f;
        break;
    case LIGHT_STUDIO_BLACK:
        light_beam[i].ideal_amb[0] = 0.9f;
        light_beam[i].ideal_amb[1] = 0.9f;
        light_beam[i].ideal_amb[2] = 0.9f;
        if (LIGHT_Keep_Red_Lights) {
            light_beam[i].ideal_amb[0] = 3.079998f;
            light_beam[i].ideal_amb[1] = 0.0f;
            light_beam[i].ideal_amb[2] = 0.58f;
        }
        break;
    case LIGHT_STUDIO_RED:
        light_beam[i].ideal_amb[0] = 3.079998f;
        light_beam[i].ideal_amb[1] = 0.0f;
        light_beam[i].ideal_amb[2] = 0.58f;
        if (LIGHT_Beam_Behind_Player_White) {
            light_beam[i].ideal_amb[0] = 1.519999f;
            light_beam[i].ideal_amb[1] = 1.969999f;
            light_beam[i].ideal_amb[2] = 2.409998f;
        }

        break;
    }
}

/*
================
LIGHT_LightBeamsCalcAnim

Chooses the animation and the next frame of the beam behind contestant i: 0 stands still, 1 gets brighter up
to frame 10, 2 gets darker down to frame 0, 3 and 4 sway through the frames 0 to 100
================
*/
void LIGHT_LightBeamsCalcAnim(short i)
{
    if (LIGHT_Grow_Beam == 1) {
        light_beam[i].animation = 1;
        if (SS_game_state != PAUSE_MENU) {
            if (light_beam[i].frame < 10.0f) {
                light_beam[i].frame += light_beam[i].frame_rate;
            }
        }
    } else if (LIGHT_Dim_Beam) {
        light_beam[i].animation = 2;
        if (SS_game_state != PAUSE_MENU) {
            if (light_beam[i].frame > 0.0f) {
                light_beam[i].frame -= light_beam[i].frame_rate;
            }
        }
    } else if (LIGHT_Static_Low_Beam) {
        light_beam[i].animation = 0;
        light_beam[i].frame = 0.0f;
    } else if (LIGHT_Sway_Low_Beam) {
        if (i % 2 == 0) {
            light_beam[i].animation = 3;
            light_beam[i].frame_rate = 0.5f;
        } else {
            light_beam[i].animation = 4;
            light_beam[i].frame_rate = 0.5f;
        }

        if (SS_game_state != PAUSE_MENU) {
            if (light_beam[i].DiffSwingOffset == 1) {
                light_beam[i].frame = 76.5f;
                light_beam[i].DiffSwingOffset = 0;
            }
            light_beam[i].frame += light_beam[i].frame_rate;
            if (light_beam[i].frame < 0.0f) {
                light_beam[i].frame = 100.0f;
            }
            if (light_beam[i].frame > 100.0f) {
                light_beam[i].frame = 0.0f;
            }
        }
    }
}

/*
================
LIGHT_DrawLights

Draws the six beams from above and the seven behind the contestants
================
*/
void LIGHT_DrawLights(void)
{
    short i;
    short j;
    float range;
    float angle;

    light_cols[0].r = 0.0f;
    light_cols[0].g = 0.0f;
    light_cols[0].b = 0.0f;
    light_cols[1].r = 0.0f;
    light_cols[1].g = 0.0f;
    light_cols[1].b = 0.0f;
    light_cols[2].r = 0.0f;
    light_cols[2].g = 0.0f;
    light_cols[2].b = 0.0f;

    // the beams from above
    for (i = 0; i < 6; i++) {
        LIGHT_DetermineGameStatus(i);
        LIGHT_TopLightBeamsRGB(i);
        LIGHT_TopLightBeamsCalcAnim(i);
        LIGHT_DetermineNewLightValues(top_light_beam[i].ideal_amb, top_light_beam[i].amb, 0.1f);
        light_cols[0].r = 0.0f;
        light_cols[0].g = 0.0f;
        light_cols[0].b = 0.0f;
        light_cols[1].r = 0.0f;
        light_cols[1].g = 0.0f;
        light_cols[1].b = 0.0f;
        light_cols[2].r = 0.0f;
        light_cols[2].g = 0.0f;
        light_cols[2].b = 0.0f;
        light_amb.x = top_light_beam[i].amb[0];
        light_amb.y = top_light_beam[i].amb[1];
        light_amb.z = top_light_beam[i].amb[2];
        range = 1.0f;
        angle = (i - 3) * 5957.0f - -4369.0f;
        top_lights_ss_object.pos.x = NuTrigTable[(int) (angle - 364.0f) & 0xFFFF] * 32.0f;
        top_lights_ss_object.pos.y = 0.0f;
        top_lights_ss_object.pos.z = NuTrigTable[(int) (angle - 364.0f + 16384.0f) & 0xFFFF] * 32.0f;
        top_lights_ss_object.rot.x = 0.0f;
        top_lights_ss_object.rot.y = angle - 3095.0f;
        top_lights_ss_object.rot.z = 0.0f;
        top_lights_ss_object.scale.x = 0.5f;
        top_lights_ss_object.scale.y = 0.5f;
        top_lights_ss_object.scale.z = 0.5f;
        if (LIGHT_Dont_Draw_Top_Beam == 0) {
            SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, top_light_beam[i].frame);
        }
    }

    // the beams behind the contestants
    for (j = 0; j < 7; j++) {
        LIGHT_DetermineGameStatus(j);
        LIGHT_LightBeamsRGB(j);
        LIGHT_LightBeamsCalcAnim(j);
        LIGHT_DetermineNewLightValues(light_beam[j].ideal_amb, light_beam[j].amb, 0.1f);
        angle = (j - 3) * 6000.0f;
        range = 2.0f;
        lights_ss_object.pos.x = 0.0f;
        lights_ss_object.pos.y = -2.0f;
        lights_ss_object.pos.z = 0.0f;
        lights_ss_object.rot.x = 0.0f;
        lights_ss_object.rot.y = angle - 16384.0f;
        lights_ss_object.rot.z = 0.0f;
        lights_ss_object.scale.x = 0.1f;
        lights_ss_object.scale.y = 0.1f;
        lights_ss_object.scale.z = 0.1f;

        light_cols[0].r = 0.0f;
        light_cols[0].g = 0.0f;
        light_cols[0].b = 0.0f;
        light_cols[1].r = 0.0f;
        light_cols[1].g = 0.0f;
        light_cols[1].b = 0.0f;
        light_cols[2].r = 0.0f;
        light_cols[2].g = 0.0f;
        light_cols[2].b = 0.0f;
        light_amb.x = light_beam[j].amb[0];
        light_amb.y = light_beam[j].amb[1];
        light_amb.z = light_beam[j].amb[2];
        if (LIGHT_Dont_Draw_Low_Beam == 0
                && ((light_beam[j].SwitchedOff == 1 && light_beam[j].frame > 4.0f) || light_beam[j].SwitchedOff == 0)) {
            if (light_beam[j].animation < 3) {
                SS_DrawObject(&lights_ss_object, lights_anim_ptr, light_beam[j].frame);
            } else {
                SS_DrawObject(&lights_ss_object, lights_sweep_anim_ptr, light_beam[j].frame);
            }
        }
    }
}

/*
================
LIGHT_ReadScript

Carries out the present command of the light script, and goes on to the next one when it is done. The bits are
explained at the scripts. At the end of a script the lights go back to normal.
================
*/
void LIGHT_ReadScript(void)
{
    short i;
    short total;
    short update_instruction;

    // the game asks for the end of the flashing: let the script go to its end
    if (LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE) {
        LIGHT_Strobe = LIGHT_STUDIO_STROBING;
        LIGHT_Script.EndLightEvent = 1;
    }
    update_instruction = 0;

    // AlternateLightBeam is 1 while a beam from above isn't drawn, and 2 for one behind the contestants
    if (LIGHT_Script.AlternateLightBeam > 0 && LIGHT_IsPaused == 0) {
        LIGHT_Script.BeamSwitchFrame++;
        if (LIGHT_Script.BeamSwitchFrame >= 7) {
            LIGHT_Script.BeamSwitchFrame = 0;
            if (LIGHT_Script.AlternateLightBeam == 1) {
                LIGHT_Script.CurrentTopLight = LIGHT_Script.CurrentTopLight < 6 ? LIGHT_Script.CurrentTopLight + 1 : 0;
                LIGHT_Script.AlternateLightBeam = 2;
            } else if (LIGHT_Script.AlternateLightBeam == 2) {
                LIGHT_Script.CurrentBottomLight = LIGHT_Script.CurrentBottomLight < 6
                        ? LIGHT_Script.CurrentBottomLight + 1 : 0;
                LIGHT_Script.AlternateLightBeam = 1;
            }
        }
    }

    if (*LIGHT_Script.CurrentCommand & 0x400) {
        for (i = 0; i < 7; i++) {
            light_beam[i].frame_rate = 0.2f;
            top_light_beam[i].frame_rate = 0.2f;
        }
        LIGHT_frame_delay = 2;
        update_instruction = 1;
    }
    if (*LIGHT_Script.CurrentCommand & 0x800) {
        for (i = 0; i < 7; i++) {
            light_beam[i].frame_rate = 0.5f;
            top_light_beam[i].frame_rate = 0.5f;
        }
        LIGHT_frame_delay = 2;
        update_instruction = 1;
    }
    if (*LIGHT_Script.CurrentCommand & 0x4000) {
        LIGHT_Script.KeepRedLights = 1;
    }
    if (*LIGHT_Script.CurrentCommand & 0x2000) {
        LIGHT_Script.NoStageChange = 1;
    }
    if (*LIGHT_Script.CurrentCommand & 0x20) {
        for (i = 0; i < 7; i++) {
            light_beam[i].SwitchedOff = 1;
            top_light_beam[i].SwitchedOff = 1;
        }
        update_instruction = 1;
    }
    if (*LIGHT_Script.CurrentCommand & 0x10) {
        if (LIGHT_Script.AlternateLightBeam <= 0) {
            LIGHT_Script.AlternateLightBeam = 2;
        }
        update_instruction = 1;
    }

    if (*LIGHT_Script.CurrentCommand & 0x8) {
        LIGHT_State = LIGHT_STUDIO_GREEN;
    }
    if (*LIGHT_Script.CurrentCommand & 0x4) {
        LIGHT_State = LIGHT_STUDIO_BLUE;
    }
    if (*LIGHT_Script.CurrentCommand & 0x2) {
        LIGHT_State = LIGHT_STUDIO_RED;
    }
    if (*LIGHT_Script.CurrentCommand & 0x1) {
        LIGHT_State = LIGHT_STUDIO_BLACK;
    }

    if (*LIGHT_Script.CurrentCommand & 0x80) {
        LIGHT_Script.BeamStatus = 2;
        total = 0;
        for (i = 0; i < 7; i++) {
            if (light_beam[i].frame >= 10.0f) {
                total++;
            }
        }
        if (total >= 6) {
            update_instruction = 1;
        }
    }
    if (*LIGHT_Script.CurrentCommand & 0x40) {
        LIGHT_Script.BeamStatus = 1;
        total = 0;
        for (i = 0; i < 7; i++) {
            if (light_beam[i].frame <= 0.0f) {
                total++;
            }
        }
        if (total >= 6) {
            update_instruction = 1;
        }
    }
    if (*LIGHT_Script.CurrentCommand & 0x1000) {
        LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
        LIGHT_Script.CurrentLightingScript = LIGHT_Script_Empty;
        LIGHT_Script.CurrentCommand = LIGHT_Script.CurrentLightingScript;
        LIGHT_Script.AlternateLightBeam = 0;
        LIGHT_Script.BeamStatus = 0;
        LIGHT_Script.CurrentBottomLight = 0;
        LIGHT_Script.CurrentTopLight = 0;
        LIGHT_Script.EndLightEvent = 0;
        LIGHT_Script.NoStageChange = 0;
        LIGHT_Script.KeepRedLights = 0;
        LIGHT_Script.BeamSwitchFrame = 0;
        for (i = 0; i < 7; i++) {
            light_beam[i].SwitchedOff = 0;
            top_light_beam[i].SwitchedOff = 0;
            character_light[i].highlighting_value = 4.0f;
            character_light[i].dimming_value = 4.0f;
            if (i % 2 == 0) {
                light_beam[i].DiffSwingOffset = 1;
            }
        }
        LIGHT_Script.StartOfLoop = LIGHT_Script.CurrentLightingScript;
        old_whose_turn = whose_turn;
    }
    if (*LIGHT_Script.CurrentCommand & 0x200) {
        LIGHT_Script.StartOfLoop = LIGHT_Script.CurrentCommand;
        update_instruction = 1;
    }
    if (*LIGHT_Script.CurrentCommand & 0x100) {
        if (LIGHT_Script.EndLightEvent != 1) {
            LIGHT_Script.CurrentCommand = LIGHT_Script.StartOfLoop;
        } else {
            LIGHT_Script.CurrentCommand++;
        }
    } else if (update_instruction == 1) {
        LIGHT_Script.CurrentCommand++;
    }
}

/*
================
LIGHT_DrawStudio

Draws the whole studio once for each picture: runs the light script while the lights flash, moves the lights
towards the colour in LIGHT_State, and draws the floor, the crowd, the beams, Anne and the pods. In the menus
there are no beams, and only Anne's plinth.
================
*/
void LIGHT_DrawStudio(void)
{
    short IsPaused = 0;

    // while the game is paused, light it as it was before
    LIGHT_IsPaused = 0;
    if (SS_game_state == PAUSE_MENU) {
        SS_game_state = store_SS_game_state;
        IsPaused = 1;
        LIGHT_IsPaused = 1;
    }

    // the game asks for flashing lights: start a script
    if (LIGHT_Strobe == LIGHT_STUDIO_RED_BLACK) {
        LIGHT_Strobe = LIGHT_STUDIO_STROBING;
        if (SS_game_state == TARGET_REACHED || SS_game_state == TIME_OVER) {
            LIGHT_Script.CurrentLightingScript = LIGHT_Script_PrepareToVote;
        }
        if (SS_game_state == VOTING_OVER) {
            LIGHT_Script.CurrentLightingScript = LIGHT_Script_VotingOver;
        }
        LIGHT_Script.CurrentCommand = LIGHT_Script.CurrentLightingScript;
    }

    if (LIGHT_Strobe == LIGHT_STUDIO_BLUE_GREEN) {
        LIGHT_Strobe = LIGHT_STUDIO_STROBING;
        if (SS_game_state == TARGET_REACHED || SS_game_state == TIME_OVER) {
            LIGHT_Script.CurrentLightingScript = LIGHT_Script_EndOfRound;
        }
        if (SS_game_state == START_THE_CLOCK) {
            LIGHT_Script.CurrentLightingScript = LIGHT_Script_StartRound;
        }
        LIGHT_Script.CurrentCommand = LIGHT_Script.CurrentLightingScript;
    }

    if (LIGHT_Strobe == LIGHT_STUDIO_STROBING || LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE) {
        LIGHT_ReadScript();
    }

    // choose the stage of the contestants' floor that has the colour
    switch (LIGHT_State) {
    case LIGHT_STUDIO_GREEN:
        LIGHT_ideal_transition = 18;
        break;
    case LIGHT_STUDIO_BLUE:
        LIGHT_ideal_transition = 9;
        break;
    case LIGHT_STUDIO_RED:
        LIGHT_ideal_transition = 27;
        break;
    case LIGHT_STUDIO_BLACK:
        LIGHT_ideal_transition = 0;
        break;
    }

    LIGHT_transition_temp++;

    if (SS_game_state < START_OF_TRANSITION_TO_GAME && SS_game_state != PAUSE_MENU) {
        LIGHT_transition = LIGHT_ideal_transition;
        LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
    }

    if (SS_game_state < SAY_SPEECH && SS_game_state != PAUSE_MENU) {
        LIGHT_transition = LIGHT_ideal_transition;
        LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
    }

    if (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE && SS_game_state != PAUSE_MENU) {
        LIGHT_frame_delay = 5;
    }

    // the next stage of the floor. The stages are a ring: 0 black, 9 blue, 18 green, 27 red, 35 the last before black
    if (LIGHT_transition_temp >= LIGHT_frame_delay && SS_game_state != PAUSE_MENU && LIGHT_IsPaused == 0
            && LIGHT_Script.NoStageChange == 0) {
        LIGHT_transition_temp = 0;

        if (SS_game_state >= GOODBYE && LIGHT_ideal_transition == 0 && LIGHT_transition != LIGHT_ideal_transition) {
            LIGHT_transition--;
        } else {
            if (LIGHT_ideal_transition == 27 && LIGHT_transition == 0) {
                LIGHT_transition = 35;
            }

            if (LIGHT_ideal_transition == 0 && LIGHT_transition == 35) {
                LIGHT_transition = 0;
            }
            if (LIGHT_transition < LIGHT_ideal_transition && LIGHT_ideal_transition) {
                LIGHT_transition++;
            }
            if (LIGHT_transition > LIGHT_ideal_transition && LIGHT_ideal_transition) {
                LIGHT_transition--;
            }

            if (LIGHT_transition > LIGHT_ideal_transition && LIGHT_transition < 35 && LIGHT_ideal_transition == 0) {
                LIGHT_transition++;
            }
        }
    }

    light_cols[0].r = 0.0f;
    light_cols[0].g = 0.0f;
    light_cols[0].b = 0.0f;
    light_cols[1].r = 0.0f;
    light_cols[1].g = 0.0f;
    light_cols[1].b = 0.0f;
    light_cols[2].r = 0.0f;
    light_cols[2].g = 0.0f;
    light_cols[2].b = 0.0f;

    // move the light of each part of the studio towards the present colour. For the segment nothing is drawn
    switch (LIGHT_State) {
    case LIGHT_STUDIO_BLUE:
        LIGHT_amb_centre.ideal_amb[0] = 1.009999f;
        LIGHT_amb_centre.ideal_amb[1] = 1.009999f;
        LIGHT_amb_centre.ideal_amb[2] = 0.85f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_centre.ideal_amb, LIGHT_amb_centre.amb, 0.1f);

        LIGHT_amb_crowd.ideal_amb[0] = 0.76f;
        LIGHT_amb_crowd.ideal_amb[1] = 1.529999f;
        LIGHT_amb_crowd.ideal_amb[2] = 2.169998f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_crowd.ideal_amb, LIGHT_amb_crowd.amb, 0.1f);

        LIGHT_amb_segment.ideal_amb[0] = 2.0f;
        LIGHT_amb_segment.ideal_amb[1] = 2.0f;
        LIGHT_amb_segment.ideal_amb[2] = 2.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_segment.ideal_amb, LIGHT_amb_segment.amb, 0.1f);

        LIGHT_amb_contestant_stage.ideal_amb[0] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[1] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[2] = 0.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_contestant_stage.ideal_amb, LIGHT_amb_contestant_stage.amb, 0.1f);

        LIGHT_amb_fullbright.ideal_amb[0] = 1.0f;
        LIGHT_amb_fullbright.ideal_amb[1] = 1.0f;
        LIGHT_amb_fullbright.ideal_amb[2] = 1.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_fullbright.ideal_amb, LIGHT_amb_fullbright.amb, 0.1f);
        break;
    case LIGHT_STUDIO_GREEN:
        LIGHT_amb_centre.ideal_amb[0] = 1.009999f;
        LIGHT_amb_centre.ideal_amb[1] = 1.009999f;
        LIGHT_amb_centre.ideal_amb[2] = 0.85f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_centre.ideal_amb, LIGHT_amb_centre.amb, 0.1f);

        LIGHT_amb_crowd.ideal_amb[0] = 0.76f;
        LIGHT_amb_crowd.ideal_amb[1] = 1.529999f;
        LIGHT_amb_crowd.ideal_amb[2] = 2.169998f;

        LIGHT_amb_crowd.ideal_amb[0] = 0.44f;
        LIGHT_amb_crowd.ideal_amb[1] = 0.73f;
        LIGHT_amb_crowd.ideal_amb[2] = 0.42f;

        LIGHT_DetermineNewLightValues(LIGHT_amb_crowd.ideal_amb, LIGHT_amb_crowd.amb, 0.1f);

        LIGHT_amb_segment.ideal_amb[0] = 2.0f;
        LIGHT_amb_segment.ideal_amb[1] = 2.0f;
        LIGHT_amb_segment.ideal_amb[2] = 2.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_segment.ideal_amb, LIGHT_amb_segment.amb, 0.1f);

        LIGHT_amb_contestant_stage.ideal_amb[0] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[1] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[2] = 0.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_contestant_stage.ideal_amb, LIGHT_amb_contestant_stage.amb, 0.1f);

        LIGHT_amb_fullbright.ideal_amb[0] = 1.0f;
        LIGHT_amb_fullbright.ideal_amb[1] = 1.0f;
        LIGHT_amb_fullbright.ideal_amb[2] = 1.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_fullbright.ideal_amb, LIGHT_amb_fullbright.amb, 0.1f);
        break;
    case LIGHT_STUDIO_RED:
        LIGHT_amb_centre.ideal_amb[0] = 1.009999f;
        LIGHT_amb_centre.ideal_amb[1] = 0.969999f;
        LIGHT_amb_centre.ideal_amb[2] = 0.38f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_centre.ideal_amb, LIGHT_amb_centre.amb, 0.1f);

        LIGHT_amb_crowd.ideal_amb[0] = 2.259998f;
        LIGHT_amb_crowd.ideal_amb[1] = 0.21f;
        LIGHT_amb_crowd.ideal_amb[2] = 0.49f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_crowd.ideal_amb, LIGHT_amb_crowd.amb, 0.1f);

        LIGHT_amb_segment.ideal_amb[0] = 2.259998f;
        LIGHT_amb_segment.ideal_amb[1] = 0.21f;
        LIGHT_amb_segment.ideal_amb[2] = 0.49f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_segment.ideal_amb, LIGHT_amb_segment.amb, 0.1f);

        LIGHT_amb_contestant_stage.ideal_amb[0] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[1] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[2] = 0.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_contestant_stage.ideal_amb, LIGHT_amb_contestant_stage.amb, 0.1f);

        LIGHT_amb_fullbright.ideal_amb[0] = 1.0f;
        LIGHT_amb_fullbright.ideal_amb[1] = 1.0f;
        LIGHT_amb_fullbright.ideal_amb[2] = 1.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_fullbright.ideal_amb, LIGHT_amb_fullbright.amb, 0.1f);
        break;
    case LIGHT_STUDIO_BLACK:
        if (SS_game_state != VOTING_OVER && SS_game_state < GOODBYE && LIGHT_Strobe != LIGHT_STUDIO_STROBING) {
            LIGHT_amb_centre.ideal_amb[0] = 0.0f;
            LIGHT_amb_centre.ideal_amb[1] = 0.0f;
            LIGHT_amb_centre.ideal_amb[2] = 0.0f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_centre.ideal_amb, LIGHT_amb_centre.amb, 0.1f);

            LIGHT_amb_crowd.ideal_amb[0] = 2.259998f;
            LIGHT_amb_crowd.ideal_amb[1] = 0.21f;
            LIGHT_amb_crowd.ideal_amb[2] = 0.49f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_crowd.ideal_amb, LIGHT_amb_crowd.amb, 0.1f);

            LIGHT_amb_segment.ideal_amb[0] = 2.259998f;
            LIGHT_amb_segment.ideal_amb[1] = 0.21f;
            LIGHT_amb_segment.ideal_amb[2] = 0.49f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_segment.ideal_amb, LIGHT_amb_segment.amb, 0.1f);
        } else if (SS_game_state < GOODBYE || LIGHT_Strobe == LIGHT_STUDIO_STROBING) {
            LIGHT_amb_centre.ideal_amb[0] = 1.009999f;
            LIGHT_amb_centre.ideal_amb[1] = 0.969999f;
            LIGHT_amb_centre.ideal_amb[2] = 0.38f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_centre.ideal_amb, LIGHT_amb_centre.amb, 0.1f);

            LIGHT_amb_crowd.ideal_amb[0] = 2.069999f;
            LIGHT_amb_crowd.ideal_amb[1] = 0.59f;
            LIGHT_amb_crowd.ideal_amb[2] = 0.24f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_crowd.ideal_amb, LIGHT_amb_crowd.amb, 0.1f);

            LIGHT_amb_segment.ideal_amb[0] = 2.259998f;
            LIGHT_amb_segment.ideal_amb[1] = 0.21f;
            LIGHT_amb_segment.ideal_amb[2] = 0.49f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_segment.ideal_amb, LIGHT_amb_segment.amb, 0.1f);
        } else if (SS_game_state >= GOODBYE) {
            LIGHT_amb_centre.ideal_amb[0] = 0.0f;
            LIGHT_amb_centre.ideal_amb[1] = 0.0f;
            LIGHT_amb_centre.ideal_amb[2] = 0.0f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_centre.ideal_amb, LIGHT_amb_centre.amb, 0.1f);

            LIGHT_amb_crowd.ideal_amb[0] = 0.76f;
            LIGHT_amb_crowd.ideal_amb[1] = 1.529999f;
            LIGHT_amb_crowd.ideal_amb[2] = 2.169998f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_crowd.ideal_amb, LIGHT_amb_crowd.amb, 0.1f);

            LIGHT_amb_segment.ideal_amb[0] = 0.5f;
            LIGHT_amb_segment.ideal_amb[1] = 0.5f;
            LIGHT_amb_segment.ideal_amb[2] = 0.5f;
            LIGHT_DetermineNewLightValues(LIGHT_amb_segment.ideal_amb, LIGHT_amb_segment.amb, 0.1f);
        }
        LIGHT_amb_contestant_stage.ideal_amb[0] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[1] = 0.0f;
        LIGHT_amb_contestant_stage.ideal_amb[2] = 0.0f;
        LIGHT_DetermineNewLightValues(LIGHT_amb_contestant_stage.ideal_amb, LIGHT_amb_contestant_stage.amb, 0.1f);

        if (SS_game_state >= GOODBYE) {
            if (IsPaused == 0) {
                spot_light_offset = 0.5f;
            } else {
                spot_light_offset = 0.0f;
            }
            light_amb.x = 0.1f;
            light_amb.y = 0.1f;
            light_amb.z = 0.1f;
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            if (IsPaused == 0) {
                NuGScnRndr2(multi_nu_scene_ptr[3], spot_light_offset);
            } else {
                NuGScnRndr2(multi_nu_scene_ptr[3], 0.0f);
            }
        }
        break;
    }

    // draw the studio: the floor in the middle, the crowd, the contestants' floor, and what is always bright
    light_amb.x = LIGHT_amb_centre.amb[0];
    light_amb.y = LIGHT_amb_centre.amb[1];
    light_amb.z = LIGHT_amb_centre.amb[2];
    NuRndrSetAmbientLight(&light_amb);
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuGScnRndr(multi_nu_scene_ptr[0]);

    light_amb.x = LIGHT_amb_crowd.amb[0];
    light_amb.y = LIGHT_amb_crowd.amb[1];
    light_amb.z = LIGHT_amb_crowd.amb[2];
    NuRndrSetAmbientLight(&light_amb);
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuGScnRndr(multi_nu_scene_ptr[1]);

    light_amb.x = LIGHT_amb_contestant_stage.amb[0];
    light_amb.y = LIGHT_amb_contestant_stage.amb[1];
    light_amb.z = LIGHT_amb_contestant_stage.amb[2];
    NuRndrSetAmbientLight(&light_amb);
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuGScnRndr(contestant_floor[LIGHT_transition]);

    light_amb.x = LIGHT_amb_fullbright.amb[0];
    light_amb.y = LIGHT_amb_fullbright.amb[1];
    light_amb.z = LIGHT_amb_fullbright.amb[2];
    NuRndrSetAmbientLight(&light_amb);
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuGScnRndr(multi_nu_scene_ptr[2]);

    if (IsPaused) {
        SS_game_state = PAUSE_MENU;
        IsPaused = 0;
    }

    if (SS_game_state >= PAUSE_MENU || SS_game_state == PAUSE_MENU) {
        LIGHT_DrawLights();
        LIGHT_DrawAnne();
    } else if (SS_game_state < PAUSE_MENU) {
        anne_plinth_object.rot.x = 0.0f;
        anne_plinth_object.rot.y = -16384.0f;
        anne_plinth_object.rot.z = 0.0f;
        SS_DrawObject(&anne_plinth_object, NULL, 0.0f);
    }
    LIGHT_DrawBits();
    LIGHT_IsPaused = 0;
}
