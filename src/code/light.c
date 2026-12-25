// light.c -- the light of the studio: contestants, pods, Anne, the beams and the floor, in the colours blue,
// green, red and black

#include "common.h"

short LIGHT_transition = 18;
short LIGHT_ideal_transition = 18;
short LIGHT_transition_stage = 0;
short LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
float character_dimming_value = 1.0f;
float character_highlighting_value = 4.0f;
float pod_highlighting_value = 4.0f;
float pod_dimming_value = 1.0f;
float spot_light_frame = 0.0f;
float light_scale = 0.01f;
short old_whose_turn = 0;
short light_to_blank = 0;
float light_frame = 0.0f;
float dim_light_frame = 10.0f;
float sweep_light_frame = 25.0f;
float sweep_light_frame2 = 25.0f;
float sweep_light_offset = 0.01f;
float ideal_amb_x = 0.0f;
float ideal_amb_y = 0.0f;
float ideal_amb_z = 0.0f;
short light_cycle_frame = 0;
short light_cycle_switch = 0;
short blank_light1 = -1;
short blank_light2 = -1;
short updated_blank_light = 0;
short red_light_count_down = 60;
short need_to_catchup = 1;
float anne_current_frame = 0.0f;
short anne_current_animation = 0;
int anne_change_still_anim_counter = 0;
short LIGHT_State;
short LIGHT_old_state;
short LIGHT_transition_temp;
float ideal_floor_amb_x;
float ideal_floor_amb_y;
float ideal_floor_amb_z;
float old_floor_amb_x;
float old_floor_amb_y;
float old_floor_amb_z;
float spot_light_offset;

/*
================
LIGHT_LightCharacter

Sets the lights for contestant i, for the next object that is drawn without lights of its own. The colour is
that of the studio; the one whose turn it is is bright, all others are dark.
================
*/
void LIGHT_LightCharacter(int i)
{
    int DrawLights_old_LIGHT_State;
    float temp[3];
    float range;
    float angle;
    short IsPaused;

    IsPaused = 0;

    // while the game is paused, light it as it was before
    if (SS_game_state == PAUSE_MENU) {
        IsPaused = 1;
        SS_game_state = store_SS_game_state;
    }

    range = 2.0f;
    angle = (i - 3) * 6000.0f;
    temp[0] = light_amb.x;
    temp[1] = light_amb.y;
    temp[2] = light_amb.z;
    DrawLights_old_LIGHT_State = LIGHT_State;
    // in green light every other contestant is blue
    if (LIGHT_State == LIGHT_STUDIO_GREEN && i % 2 == 0) {
        LIGHT_State = LIGHT_STUDIO_BLUE;
    }
    switch (LIGHT_State) {
    case LIGHT_STUDIO_BLUE:
        light_cols[0].r = 0.0317f;
        light_cols[0].g = 0.0308f;
        light_cols[0].b = 0.0219f;
        light_cols[1].r = 0.009f;
        light_cols[1].g = 0.0166f;
        light_cols[1].b = 0.0271f;
        light_cols[2].r = 0.009f;
        light_cols[2].g = 0.0166f;
        light_cols[2].b = 0.0271f;
        light_amb.x = 0.91f;
        light_amb.y = 1.03f;
        light_amb.z = 1.1f;
        break;
    case LIGHT_STUDIO_GREEN:
        light_cols[0].r = 0.0317f;
        light_cols[0].g = 0.0308f;
        light_cols[0].b = 0.0219f;
        light_cols[1].r = 0.009f;
        light_cols[1].g = 0.0259f;
        light_cols[1].b = 0.0241f;
        light_cols[2].r = 0.009f;
        light_cols[2].g = 0.0259f;
        light_cols[2].b = 0.0241f;
        light_amb.x = 0.91f;
        light_amb.y = 1.1f;
        light_amb.z = 1.03f;
        break;
    case LIGHT_STUDIO_BLACK:
        light_cols[0].r = 0.025f;
        light_cols[0].g = 0.0241f;
        light_cols[0].b = 0.0171f;
        light_cols[1].r = 0.004f;
        light_cols[1].g = 0.004f;
        light_cols[1].b = 0.004f;
        light_cols[2].r = 0.004f;
        light_cols[2].g = 0.004f;
        light_cols[2].b = 0.004f;
        light_amb.x = 0.5f;
        light_amb.y = 0.5f;
        light_amb.z = 0.5f;
        if (draw_anne == 0) {
            light_amb.x = 2.5f;
            light_amb.y = 2.5f;
            light_amb.z = 3.1f;
        }
        break;
    case LIGHT_STUDIO_RED:
        light_cols[0].r = 0.0317f;
        light_cols[0].g = 0.0308f;
        light_cols[0].b = 0.0219f;
        light_cols[1].r = 0.0279f;
        light_cols[1].g = 0.0046f;
        light_cols[1].b = 0.0023f;
        light_cols[2].r = 0.0279f;
        light_cols[2].g = 0.0046f;
        light_cols[2].b = 0.0023f;
        light_amb.x = 0.95f;
        light_amb.y = 0.88f;
        light_amb.z = 0.88f;
        if (i == whose_turn && SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= VOTE_REVEAL
                && light_frame >= 0.1) {
            light_cols[0].r = 0.0317f;
            light_cols[0].g = 0.0308f;
            light_cols[0].b = 0.0219f;
            light_cols[1].r = 0.0317f;
            light_cols[1].g = 0.0317f;
            light_cols[1].b = 0.0278f;
            light_cols[2].r = 0.0317f;
            light_cols[2].g = 0.0317f;
            light_cols[2].b = 0.0278f;
            light_amb.x = 0.5f;
            light_amb.y = 0.5f;
            light_amb.z = 0.5f;
        } else if (i == whose_turn && (SS_game_state == SHOW_STATS || SS_game_state == CALCULATE_WEAKEST_LINK)
                && light_frame >= 0.1) {
            light_cols[0].r = 0.0317f;
            light_cols[0].g = 0.0308f;
            light_cols[0].b = 0.0219f;
            light_cols[1].r = 0.0317f;
            light_cols[1].g = 0.0317f;
            light_cols[1].b = 0.0278f;
            light_cols[2].r = 0.0317f;
            light_cols[2].g = 0.0317f;
            light_cols[2].b = 0.0278f;
            light_amb.x = 0.5f;
            light_amb.y = 0.5f;
            light_amb.z = 0.5f;
        }
        break;
    }
    LIGHT_State = DrawLights_old_LIGHT_State;

    // the contestant whose turn is over gets darker
    if (i == old_whose_turn && old_whose_turn != whose_turn
            && ((SS_game_state >= GET_READY_FOR_THE_ROUND && SS_game_state <= SAY_SPEECH)
            || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
            || (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= HUMAN_VOTING)
            || (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= START_ABUSE)
            || (SS_game_state == SHOW_STATS && track_playing < 7)
            || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= WALK_OF_SHAME)
            || (SS_game_state >= HEAD_TO_HEAD && SS_game_state < END_OF_MAIN_GAME))) {
        character_highlighting_value = 4.0f;
        if (IsPaused != 1) {
            character_dimming_value = character_dimming_value < 4.0f ? character_dimming_value + 0.2 : 4.0f;
        }
        light_amb.x /= character_dimming_value;
        light_amb.y /= character_dimming_value;
        light_amb.z /= character_dimming_value;
        light_cols[0].r /= character_dimming_value;
        light_cols[0].g /= character_dimming_value;
        light_cols[0].b /= character_dimming_value;
    }

    // the contestant whose turn it is gets brighter
    if (i == whose_turn && old_whose_turn == whose_turn && character_highlighting_value >= 1.0f
            && ((SS_game_state >= GET_READY_FOR_THE_ROUND && SS_game_state <= SAY_SPEECH)
            || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
            || (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= HUMAN_VOTING)
            || (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= START_ABUSE)
            || (SS_game_state == SHOW_STATS && track_playing < 7)
            || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= WALK_OF_SHAME)
            || (SS_game_state >= HEAD_TO_HEAD && SS_game_state < END_OF_MAIN_GAME))) {
        character_dimming_value = 1.0f;
        if (IsPaused != 1) {
            character_highlighting_value = character_highlighting_value > 1.1 ? character_highlighting_value - 0.1
                    : 1.0f;
        }
        light_amb.x /= character_highlighting_value;
        light_amb.y /= character_highlighting_value;
        light_amb.z /= character_highlighting_value;
        light_cols[0].r /= character_highlighting_value;
        light_cols[0].g /= character_highlighting_value;
        light_cols[0].b /= character_highlighting_value;
    }

    // everybody else is dark
    if (SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED || SS_game_state == LETS_PLAY
            || SS_game_state == START_THE_CLOCK || SS_game_state == JB_VOTE_INTRO || SS_game_state == VOTING_OVER
            || SS_game_state == HEAD_TO_HEAD || SS_game_state == SUDDEN_DEATH
            || (i != whose_turn && i != old_whose_turn) || (i == whose_turn && old_whose_turn != whose_turn)) {
        light_amb.x /= 4.0f;
        light_amb.y /= 4.0f;
        light_amb.z /= 4.0f;

        light_cols[0].r /= 4.0f;
        light_cols[0].g /= 4.0f;
        light_cols[0].b /= 4.0f;
    }

    // one light from the front and two from the sides
    light_dirs[0].x = (range + 32.0f) * NuTrigTable[(int) (angle - 32768.0f) & 0xFFFF];
    light_dirs[0].y = 0.0f;
    light_dirs[0].z = (range + 32.0f) * NuTrigTable[(int) (angle - 32768.0f + 16384.0f) & 0xFFFF];
    light_dirs[1].x = (range + 32.0f) * NuTrigTable[(int) (angle + 9102.0f) & 0xFFFF];
    light_dirs[1].y = newcontestant[i].ss_object.pos.y - 2.0f;
    light_dirs[1].z = (range + 32.0f) * NuTrigTable[(int) (angle + 9102.0f + 16384.0f) & 0xFFFF];
    light_dirs[2].x = (range + 32.0f) * NuTrigTable[(int) (angle - 9102.0f) & 0xFFFF];
    light_dirs[2].y = newcontestant[i].ss_object.pos.y - 2.0f;
    light_dirs[2].z = (range + 32.0f) * NuTrigTable[(int) (angle - 9102.0f + 16384.0f) & 0xFFFF];
    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuRndrSetAmbientLight(&light_amb);

    if (IsPaused == 1) {
        SS_game_state = PAUSE_MENU;
    }
}

/*
================
LIGHT_DrawBits

Draws the seven pods with their reflection, name and glow, and on each the logo or the vote of its contestant
================
*/
void LIGHT_DrawBits(void)
{
    int i;
    int DrawLights_old_LIGHT_State;
    float angle;
    float range;
    float light_temp[3];
    short IsPaused;

    IsPaused = 0;

    // while the game is paused, light it as it was before
    if (SS_game_state == PAUSE_MENU) {
        IsPaused = 1;
        SS_game_state = store_SS_game_state;
    }

    for (i = 3; i < 10; i++) {
        range = 2.0f;
        angle = (i - 0.4 - 3.0) * 6000.0;
        light_temp[0] = light_amb.x;
        light_temp[1] = light_amb.y;
        light_temp[2] = light_amb.z;
        if (SS_game_state >= PAUSE_MENU) {
            DrawLights_old_LIGHT_State = LIGHT_State;
            if (LIGHT_State == LIGHT_STUDIO_GREEN && i % 2) {
                LIGHT_State = LIGHT_STUDIO_BLUE;
            }

            switch (LIGHT_State) {
            case LIGHT_STUDIO_BLUE:
                light_cols[0].r = 0.0192f;
                light_cols[0].g = 0.0182f;
                light_cols[0].b = 0.0132f;
                light_cols[1].r = 0.009f;
                light_cols[1].g = 0.0166f;
                light_cols[1].b = 0.0271f;
                light_cols[2].r = 0.009f;
                light_cols[2].g = 0.0166f;
                light_cols[2].b = 0.0271f;
                light_amb.x = 0.99f;
                light_amb.y = 1.1f;
                light_amb.z = 1.06f;
                break;
            case LIGHT_STUDIO_GREEN:
                light_cols[0].r = 0.0192f;
                light_cols[0].g = 0.0182f;
                light_cols[0].b = 0.0132f;
                light_cols[1].r = 0.009f;
                light_cols[1].g = 0.0259f;
                light_cols[1].b = 0.0241f;
                light_cols[2].r = 0.009f;
                light_cols[2].g = 0.0259f;
                light_cols[2].b = 0.0241f;
                light_amb.x = 0.99f;
                light_amb.y = 1.17f;
                light_amb.z = 0.99f;
                break;
            case LIGHT_STUDIO_BLACK:
                light_cols[0].r = 0.025f;
                light_cols[0].g = 0.025f;
                light_cols[0].b = 0.023f;
                light_cols[1].r = 0.004f;
                light_cols[1].g = 0.004f;
                light_cols[1].b = 0.004f;
                light_cols[2].r = 0.004f;
                light_cols[2].g = 0.004f;
                light_cols[2].b = 0.004f;
                light_amb.x = 0.5f;
                light_amb.y = 0.5f;
                light_amb.z = 0.5f;
                if (draw_anne == 0) {
                    light_amb.x = 1.7f;
                    light_amb.y = 1.7f;
                    light_amb.z = 2.9f;
                }
                break;
            case LIGHT_STUDIO_RED:
                light_cols[0].r = 0.0192f;
                light_cols[0].g = 0.0182f;
                light_cols[0].b = 0.0132f;
                light_cols[1].r = 0.0279f;
                light_cols[1].g = 0.0046f;
                light_cols[1].b = 0.0023f;
                light_cols[2].r = 0.0279f;
                light_cols[2].g = 0.0046f;
                light_cols[2].b = 0.0023f;
                light_amb.x = 1.03f;
                light_amb.y = 0.95f;
                light_amb.z = 0.84f;
                if (i - 3 == whose_turn && SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= VOTE_REVEAL
                        && light_frame >= 0.1) {
                    light_cols[0].r = 0.0317f;
                    light_cols[0].g = 0.0308f;
                    light_cols[0].b = 0.0219f;
                    light_cols[1].r = 0.0317f;
                    light_cols[1].g = 0.0317f;
                    light_cols[1].b = 0.0278f;
                    light_cols[2].r = 0.0317f;
                    light_cols[2].g = 0.0317f;
                    light_cols[2].b = 0.0278f;
                    light_amb.x = 0.5f;
                    light_amb.y = 0.5f;
                    light_amb.z = 0.5f;
                } else if (i - 3 == whose_turn
                        && (SS_game_state == SHOW_STATS || SS_game_state == CALCULATE_WEAKEST_LINK)
                        && light_frame >= 0.1) {
                    light_cols[0].r = 0.0317f;
                    light_cols[0].g = 0.0308f;
                    light_cols[0].b = 0.0219f;
                    light_cols[1].r = 0.0317f;
                    light_cols[1].g = 0.0317f;
                    light_cols[1].b = 0.0278f;
                    light_cols[2].r = 0.0317f;
                    light_cols[2].g = 0.0317f;
                    light_cols[2].b = 0.0278f;
                    light_amb.x = 0.5f;
                    light_amb.y = 0.5f;
                    light_amb.z = 0.5f;
                }
                break;
            }
            LIGHT_State = DrawLights_old_LIGHT_State;
        }

        // the pod whose turn is over gets darker
        if (i - 3 == old_whose_turn && old_whose_turn != whose_turn && dim_light_frame >= 0.0f
                && ((SS_game_state >= GET_READY_FOR_THE_ROUND && SS_game_state <= SAY_SPEECH)
                || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
                || (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= HUMAN_VOTING)
                || (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= START_ABUSE)
                || (SS_game_state == SHOW_STATS && track_playing < 7)
                || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= GOODBYE)
                || (SS_game_state >= HEAD_TO_HEAD && SS_game_state < END_OF_MAIN_GAME))) {
            pod_highlighting_value = 4.0f;
            if (IsPaused != 1) {
                pod_dimming_value = pod_dimming_value < 4.0f ? pod_dimming_value + 0.2 : 4.0f;
            }

            light_amb.x /= pod_dimming_value;
            light_amb.y /= pod_dimming_value;
            light_amb.z /= pod_dimming_value;
            light_cols[0].r /= pod_dimming_value;
            light_cols[0].g /= pod_dimming_value;
            light_cols[0].b /= pod_dimming_value;
        }

        // the pod whose turn it is gets brighter
        if (i - 3 == whose_turn && old_whose_turn == whose_turn && pod_highlighting_value >= 1.0f
                && ((SS_game_state >= GET_READY_FOR_THE_ROUND && SS_game_state <= SAY_SPEECH)
                || (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT && SS_game_state <= PASS)
                || (SS_game_state >= NEXT_CHARACTER_TO_VOTE && SS_game_state <= HUMAN_VOTING)
                || (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= START_ABUSE)
                || (SS_game_state == SHOW_STATS && track_playing < 7)
                || (SS_game_state >= STRONGEST_LINK_DECIDES && SS_game_state <= GOODBYE)
                || (SS_game_state >= HEAD_TO_HEAD && SS_game_state < END_OF_MAIN_GAME))) {
            pod_dimming_value = 1.0f;
            if (IsPaused != 1) {
                pod_highlighting_value = pod_highlighting_value > 1.1 ? pod_highlighting_value - 0.1 : 1.0f;
            }
            light_amb.x /= pod_highlighting_value;
            light_amb.y /= pod_highlighting_value;
            light_amb.z /= pod_highlighting_value;
            light_cols[0].r /= pod_highlighting_value;
            light_cols[0].g /= pod_highlighting_value;
            light_cols[0].b /= pod_highlighting_value;
        }

        // all others are dark
        if (SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED || SS_game_state == LETS_PLAY
                || SS_game_state == START_THE_CLOCK || SS_game_state == JB_VOTE_INTRO || SS_game_state == VOTING_OVER
                || SS_game_state == HEAD_TO_HEAD || SS_game_state == SUDDEN_DEATH || SS_game_state == GOODBYE
                || SS_game_state == WALK_OF_SHAME || (i - 3 != whose_turn && i - 3 != old_whose_turn)
                || (i - 3 == whose_turn && old_whose_turn != whose_turn)) {
            light_amb.x /= 4.0f;
            light_amb.y /= 4.0f;
            light_amb.z /= 4.0f;
            light_cols[0].r /= 4.0f;
            light_cols[0].g /= 4.0f;
            light_cols[0].b /= 4.0f;
        }

        range = 2.0f;
        angle = (i - 3) * 6000.0f;
        light_dirs[0].x = (range + 32.0f) * NuTrigTable[(int) (angle - 49152.0f) & 0xFFFF];
        light_dirs[0].y = 30.0f;
        light_dirs[0].z = (range + 32.0f) * NuTrigTable[(int) (angle - 49152.0f + 16384.0f) & 0xFFFF];
        angle = (i - 3) * 5825;
        light_dirs[1].x = (range + 32.0f) * NuTrigTable[(int) (angle - 21845.0f) & 0xFFFF];
        light_dirs[1].y = 3.0f;
        light_dirs[1].z = (range + 32.0f) * NuTrigTable[(int) (angle - 21845.0f + 16384.0f) & 0xFFFF];
        light_dirs[2].x = (range + 32.0f) * NuTrigTable[(int) (angle - 14563.0f) & 0xFFFF];
        light_dirs[2].y = 3.0f;
        light_dirs[2].z = (range + 32.0f) * NuTrigTable[(int) (angle - 14563.0f + 16384.0f) & 0xFFFF];

        // the pod, and once more upside down as its reflection in the floor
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

        // the name on it
        if (SS_game_state >= GET_READY_FOR_THE_ROUND && newcontestant[i - 3].fact->player_type) {
            newcontestant[i - 3].pod_name.pos.x = NuTrigTable[(int) angle & 0xFFFF] * 0.11f;
            newcontestant[i - 3].pod_name.pos.y = 1.03f - 1.0f;
            newcontestant[i - 3].pod_name.pos.z = NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF] * 0.11f;
            newcontestant[i - 3].pod_name.rot.x = 0.0f;
            newcontestant[i - 3].pod_name.rot.y = angle - 5825.0f;
            newcontestant[i - 3].pod_name.rot.z = 123.0f;
            newcontestant[i - 3].pod_name.scale.x = 1.0f;
            newcontestant[i - 3].pod_name.scale.y = 1.0f;
            newcontestant[i - 3].pod_name.scale.z = 1.0f;
            SS_DrawObject(&newcontestant[i - 3].pod_name, NULL, 0.0f);
        }

        // the glow of the name
        if (SS_game_state >= GET_READY_FOR_THE_ROUND && newcontestant[i - 3].fact->player_type) {
            NeonGlow_object.pos.x = NuTrigTable[(int) angle & 0xFFFF] * 0.08f;
            NeonGlow_object.pos.y = 1.14f - 1.0f;
            NeonGlow_object.pos.z = NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF] * 0.08f;
            NeonGlow_object.rot.x = 0.0f;
            NeonGlow_object.rot.y = angle - 5825.0f;
            NeonGlow_object.rot.z = 120.0f;
            NeonGlow_object.scale.x = 1.0f;
            NeonGlow_object.scale.y = 1.0f;
            NeonGlow_object.scale.z = 1.0f;
            light_temp[0] = light_amb.x;
            light_temp[1] = light_amb.y;
            light_temp[2] = light_amb.z;
            light_amb.x = 1.0f;
            light_amb.y = 1.0f;
            light_amb.z = 1.0f;
            SS_DrawObject(&NeonGlow_object, NULL, 0.0f);
            light_amb.x = light_temp[0];
            light_amb.y = light_temp[1];
            light_amb.z = light_temp[2];
        }

        // the vote that the contestant shows, or else the logo
        if ((i - 3 != whose_turn && SS_game_state == STRONGEST_LINK_DECIDES && SS_game_state != GOODBYE
                && SS_game_state != WALK_OF_SHAME)
                || (SS_game_state != STRONGEST_LINK_DECIDES
                && ((SS_game_state >= NEXT_CHARACTER_TO_REVEAL && newcontestant[i - 3].fact->player_type
                && i - 3 < whose_turn && SS_game_state <= VOTE_REVEAL)
                || (SS_game_state == VOTE_REVEAL && i - 3 == whose_turn && newcontestant[whose_turn].fact->clock >= 54)
                || (SS_game_state >= START_ABUSE && SS_game_state <= WALK_OF_SHAME && SS_game_state != SHOW_STATS
                && SS_game_state != CALCULATE_WEAKEST_LINK && SS_game_state != GOODBYE && SS_game_state != WALK_OF_SHAME
                && newcontestant[i - 3].fact->player_type)))
                || (SS_game_state == STRONGEST_LINK_DECIDES && i - 3 == strongest_link
                && newcontestant[strongest_link].fact->clock >= 55
                && newcontestant[strongest_link].fact->animation == PRESS_BUTTON)) {
            vote_object[newcontestant[i - 3].voted_for].pos.x = 0.0f;
            vote_object[newcontestant[i - 3].voted_for].pos.y = 1.06f - 1.0f;
            vote_object[newcontestant[i - 3].voted_for].pos.z = 0.0f;
            vote_object[newcontestant[i - 3].voted_for].rot.x = 0.0f;
            vote_object[newcontestant[i - 3].voted_for].rot.y = angle - 5825.0f;
            vote_object[newcontestant[i - 3].voted_for].rot.z = 78.0f;
            vote_object[newcontestant[i - 3].voted_for].scale.x = 1.0f;
            vote_object[newcontestant[i - 3].voted_for].scale.y = 1.0f;
            vote_object[newcontestant[i - 3].voted_for].scale.z = 1.0f;
            light_temp[0] = light_amb.x;
            light_temp[1] = light_amb.y;
            light_temp[2] = light_amb.z;
            light_amb.x = 1.0f;
            light_amb.y = 1.0f;
            light_amb.z = 1.0f;
            SS_DrawObject(&vote_object[newcontestant[i - 3].voted_for], NULL, 0.0f);
            light_amb.x = light_temp[0];
            light_amb.y = light_temp[1];
            light_amb.z = light_temp[2];
        } else if (SS_game_state >= PAUSE_MENU) {
            logo_object.pos.x = 0.0f;
            logo_object.pos.y = 1.06f - 1.0f;
            logo_object.pos.z = 0.0f;
            logo_object.rot.x = 0.0f;
            logo_object.rot.y = angle - 5825.0f;
            logo_object.rot.z = 78.0f;
            logo_object.scale.x = 1.0f;
            logo_object.scale.y = 1.0f;
            logo_object.scale.z = 1.0f;
            light_temp[0] = light_amb.x;
            light_temp[1] = light_amb.y;
            light_temp[2] = light_amb.z;
            light_amb.x = 1.0f;
            light_amb.y = 1.0f;
            light_amb.z = 1.0f;
            SS_DrawObject(&logo_object, NULL, 0.0f);
            light_amb.x = light_temp[0];
            light_amb.y = light_temp[1];
            light_amb.z = light_temp[2];
        }

        light_amb.x = light_temp[0];
        light_amb.y = light_temp[1];
        light_amb.z = light_temp[2];
        light_cols[2].r = 0.0f;
        light_cols[2].g = 0.0f;
        light_cols[2].b = 0.0f;
    }
    if (IsPaused) {
        SS_game_state = PAUSE_MENU;
        IsPaused = 0;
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
LIGHT_DrawLights

Draws the beams behind the seven contestants and those from above: fading in for the one whose turn it is,
fading out for the one before, sweeping in some states, and flashing with the strobes
================
*/
void LIGHT_DrawLights(void)
{
    int i;
    int DrawLights_old_LIGHT_State;
    float temp[3];
    float range;
    float angle;
    short moving_top_light;
    float temp_light_r;
    float temp_light_g;
    float temp_light_b;
    short paused;

    moving_top_light = 0;

    paused = 0;

    // while the game is paused, light it as it was before
    if (SS_game_state == PAUSE_MENU) {
        paused = 1;
        SS_game_state = store_SS_game_state;
    }

    // the strobe ends: let the beams fade out first
    if (LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE) {
        if (light_frame > 0.0f) {
            light_frame -= 0.5;
            character_highlighting_value = 4.0f;
            character_dimming_value = 1.0f;
            pod_highlighting_value = 4.0f;
            pod_dimming_value = 1.0f;
            if (whose_turn < 7) {
                old_whose_turn = whose_turn;
            } else {
                old_whose_turn = 0;
            }
            if (SS_game_state == VOTING_OVER) {
                LIGHT_State = LIGHT_STUDIO_RED;
            }
            if (SS_game_state == START_THE_CLOCK) {
                LIGHT_State = LIGHT_STUDIO_BLUE;
            }
            if (SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED) {
                LIGHT_State = LIGHT_STUDIO_GREEN;
            }
        } else {
            printf("STOPPING STROBE LIGHTING\n");
            LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
            light_frame = 0.0f;
            dim_light_frame = 0.0f;
            if (whose_turn < 7) {
                old_whose_turn = whose_turn;
            } else {
                old_whose_turn = 0;
            }
            character_highlighting_value = 4.0f;
            character_dimming_value = 1.0f;
            pod_highlighting_value = 4.0f;
            pod_dimming_value = 1.0f;
            if (SS_game_state == VOTING_OVER) {
                LIGHT_State = LIGHT_STUDIO_RED;
            }
            if (SS_game_state == START_THE_CLOCK) {
                LIGHT_State = LIGHT_STUDIO_BLUE;
            }
            if (SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED) {
                LIGHT_State = LIGHT_STUDIO_GREEN;
            }
        }
    }

    for (i = 0; i < 7; i++) {
        range = 2.0f;
        angle = (i - 3) * 6000.0f;

        light_cols[1].r = 0.0f;
        light_cols[1].g = 0.0f;
        light_cols[1].b = 0.0f;
        light_cols[2].r = 0.0f;
        light_cols[2].g = 0.0f;
        light_cols[2].b = 0.0f;
        range = 2.0f;

        // the beam behind the contestant, and the one from above
        lights_ss_object.pos.x = 0.0f;
        lights_ss_object.pos.y = -2.0f;
        lights_ss_object.pos.z = 0.0f;
        lights_ss_object.rot.x = 0.0f;
        lights_ss_object.rot.y = angle - 16384.0f;
        lights_ss_object.rot.z = 0.0f;
        lights_ss_object.scale.x = 0.1f;
        lights_ss_object.scale.y = 0.1f;
        lights_ss_object.scale.z = 0.1f;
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
        DrawLights_old_LIGHT_State = LIGHT_State;
        if (LIGHT_State == LIGHT_STUDIO_GREEN && i % 2 == 0) {
            LIGHT_State = LIGHT_STUDIO_BLUE;
        }

        switch (LIGHT_State) {
        case LIGHT_STUDIO_BLUE:
            light_amb.x = 0.73f;
            light_amb.y = 1.499999f;
            light_amb.z = 2.269998f;
            break;
        case LIGHT_STUDIO_GREEN:
            light_amb.x = 0.73f;
            light_amb.y = 2.609998f;
            light_amb.z = 2.429998f;
            break;
        case LIGHT_STUDIO_BLACK:
            light_amb.x = 0.9f;
            light_amb.y = 0.9f;
            light_amb.z = 0.9f;
            if (SS_game_state == VOTING_OVER) {
                light_amb.x = 3.079998f;
                light_amb.y = 0.0f;
                light_amb.z = 0.58f;
            }

            break;
        case LIGHT_STUDIO_RED:
            light_amb.x = 3.079998f;
            light_amb.y = 0.0f;
            light_amb.z = 0.58f;
            if (i == whose_turn && SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= VOTE_REVEAL
                    && light_frame >= 0.1) {
                light_amb.x = 1.519999f;
                light_amb.y = 1.969999f;
                light_amb.z = 2.409998f;
            } else if (i == whose_turn && (SS_game_state == SHOW_STATS || SS_game_state == CALCULATE_WEAKEST_LINK)
                    && light_frame >= 0.1) {
                light_amb.x = 1.519999f;
                light_amb.y = 1.969999f;
                light_amb.z = 2.409998f;
            } else if (LIGHT_State == LIGHT_STUDIO_RED_BLACK && light_frame <= 4.0f) {
                light_amb.x = light_amb.x * light_frame / 4.0f;
                light_amb.y = light_amb.y * light_frame / 4.0f;
                light_amb.z = light_amb.z * light_frame / 4.0f;
            }
            break;
        }

        LIGHT_State = DrawLights_old_LIGHT_State;

        if ((int) light_frame == 0
                && (LIGHT_Strobe == LIGHT_STUDIO_BLUE_GREEN || LIGHT_Strobe == LIGHT_STUDIO_RED_BLACK)
                && (SS_game_state != PAUSE_MENU && updated_blank_light == 0)) {
            blank_light1 = -1;
            blank_light2 = -1;
            printf("blank-light1=%d\n", blank_light1);
            updated_blank_light = 1;
        }

        if (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE) {
            blank_light1 = -1;
            blank_light2 = -1;
        }

        if (LIGHT_Strobe == LIGHT_STUDIO_BLUE_GREEN || LIGHT_Strobe == LIGHT_STUDIO_RED_BLACK
                || LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE) {
            if (paused != 1) {
                sweep_light_frame = 25.0f;
                sweep_light_frame2 = 25.0f;
            }
            if (LIGHT_State == LIGHT_STUDIO_BLACK) {
                light_amb.x = 3.079998f;
                light_amb.y = 0.0f;
                light_amb.z = 0.58f;
            }
            if (i < 6) {
                SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, 25.0f);
            }
            if (i != blank_light1 && i != blank_light2
                    && ((light_frame > 3.0f && LIGHT_Strobe == LIGHT_STUDIO_RED_BLACK)
                    || LIGHT_Strobe != LIGHT_STUDIO_RED_BLACK)) {
                SS_DrawObject(&lights_ss_object, lights_anim_ptr, light_frame);
            }
            need_to_catchup = 0;
        } else {
            if (SS_game_state != SHOW_STATS && SS_game_state != CALCULATE_WEAKEST_LINK
                    && ((SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= WALK_OF_SHAME)
                    || (SS_game_state >= MEET_NEXT_CHARACTER && SS_game_state <= SAY_SPEECH))) {
                if (paused != 1) {
                    if (sweep_light_frame > 30.0f) {
                        sweep_light_offset = -0.01f;
                    }
                    if (sweep_light_frame < 20.0f) {
                        sweep_light_offset = 0.01f;
                    }

                    sweep_light_frame += sweep_light_offset;
                    sweep_light_frame2 -= sweep_light_offset;
                }

                moving_top_light = 1;
                temp_light_r = light_amb.x;
                temp_light_g = light_amb.y;
                temp_light_b = light_amb.z;
                if (LIGHT_State == LIGHT_STUDIO_RED) {
                    light_amb.x = 3.079998f;
                    light_amb.y = 0.0f;
                    light_amb.z = 0.58f;
                }

                if (i >= 0 && i < 6) {
                    if (i % 2 == 0) {
                        SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, sweep_light_frame);
                    } else {
                        SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, sweep_light_frame2);
                    }
                }
                light_amb.x = temp_light_r;
                light_amb.y = temp_light_g;
                light_amb.z = temp_light_b;
            }

            // BUG: no state is in both ranges
            if (SS_game_state >= NEXT_CHARACTER_TO_REVEAL && SS_game_state <= JB_VOTE_INTRO) {
                light_frame = 0.0f;
            }

            if (i == blank_light1 || i == blank_light2) {
                continue;
            }

            if ((LIGHT_State != LIGHT_STUDIO_BLACK && LIGHT_State != LIGHT_STUDIO_RED)
                    || (LIGHT_State == LIGHT_STUDIO_RED
                    && (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE || LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE))
                    || (LIGHT_State == LIGHT_STUDIO_BLACK && SS_game_state == VOTING_OVER
                    && (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE || LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE))) {
                need_to_catchup = 0;
                if ((i != whose_turn && i != old_whose_turn && i != blank_light1 && i != blank_light2)
                        || (i == whose_turn && old_whose_turn != whose_turn)
                        || (i == whose_turn && SS_game_state >= LETS_PLAY && SS_game_state <= START_THE_CLOCK)) {
                    SS_DrawObject(&lights_ss_object, lights_anim_ptr, 0.0f);
                    if (LIGHT_State == LIGHT_STUDIO_RED || LIGHT_State == LIGHT_STUDIO_BLACK) {
                        light_amb.x = 3.079998f;
                        light_amb.y = 0.0f;
                        light_amb.z = 0.58f;
                    }
                    if (i < 6 && moving_top_light == 0) {
                        SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, 25.0f);
                    }
                }
            }

            // BUG: the state is always different from one of the first two
            if (i == whose_turn && old_whose_turn == whose_turn && need_to_catchup == 0
                    && (SS_game_state != VOTING_OVER || SS_game_state != TIME_OVER)
                    && (SS_game_state >= PREPARE_FOR_NEW_CONTESTANT
                    || (SS_game_state >= MEET_NEXT_CHARACTER && SS_game_state <= SAY_SPEECH)
                    || SS_game_state >= NEXT_ROUND)) {
                old_whose_turn = whose_turn;
                if (paused != 1 && SS_game_state != SUDDEN_DEATH) {
                    if (light_frame <= 10.0f) {
                        light_frame += 0.2;
                    }
                    if (light_frame >= 10.0f) {
                        dim_light_frame = 10.0f;
                    }
                }
                if (SS_game_state == SUDDEN_DEATH || SS_game_state == TARGET_REACHED || SS_game_state == START_THE_CLOCK
                        || SS_game_state == HEAD_TO_HEAD) {
                    light_frame = 0.0f;
                }
                if (i != blank_light1 && i != blank_light2) {
                    SS_DrawObject(&lights_ss_object, lights_anim_ptr, light_frame);
                }
                if (LIGHT_State == LIGHT_STUDIO_RED) {
                    light_amb.x = 3.079998f;
                    light_amb.y = 0.0f;
                    light_amb.z = 0.58f;
                }
                if (i < 6 && moving_top_light == 0 && LIGHT_State != LIGHT_STUDIO_BLACK) {
                    SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, 25.0f);
                }
            } else if (i == old_whose_turn && old_whose_turn != whose_turn
                    && (LIGHT_Strobe != LIGHT_STUDIO_RED_BLACK || SS_game_state != TIME_OVER)
                    && (SS_game_state != HEAD_TO_HEAD && newcontestant[old_whose_turn].fact->player_type)) {
                light_frame = 0.0f;
                if (paused != 1 && SS_game_state != SUDDEN_DEATH) {
                    dim_light_frame -= 0.5;
                }
                if (i != blank_light1 && i != blank_light2) {
                    SS_DrawObject(&lights_ss_object, lights_anim_ptr, dim_light_frame);
                }
                if (LIGHT_State == LIGHT_STUDIO_RED) {
                    light_amb.x = 3.079998f;
                    light_amb.y = 0.0f;
                    light_amb.z = 0.58f;
                }
                if (i < 6 && moving_top_light == 0 && LIGHT_State != LIGHT_STUDIO_BLACK) {
                    SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, 25.0f);
                }
                if (dim_light_frame <= 0.0f && whose_turn < 7) {
                    dim_light_frame = 10.0f;
                    old_whose_turn = whose_turn;
                    need_to_catchup = 1;
                } else if (dim_light_frame <= 0.0f && whose_turn >= 7) {
                    dim_light_frame = 10.0f;
                    old_whose_turn = 0;
                    need_to_catchup = 1;
                }
            } else if (i == old_whose_turn && newcontestant[old_whose_turn].fact->player_type == 0) {
                old_whose_turn = whose_turn < 7 ? whose_turn : 0;
                need_to_catchup = 1;
            }

            if (LIGHT_State == LIGHT_STUDIO_BLACK && SS_game_state != VOTING_OVER
                    && (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE || LIGHT_Strobe == LIGHT_STUDIO_NO_STROBE)) {
                red_light_count_down = 120;
                if (paused != 1) {
                    if (sweep_light_frame > 30.0f) {
                        sweep_light_offset = -0.01f;
                    }
                    if (sweep_light_frame < 20.0f) {
                        sweep_light_offset = 0.01f;
                    }

                    sweep_light_frame += sweep_light_offset;
                    sweep_light_frame2 -= sweep_light_offset;
                }

                if (i < 6 && moving_top_light == 0 && LIGHT_State != LIGHT_STUDIO_BLACK) {
                    SS_DrawObject(&top_lights_ss_object, top_lights_sweep_anim_ptr, sweep_light_frame);
                }
                if ((i != whose_turn && i != old_whose_turn) || (i == whose_turn && old_whose_turn != whose_turn)) {
                    if (i % 2 == 0 && i < 6) {
                        SS_DrawObject(&lights_ss_object, lights_sweep_anim_ptr, sweep_light_frame);
                    } else {
                        SS_DrawObject(&lights_ss_object, lights_sweep_anim_ptr, sweep_light_frame2);
                    }
                }

                // the beam of the contestant whose turn it is: from the sweeping red light down to black (2), then up
                // again without the sweep (3)
                if (i == whose_turn && old_whose_turn == whose_turn && need_to_catchup == 1) {
                    ideal_amb_x = light_amb.x;
                    ideal_amb_y = light_amb.y;
                    ideal_amb_z = light_amb.z;
                    need_to_catchup = 2;
                }

                if (i == whose_turn && old_whose_turn == whose_turn && need_to_catchup == 2) {
                    if (paused != 1) {
                        if (ideal_amb_x > 0.0f) {
                            ideal_amb_x -= 0.1;
                        }
                        if (ideal_amb_x < 0.0f) {
                            ideal_amb_x = 0.0f;
                        }

                        if (ideal_amb_y > 0.0f) {
                            ideal_amb_y -= 0.1;
                        }
                        if (ideal_amb_y < 0.0f) {
                            ideal_amb_y = 0.0f;
                        }

                        if (ideal_amb_z > 0.0f) {
                            ideal_amb_z -= 0.1;
                        }

                        if (ideal_amb_z < 0.0f) {
                            ideal_amb_z = 0.0f;
                        }

                        // BUG: y isn't tested here, nor below
                        if (ideal_amb_x <= 0.0f && ideal_amb_z <= 0.0f && ideal_amb_z <= 0.0f) {
                            need_to_catchup = 3;
                        }
                    }
                    light_amb.x = ideal_amb_x;
                    light_amb.y = ideal_amb_y;
                    light_amb.z = ideal_amb_z;

                    if (i % 2 == 0) {
                        SS_DrawObject(&lights_ss_object, lights_sweep_anim_ptr, sweep_light_frame);
                    } else {
                        SS_DrawObject(&lights_ss_object, lights_sweep_anim_ptr, sweep_light_frame2);
                    }
                }
                if (i == whose_turn && old_whose_turn == whose_turn && need_to_catchup == 3) {
                    if (paused != 1) {
                        // BUG: only y rises, x and z stay at 0
                        if (light_amb.x > ideal_amb_x) {
                            ideal_amb_y += 0.1;
                        }
                        if (light_amb.y > ideal_amb_y) {
                            ideal_amb_y += 0.1;
                        }
                        if (light_amb.y > ideal_amb_y) {
                            ideal_amb_y += 0.1;
                        }
                        if (ideal_amb_x >= light_amb.x && ideal_amb_z >= light_amb.z && ideal_amb_z >= light_amb.z) {
                            need_to_catchup = 0;
                        }
                    }
                    light_amb.x = ideal_amb_x;
                    light_amb.y = ideal_amb_y;
                    light_amb.z = ideal_amb_z;
                    SS_DrawObject(&lights_ss_object, lights_anim_ptr, 0.0f);
                }
            }
            // BUG: nothing has set temp
            light_amb.x = temp[0];
            light_amb.y = temp[1];
            light_amb.z = temp[2];
        }
    }
    if (paused == 1) {
        SS_game_state = PAUSE_MENU;
    }
}

/*
================
LIGHT_CalculateStudioAmb

Moves the light of the floor towards its ideal by 0.1 and puts it into light_amb. It stands still in the
pause. Outside of the game it is always bright.
================
*/
void LIGHT_CalculateStudioAmb(short IsPaused)
{
    if (SS_game_state < START_OF_MAIN_GAME && SS_game_state != PAUSE_MENU && IsPaused != 1) {
        old_floor_amb_x = 1.009999f;
        old_floor_amb_y = 1.009999f;
        old_floor_amb_z = 0.85f;
    }
    if (SS_game_state != PAUSE_MENU && IsPaused != 1) {
        old_floor_amb_x = ideal_floor_amb_x + 0.1 < old_floor_amb_x ? old_floor_amb_x - 0.1 : old_floor_amb_x;
        old_floor_amb_y = ideal_floor_amb_y + 0.1 < old_floor_amb_y ? old_floor_amb_y - 0.1 : old_floor_amb_y;
        old_floor_amb_z = ideal_floor_amb_z + 0.1 < old_floor_amb_z ? old_floor_amb_z - 0.1 : old_floor_amb_z;
        old_floor_amb_x = ideal_floor_amb_x - 0.1 > old_floor_amb_x ? old_floor_amb_x + 0.1 : old_floor_amb_x;
        old_floor_amb_y = ideal_floor_amb_y - 0.1 > old_floor_amb_y ? old_floor_amb_y + 0.1 : old_floor_amb_y;
        old_floor_amb_z = ideal_floor_amb_z - 0.1 > old_floor_amb_z ? old_floor_amb_z + 0.1 : old_floor_amb_z;
    }
    light_amb.x = old_floor_amb_x;
    light_amb.y = old_floor_amb_y;
    light_amb.z = old_floor_amb_z;
}

/*
================
LIGHT_DrawStudio

Draws the whole studio once for each picture: chooses the colour that the state of the game asks for, moves
the floor's light towards it, and draws the floor, the crowd, the beams, Anne and the pods. In the menus there
are no beams, and only Anne's plinth.
================
*/
void LIGHT_DrawStudio(void)
{
    short LIGHT_frame_delay;
    short IsPaused = 0;

    LIGHT_transition_temp++;

    // a new colour: choose the stage of the floor that has it
    if (LIGHT_State != LIGHT_old_state) {
        switch (LIGHT_State) {
        case LIGHT_STUDIO_BLUE:
            printf("BLUE!\n");
            LIGHT_ideal_transition = 9;
            LIGHT_transition_temp = 0;
            LIGHT_old_state = LIGHT_State;
            LIGHT_transition_stage = 8;
            break;
        case LIGHT_STUDIO_GREEN:
            printf("GREEN!\n");
            LIGHT_ideal_transition = 18;
            LIGHT_transition_temp = 0;
            LIGHT_old_state = LIGHT_State;
            LIGHT_transition_stage = 8;
            break;
        case LIGHT_STUDIO_RED:
            printf("RED!\n");
            LIGHT_ideal_transition = 27;
            LIGHT_transition_temp = 0;
            LIGHT_old_state = LIGHT_State;
            LIGHT_transition_stage = 8;
            break;
        case LIGHT_STUDIO_BLACK:
            printf("BLACK!\n");
            LIGHT_ideal_transition = 0;
            LIGHT_transition_temp = 0;
            LIGHT_old_state = LIGHT_State;
            LIGHT_transition_stage = 8;
            if (SS_game_state >= GOODBYE) {
                LIGHT_ideal_transition = 2;
            }
            break;
        }
    }

    if (SS_game_state < START_OF_TRANSITION_TO_GAME && SS_game_state != PAUSE_MENU) {
        LIGHT_transition = LIGHT_ideal_transition;
        LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
    }

    if (SS_game_state < SAY_SPEECH && SS_game_state != PAUSE_MENU) {
        LIGHT_transition = LIGHT_ideal_transition;
        LIGHT_Strobe = LIGHT_STUDIO_NORMAL_STROBE;
    }

    // the strobes change the colour whenever the floor has reached the last one
    if (LIGHT_Strobe == LIGHT_STUDIO_RED_BLACK && SS_game_state != PAUSE_MENU) {
        if (light_frame < 10.0f && SS_game_state != PAUSE_MENU && LIGHT_State == LIGHT_STUDIO_RED) {
            light_frame += 0.5;
            updated_blank_light = 0;
        }
        if (light_frame > 0.5 && SS_game_state != PAUSE_MENU && LIGHT_State == LIGHT_STUDIO_BLACK) {
            light_frame -= 0.5;
            updated_blank_light = 0;
        }
        if (LIGHT_transition == LIGHT_ideal_transition) {
            LIGHT_State = LIGHT_State == LIGHT_STUDIO_RED ? LIGHT_STUDIO_BLACK : LIGHT_STUDIO_RED;
        }
    }

    if (LIGHT_Strobe == LIGHT_STUDIO_BLUE_GREEN && SS_game_state != PAUSE_MENU) {
        if (light_frame < 10.0f && SS_game_state != PAUSE_MENU && LIGHT_State == LIGHT_STUDIO_BLUE) {
            light_frame += 0.5;
            updated_blank_light = 0;
        }
        if (light_frame >= 1.0f && SS_game_state != PAUSE_MENU && LIGHT_State == LIGHT_STUDIO_GREEN) {
            light_frame -= 0.5;
            updated_blank_light = 0;
        }
        if (LIGHT_transition == LIGHT_ideal_transition) {
            LIGHT_State = LIGHT_State == LIGHT_STUDIO_BLUE ? LIGHT_STUDIO_GREEN : LIGHT_STUDIO_BLUE;
        }
    }

    if (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE
            && (SS_game_state == START_THE_CLOCK || SS_game_state == LIGHTS_FOR_FINAL_ROUND)) {
        LIGHT_State = LIGHT_STUDIO_BLUE;
        if (light_frame > 0.5) {
            light_frame -= 0.5;
        }
    }
    if (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE && (SS_game_state == TIME_OVER || SS_game_state == TARGET_REACHED)) {
        LIGHT_State = LIGHT_STUDIO_GREEN;
        if (light_frame > 0.5) {
            light_frame -= 0.5;
        }
    }
    if (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE && SS_game_state == VOTING_OVER) {
        LIGHT_State = LIGHT_STUDIO_RED;
        if (light_frame > 0.5) {
            light_frame -= 0.5;
        }
    }

    if (LIGHT_Strobe == LIGHT_STUDIO_NORMAL_STROBE && SS_game_state != PAUSE_MENU) {
        LIGHT_frame_delay = 5;
    } else {
        LIGHT_frame_delay = 2;
    }

    // the next stage of the floor. The stages are a ring: 0 black, 9 blue, 18 green, 27 red, 35 the last before black
    if (LIGHT_transition_temp >= LIGHT_frame_delay && SS_game_state != PAUSE_MENU) {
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
                LIGHT_transition_stage--;
            }
            if (LIGHT_transition > LIGHT_ideal_transition && LIGHT_ideal_transition) {
                LIGHT_transition--;
                LIGHT_transition_stage--;
            }

            if (LIGHT_transition > LIGHT_ideal_transition && LIGHT_transition < 35 && LIGHT_ideal_transition == 0) {
                LIGHT_transition++;
                LIGHT_transition_stage--;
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

    // draw the studio in the present colour: the floor in the middle, the crowd, the contestants' floor, and what is
    // always bright
    if (SS_game_state == PAUSE_MENU) {
        SS_game_state = store_SS_game_state;
        IsPaused = 1;
    }

    switch (LIGHT_State) {
    case LIGHT_STUDIO_BLUE:
        ideal_floor_amb_x = 1.009999f;
        ideal_floor_amb_y = 1.009999f;
        ideal_floor_amb_z = 0.85f;
        LIGHT_CalculateStudioAmb(IsPaused);
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[0]);
        light_amb.x = 0.76f;
        light_amb.y = 1.529999f;
        light_amb.z = 2.169998f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[1]);

        light_amb.x = 0.0f;
        light_amb.y = 0.0f;
        light_amb.z = 0.0f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(contestant_floor[LIGHT_transition]);
        light_amb.x = 1.0f;
        light_amb.y = 1.0f;
        light_amb.z = 1.0f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[2]);
        break;
    case LIGHT_STUDIO_GREEN:
        ideal_floor_amb_x = 1.009999f;
        ideal_floor_amb_y = 1.009999f;
        ideal_floor_amb_z = 0.85f;
        LIGHT_CalculateStudioAmb(IsPaused);
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[0]);
        light_amb.x = 0.76f;
        light_amb.y = 1.529999f;
        light_amb.z = 2.169998f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[1]);
        light_amb.x = 0.0f;
        light_amb.y = 0.0f;
        light_amb.z = 0.0f;

        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(contestant_floor[LIGHT_transition]);
        light_amb.x = 1.0f;
        light_amb.y = 1.0f;
        light_amb.z = 1.0f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[2]);
        break;
    case LIGHT_STUDIO_RED:
        ideal_floor_amb_x = 1.009999f;
        ideal_floor_amb_y = 0.969999f;
        ideal_floor_amb_z = 0.38f;
        LIGHT_CalculateStudioAmb(IsPaused);
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[0]);

        light_amb.x = 2.259998f;
        light_amb.y = 0.21f;
        light_amb.z = 0.49f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[1]);
        light_amb.x = 0.0f;
        light_amb.y = 0.0f;
        light_amb.z = 0.0f;

        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(contestant_floor[LIGHT_transition]);
        light_amb.x = 1.0f;
        light_amb.y = 1.0f;
        light_amb.z = 1.0f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[2]);
        break;
    case LIGHT_STUDIO_BLACK:
        if (SS_game_state != VOTING_OVER && SS_game_state < GOODBYE && LIGHT_Strobe != LIGHT_STUDIO_RED_BLACK) {
            ideal_floor_amb_x = 0.0f;
            ideal_floor_amb_y = 0.0f;
            ideal_floor_amb_z = 0.0f;
            LIGHT_CalculateStudioAmb(IsPaused);
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            NuGScnRndr(multi_nu_scene_ptr[0]);

            light_amb.x = 2.259998f;
            light_amb.y = 0.21f;
            light_amb.z = 0.49f;
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            NuGScnRndr(multi_nu_scene_ptr[1]);
        } else if (SS_game_state < GOODBYE || LIGHT_Strobe == LIGHT_STUDIO_RED_BLACK) {
            spot_light_frame = 0.0f;
            spot_light_offset = 0.0001f;
            ideal_floor_amb_x = 1.009999f;
            ideal_floor_amb_y = 0.969999f;
            ideal_floor_amb_z = 0.38f;
            LIGHT_CalculateStudioAmb(IsPaused);
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            NuGScnRndr(multi_nu_scene_ptr[0]);
            light_amb.x = 2.069999f;
            light_amb.y = 0.59f;
            light_amb.z = 0.24f;
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            NuGScnRndr(multi_nu_scene_ptr[1]);
        } else if (SS_game_state >= GOODBYE) {
            ideal_floor_amb_x = 0.0f;
            ideal_floor_amb_y = 0.0f;
            ideal_floor_amb_z = 0.0f;
            LIGHT_CalculateStudioAmb(IsPaused);
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            NuGScnRndr(multi_nu_scene_ptr[0]);
            light_amb.x = 0.76f;
            light_amb.y = 1.529999f;
            light_amb.z = 2.169998f;
            NuRndrSetAmbientLight(&light_amb);
            NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                    &light_cols[2]);
            NuGScnRndr(multi_nu_scene_ptr[1]);
        }

        light_amb.x = 0.0f;
        light_amb.y = 0.0f;
        light_amb.z = 0.0f;

        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(contestant_floor[LIGHT_transition]);
        light_amb.x = 1.0f;
        light_amb.y = 1.0f;
        light_amb.z = 1.0f;
        NuRndrSetAmbientLight(&light_amb);
        NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2],
                &light_cols[2]);
        NuGScnRndr(multi_nu_scene_ptr[2]);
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

    if (IsPaused == 1) {
        IsPaused = 0;
        SS_game_state = PAUSE_MENU;
    }

    if (SS_game_state >= PAUSE_MENU) {
        LIGHT_DrawLights();
        LIGHT_DrawAnne();
    } else if (SS_game_state < PAUSE_MENU) {
        anne_plinth_object.rot.x = 0.0f;
        anne_plinth_object.rot.y = -16384.0f;
        anne_plinth_object.rot.z = 0.0f;
        SS_DrawObject(&anne_plinth_object, NULL, 0.0f);
    }
    LIGHT_DrawBits();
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
