// init.c -- loads what the game needs into memory and releases it again: what stays all the time, the menus
// and the main game

#include "common.h"

SS_CAMERA_TYPE camera_1;
int number_of_active_contestants;
int game_mode;
NUANIMDATA *lights_anim_ptr;
NUANIMDATA *top_lights_sweep_anim_ptr;
NUANIMDATA *lights_sweep_anim_ptr;
SS_OBJECT_TYPE lights_ss_object;
SS_OBJECT_TYPE top_lights_ss_object;
SS_OBJECT_TYPE logo_object;
SS_OBJECT_TYPE NeonGlow_object;
SS_OBJECT_TYPE vote_object[7];
SS_OBJECT_TYPE anne_object;
SS_OBJECT_TYPE anne_plinth_object;
NUANIMDATA *anne_anim_ptr[12];
NUMTL *toms_material[53];
NUPAD *pad0;
NUGSCENE *multi_nu_scene_ptr[4];
NUGSCENE *contestant_floor[36];
NUPAD old_pad;
SS_OBJECT_TYPE pod_object;
char multi_scene_buffer[4106899];
VARIPTR pointer_to_scene_buffer;

/*
================
INIT_Pieces_To_Reload

Loads the host's plinth and the pod. INIT_Release_Main_Game_Memory releases both, so they are loaded again before
the menus.
================
*/
void INIT_Pieces_To_Reload(void)
{
    LIGHT_State = LIGHT_STUDIO_BLUE;
    LIGHT_old_state = LIGHT_STUDIO_RED;

    SS_InitObject("hgo\\ANNE\\plinth.hgo", &anne_plinth_object);
    anne_plinth_object.pos.x = 0.0f;
    anne_plinth_object.pos.y = 0.0f;
    anne_plinth_object.pos.z = 0.0f;
    anne_plinth_object.rot.x = 0.0f;
    anne_plinth_object.rot.y = 0.0f;
    anne_plinth_object.rot.z = 0.0f;
    anne_plinth_object.scale.x = 0.1f;
    anne_plinth_object.scale.y = 0.1f;
    anne_plinth_object.scale.z = 0.1f;

    SS_InitObject("hgo\\ACC\\pod.hgo", &pod_object);
    pod_object.pos.x = 0.0f;
    pod_object.pos.y = 0.0f;
    pod_object.pos.z = 0.0f;
    pod_object.rot.x = 0.0f;
    pod_object.rot.y = 0.0f;
    pod_object.rot.z = 0.0f;
    pod_object.scale.x = 1.0f;
    pod_object.scale.y = 1.0f;
    pod_object.scale.z = 1.0f;
}

/*
================
INIT_Init_Permanent_Structures

Opens the pad and loads what is needed all the time: the camera, the studio, the 36 stages of the floor's
light, and the pictures of the main game
================
*/
void INIT_Init_Permanent_Structures(void)
{
    pad0 = NuPs2OpenPad(0, 0);
    if (!pad0) {
        NuErrorProlog("code\\init.c", 129)("Unable to initialise pad library");
    }
    pad0->deadzone = 1;
    LIGHT_State = LIGHT_STUDIO_BLUE;
    LIGHT_old_state = LIGHT_STUDIO_RED;

    // only 17 steps follow in this function, so the bar stays almost empty
    LOADING_init_loading_bar(182, 2);

    LOADING_increment_loading_bar(2);

    SS_InitCamera(&camera_1);
    camera_1.pos.x = 50.0f;
    camera_1.pos.y = 20.0f;
    camera_1.pos.z = -39.0f;
    camera_1.rot.x = 2620.0f;
    camera_1.rot.y = 56870.0f;
    camera_1.rot.z = 0.0f;

    // the studio
    pointer_to_scene_buffer.voidptr = multi_scene_buffer;
    multi_nu_scene_ptr[0] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\cenfloor.gsc");

    if (!multi_nu_scene_ptr[0]) {
        NuErrorProlog("code\\init.c", 156)("Problem with the scene");
    }

    LOADING_increment_loading_bar(2);

    multi_nu_scene_ptr[1] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\crowd.gsc");

    if (!multi_nu_scene_ptr[1]) {
        NuErrorProlog("code\\init.c", 165)("Problem with the scene");
    }

    multi_nu_scene_ptr[2] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\fullbri.gsc");

    if (!multi_nu_scene_ptr[2]) {
        NuErrorProlog("code\\init.c", 173)("Problem with the scene");
    }

    multi_nu_scene_ptr[3] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\spotlt2.gsc");

    if (!multi_nu_scene_ptr[3]) {
        NuErrorProlog("code\\init.c", 180)("Problem with the scene");
    }
    LOADING_increment_loading_bar(2);

    // the floor in each stage between black (0), blue (9), green (18) and red (27)
    contestant_floor[0] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\black.gsc");

    if (!contestant_floor[0]) {
        NuErrorProlog("code\\init.c", 189)("Problem with the scene");
    }

    contestant_floor[1] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_1.gsc");

    if (!contestant_floor[1]) {
        NuErrorProlog("code\\init.c", 196)("Problem with the scene");
    }

    contestant_floor[2] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_2.gsc");

    if (!contestant_floor[2]) {
        NuErrorProlog("code\\init.c", 204)("Problem with the scene");
    }

    contestant_floor[3] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_3.gsc");

    if (!contestant_floor[3]) {
        NuErrorProlog("code\\init.c", 211)("Problem with the scene");
    }

    contestant_floor[4] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_4.gsc");

    LOADING_increment_loading_bar(2);
    if (!contestant_floor[4]) {
        NuErrorProlog("code\\init.c", 219)("Problem with the scene");
    }
    contestant_floor[5] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_5.gsc");

    if (!contestant_floor[5]) {
        NuErrorProlog("code\\init.c", 225)("Problem with the scene");
    }
    contestant_floor[6] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_6.gsc");

    if (!contestant_floor[6]) {
        NuErrorProlog("code\\init.c", 231)("Problem with the scene");
    }

    contestant_floor[7] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_7.gsc");

    if (!contestant_floor[7]) {
        NuErrorProlog("code\\init.c", 238)("Problem with the scene");
    }

    contestant_floor[8] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2b\\b2b_8.gsc");

    if (!contestant_floor[8]) {
        NuErrorProlog("code\\init.c", 245)("Problem with the scene");
    }

    contestant_floor[9] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\blue.gsc");

    if (!contestant_floor[9]) {
        NuErrorProlog("code\\init.c", 253)("Problem with the scene");
    }

    contestant_floor[10] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_1.gsc");

    LOADING_increment_loading_bar(2);
    if (!contestant_floor[10]) {
        NuErrorProlog("code\\init.c", 261)("Problem with the scene");
    }

    contestant_floor[11] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_2.gsc");

    if (!contestant_floor[11]) {
        NuErrorProlog("code\\init.c", 268)("Problem with the scene");
    }

    contestant_floor[12] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_3.gsc");

    if (!contestant_floor[12]) {
        NuErrorProlog("code\\init.c", 275)("Problem with the scene");
    }

    contestant_floor[13] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_4.gsc");

    if (!contestant_floor[13]) {
        NuErrorProlog("code\\init.c", 282)("Problem with the scene");
    }

    contestant_floor[14] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_5.gsc");

    LOADING_increment_loading_bar(2);
    if (!contestant_floor[14]) {
        NuErrorProlog("code\\init.c", 290)("Problem with the scene");
    }

    contestant_floor[15] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_6.gsc");

    if (!contestant_floor[15]) {
        NuErrorProlog("code\\init.c", 297)("Problem with the scene");
    }

    contestant_floor[16] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_7.gsc");

    if (!contestant_floor[16]) {
        NuErrorProlog("code\\init.c", 304)("Problem with the scene");
    }

    contestant_floor[17] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\b2g\\b2g_8.gsc");

    if (!contestant_floor[17]) {
        NuErrorProlog("code\\init.c", 311)("Problem with the scene");
    }

    LOADING_increment_loading_bar(2);

    contestant_floor[18] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\green.gsc");

    if (!contestant_floor[18]) {
        NuErrorProlog("code\\init.c", 322)("Problem with the scene");
    }

    contestant_floor[19] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_1.gsc");

    if (!contestant_floor[19]) {
        NuErrorProlog("code\\init.c", 329)("Problem with the scene");
    }

    contestant_floor[20] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_2.gsc");

    if (!contestant_floor[20]) {
        NuErrorProlog("code\\init.c", 336)("Problem with the scene");
    }

    contestant_floor[21] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_3.gsc");

    if (!contestant_floor[21]) {
        NuErrorProlog("code\\init.c", 343)("Problem with the scene");
    }
    LOADING_increment_loading_bar(2);

    contestant_floor[22] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_4.gsc");

    if (!contestant_floor[22]) {
        NuErrorProlog("code\\init.c", 351)("Problem with the scene");
    }

    contestant_floor[23] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_5.gsc");

    if (!contestant_floor[23]) {
        NuErrorProlog("code\\init.c", 358)("Problem with the scene");
    }

    contestant_floor[24] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_6.gsc");

    if (!contestant_floor[24]) {
        NuErrorProlog("code\\init.c", 365)("Problem with the scene");
    }

    contestant_floor[25] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_7.gsc");

    LOADING_increment_loading_bar(2);
    if (!contestant_floor[25]) {
        NuErrorProlog("code\\init.c", 373)("Problem with the scene");
    }

    contestant_floor[26] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\g2r\\g2r_8.gsc");

    if (!contestant_floor[26]) {
        NuErrorProlog("code\\init.c", 380)("Problem with the scene");
    }

    contestant_floor[27] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899], "gsc\\red.gsc");

    if (!contestant_floor[27]) {
        NuErrorProlog("code\\init.c", 390)("Problem with the scene");
    }

    contestant_floor[28] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_1.gsc");

    if (!contestant_floor[28]) {
        NuErrorProlog("code\\init.c", 397)("Problem with the scene");
    }

    contestant_floor[29] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_2.gsc");

    LOADING_increment_loading_bar(2);
    if (!contestant_floor[29]) {
        NuErrorProlog("code\\init.c", 405)("Problem with the scene");
    }

    contestant_floor[30] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_3.gsc");

    if (!contestant_floor[30]) {
        NuErrorProlog("code\\init.c", 412)("Problem with the scene");
    }

    contestant_floor[31] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_4.gsc");

    if (!contestant_floor[31]) {
        NuErrorProlog("code\\init.c", 419)("Problem with the scene");
    }

    contestant_floor[32] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_5.gsc");

    if (!contestant_floor[32]) {
        NuErrorProlog("code\\init.c", 426)("Problem with the scene");
    }
    LOADING_increment_loading_bar(2);

    contestant_floor[33] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_6.gsc");

    if (!contestant_floor[33]) {
        NuErrorProlog("code\\init.c", 434)("Problem with the scene");
    }

    contestant_floor[34] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_7.gsc");

    if (!contestant_floor[34]) {
        NuErrorProlog("code\\init.c", 441)("Problem with the scene");
    }

    contestant_floor[35] =
            NuGScnRead(&pointer_to_scene_buffer, (VARIPTR) (void *) &multi_scene_buffer[4106899],
            "gsc\\r2b\\r2b_8.gsc");

    LOADING_increment_loading_bar(2);
    if (!contestant_floor[35]) {
        NuErrorProlog("code\\init.c", 449)("Problem with the scene");
    }

    // the pictures that are always needed
    toms_material[6] = CreateAlphaBlendTextureXY(256, 64, "raw\\pause.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    toms_material[7] = CreateAlphaBlendTextureXY(128, 64, "raw\\bankred.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[8] = CreateAlphaBlendTextureXY(256, 64, "raw\\na_red64.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    toms_material[9] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\black.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[10] = CreateAlphaBlendTextureXY(128, 64, "raw\\prizered.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[11] = CreateAlphaBlendTextureXY(512, 128, "raw\\f512_128.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    LOADING_increment_loading_bar(2);

    toms_material[14] = CreateAlphaBlendTextureXY(256, 64, "raw\\gen_bar.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[16] = CreateAlphaBlendTextureXY(256, 32, "raw\\sml_bar.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[17] = CreateAlphaBlendTextureXY(64, 64, "raw\\cl64_64.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[18] = CreateAlphaBlendTextureXY(128, 64, "raw\\green.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[19] = CreateAlphaBlendTextureXY(128, 64, "raw\\red.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    LOADING_increment_loading_bar(2);
    toms_material[20] = CreateAlphaBlendTextureXY(128, 64, "raw\\prize.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[21] = CreateAlphaBlendTextureXY(128, 64, "raw\\raw2\\fr_bank.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[22] = CreateAlphaBlendTextureXY(64, 64, "raw\\cro64_64.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[23] = CreateAlphaBlendTextureXY(512, 64, "raw\\to512_64.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[24] = CreateAlphaBlendTextureXY(64, 64, "raw\\tic64_64.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[25] = CreateAlphaBlendTextureXY(256, 64, "raw\\na256_64.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[31] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\lozleft.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    LOADING_increment_loading_bar(2);

    toms_material[32] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\lozmid.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[33] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\lozright.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[34] = CreateAlphaBlendTextureXY(128, 32, "raw\\raw2\\symbols.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[35] = CreateAlphaBlendTextureXY(128, 32, "raw\\raw2\\arrows.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[37] = CreateAlphaBlendTextureXY(256, 64, "raw\\raw2\\qbar_1.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[38] = CreateAlphaBlendTextureXY(256, 64, "raw\\raw2\\loadps2.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[43] = CreateAlphaBlendTextureXY(512, 64, "raw\\raw2\\total_fr.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[1] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\white2.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    LOADING_increment_loading_bar(2);
    INIT_Pieces_To_Reload();
    LOADING_increment_loading_bar(2);
}

/*
================
INIT_Ready_For_Front_End

Loads what only the menus need: three sound banks, the faces of the 24 contestants and the menus' pictures
================
*/
void INIT_Ready_For_Front_End(void)
{
    SS_ResetSoundRAM();
    LOADING_increment_loading_bar(2);
    SS_LoadSoundBank("FRONTEND");
    LOADING_increment_loading_bar(2);
    SS_LoadSoundBank("JBMENU");
    LOADING_increment_loading_bar(2);
    SS_LoadSoundBank("STING_BANK");
    LOADING_increment_loading_bar(2);

    // the faces
    contestant[0].material = SS_CreateMaterial("person\\person1.bmp", 1);

    contestant[1].material = SS_CreateMaterial("person\\person2.bmp", 1);
    contestant[2].material = SS_CreateMaterial("person\\person5.bmp", 1);
    contestant[3].material = SS_CreateMaterial("person\\person4.bmp", 1);
    contestant[4].material = SS_CreateMaterial("person\\person3.bmp", 1);
    contestant[5].material = SS_CreateMaterial("person\\person6.bmp", 1);
    LOADING_increment_loading_bar(2);
    contestant[6].material = SS_CreateMaterial("person\\person7.bmp", 1);
    contestant[7].material = SS_CreateMaterial("person\\person8.bmp", 1);
    contestant[8].material = SS_CreateMaterial("person\\person9.bmp", 1);
    LOADING_increment_loading_bar(2);
    contestant[9].material = SS_CreateMaterial("person\\person10.bmp", 1);
    contestant[10].material = SS_CreateMaterial("person\\person11.bmp", 1);
    contestant[11].material = SS_CreateMaterial("person\\fr_per15.bmp", 1);
    contestant[12].material = SS_CreateMaterial("person\\person13.bmp", 1);
    contestant[13].material = SS_CreateMaterial("person\\person12.bmp", 1);
    LOADING_increment_loading_bar(2);
    contestant[14].material = SS_CreateMaterial("person\\fr_per14.bmp", 1);
    contestant[15].material = SS_CreateMaterial("person\\fr_per21.bmp", 1);
    contestant[16].material = SS_CreateMaterial("person\\person17.bmp", 1);
    contestant[17].material = SS_CreateMaterial("person\\person18.bmp", 1);
    LOADING_increment_loading_bar(2);
    contestant[18].material = SS_CreateMaterial("person\\person19.bmp", 1);
    contestant[19].material = SS_CreateMaterial("person\\person22.bmp", 1);
    contestant[20].material = SS_CreateMaterial("person\\fr_per20.bmp", 1);
    contestant[21].material = SS_CreateMaterial("person\\person16.bmp", 1);
    contestant[22].material = SS_CreateMaterial("person\\person23.bmp", 1);
    contestant[23].material = SS_CreateMaterial("person\\person24.bmp", 1);
    LOADING_increment_loading_bar(2);

    toms_material[4] = SS_CreateMaterial("bmp\\f_load_a.bmp", 0);
    toms_material[5] = SS_CreateMaterial("bmp\\f_load_b.bmp", 0);

    toms_material[12] = CreateAlphaBlendTextureXY(64, 64, "raw\\blue3.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[13] = CreateAlphaBlendTextureXY(256, 512, "raw\\fr_edge.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    LOADING_increment_loading_bar(2);

    toms_material[15] = CreateAlphaBlendTextureXY(256, 64, "raw\\title.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[26] = CreateAlphaBlendTextureXY(128, 128, "raw\\bigbox.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[27] = CreateAlphaBlendTextureXY(64, 64, "raw\\smlbox.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    LOADING_increment_loading_bar(2);

    toms_material[28] = CreateAlphaBlendTextureXY(64, 64, "raw\\yelbox.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[29] = CreateAlphaBlendTextureXY(64, 64, "raw\\human.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[30] = CreateAlphaBlendTextureXY(64, 64, "raw\\ps2.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    LOADING_increment_loading_bar(2);

    toms_material[36] = CreateAlphaBlendTextureXY(256, 128, "raw\\raw2\\bend_bar.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[39] = SS_CreateMaterial("bmp\\psback1.bmp", 0);

    toms_material[40] = CreateAlphaBlendTextureXY(512, 64, "raw\\raw2\\psback2.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);

    toms_material[41] = CreateAlphaBlendTextureXY(512, 64, "raw\\raw2\\psback3.raw", 0, 1, 0, PS2_ZMODE_DISABLED, 24);
    LOADING_increment_loading_bar(2);
}

/*
================
INIT_Release_Front_End_Memory

Releases the pictures that INIT_Ready_For_Front_End has loaded, and empties sound memory
================
*/
void INIT_Release_Front_End_Memory(void)
{
    int i;
    int temp;

    for (i = 0; i < 24; i++) {
        temp = contestant[i].material->tid;
        NuMtlDestroy(contestant[i].material);
        NuTexDestroy(temp);
    }

    temp = toms_material[4]->tid;
    NuMtlDestroy(toms_material[4]);
    NuTexDestroy(temp);

    temp = toms_material[5]->tid;
    NuMtlDestroy(toms_material[5]);
    NuTexDestroy(temp);

    temp = toms_material[12]->tid;
    NuMtlDestroy(toms_material[12]);
    NuTexDestroy(temp);
    temp = toms_material[13]->tid;
    NuMtlDestroy(toms_material[13]);
    NuTexDestroy(temp);
    temp = toms_material[15]->tid;
    NuMtlDestroy(toms_material[15]);
    NuTexDestroy(temp);
    temp = toms_material[36]->tid;
    NuMtlDestroy(toms_material[36]);
    NuTexDestroy(temp);

    for (i = 26; i < 31; i++) {
        temp = toms_material[i]->tid;
        NuMtlDestroy(toms_material[i]);
        NuTexDestroy(temp);
    }

    for (i = 39; i < 42; i++) {
        temp = toms_material[i]->tid;
        NuMtlDestroy(toms_material[i]);
        NuTexDestroy(temp);
    }

    SS_ResetSoundRAM();
}

/*
================
INIT_Ready_For_Main_Game

Loads what only the main game needs: lights, the host, the seven chosen contestants with their sounds, and
all animations
================
*/
void INIT_Ready_For_Main_Game(void)
{
    float angle;
    float range;
    char filename[32];
    int i;

    LOADING_init_loading_bar(50, 1);

    LOADING_increment_loading_bar(1);

    SS_InitObject("hgo\\ACC\\toplight.hgo", &top_lights_ss_object);
    top_lights_ss_object.pos.x = 0.0f;
    top_lights_ss_object.pos.y = 0.0f;
    top_lights_ss_object.pos.z = 0.0f;
    top_lights_ss_object.rot.x = 0.0f;
    top_lights_ss_object.rot.y = 0.0f;
    top_lights_ss_object.rot.z = 0.0f;
    top_lights_ss_object.scale.x = 1.0f;
    top_lights_ss_object.scale.y = 1.0f;
    top_lights_ss_object.scale.z = 1.0f;

    SS_InitObject("hgo\\ACC\\ltbeam4.hgo", &lights_ss_object);
    lights_ss_object.pos.x = 0.0f;
    lights_ss_object.pos.y = 0.0f;
    lights_ss_object.pos.z = 0.0f;
    lights_ss_object.rot.x = 0.0f;
    lights_ss_object.rot.y = 0.0f;
    lights_ss_object.rot.z = 0.0f;
    lights_ss_object.scale.x = 1.0f;
    lights_ss_object.scale.y = 1.0f;
    lights_ss_object.scale.z = 1.0f;

    // the host, whom the code calls Anne, as in the English game
    SS_InitObject("hgo\\ANNE\\laurance.hgo", &anne_object);
    anne_object.pos.x = 0.0f;
    anne_object.pos.y = 0.0f;
    anne_object.pos.z = 0.0f;
    anne_object.rot.x = 0.0f;
    anne_object.rot.y = 0.0f;
    anne_object.rot.z = 0.0f;
    anne_object.scale.x = 0.1f;
    anne_object.scale.y = 0.1f;
    anne_object.scale.z = 0.1f;

    SS_InitObject("hgo\\scrawl\\frlogo.hgo", &logo_object);
    logo_object.pos.x = 0.0f;
    logo_object.pos.y = 0.0f;
    logo_object.pos.z = 0.0f;
    logo_object.rot.x = 0.0f;
    logo_object.rot.y = 0.0f;
    logo_object.rot.z = 0.0f;
    logo_object.scale.x = 1.0f;
    logo_object.scale.y = 1.0f;
    logo_object.scale.z = 1.0f;

    SS_InitObject("hgo\\ACC\\NeonGlow.hgo", &NeonGlow_object);
    NeonGlow_object.pos.x = 0.0f;
    NeonGlow_object.pos.y = 0.0f;
    NeonGlow_object.pos.z = 0.0f;
    NeonGlow_object.rot.x = 0.0f;
    NeonGlow_object.rot.y = 0.0f;
    NeonGlow_object.rot.z = 0.0f;
    NeonGlow_object.scale.x = 1.0f;
    NeonGlow_object.scale.y = 1.0f;
    NeonGlow_object.scale.z = 1.0f;
    LOADING_increment_loading_bar(1);

    // the contestants: body, two heads and the name on the pod
    for (i = 0; i < 7; i++) {
        range = 30.0f;
        angle = (i - 4) * 4641.25f;
        strcpy(filename, newcontestant[i].fact->model_name);
        printf("loading contestant %s\n", newcontestant[i].fact->name);
        SS_InitObject(filename, &newcontestant[i].ss_object);

        LOADING_increment_loading_bar(1);
        strcpy(filename, newcontestant[i].fact->open_head_name);
        printf("loading contestant %s\n", newcontestant[i].fact->open_head_name);
        SS_InitObject(filename, &newcontestant[i].head_open_ss_object);

        strcpy(filename, newcontestant[i].fact->close_head_name);
        printf("loading contestant %s\n", newcontestant[i].fact->close_head_name);
        SS_InitObject(filename, &newcontestant[i].head_closed_ss_object);

        LOADING_increment_loading_bar(1);

        strcpy(filename, newcontestant[i].fact->pod_fname);
        SS_InitObject(filename, &newcontestant[i].pod_name);
        printf("loaded pod name details!\n");

        newcontestant[i].ss_object.pos.x = range * NuTrigTable[(int) angle & 0xFFFF];
        newcontestant[i].ss_object.pos.y = 7.0f;
        newcontestant[i].ss_object.pos.z = range * NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF];
        newcontestant[i].ss_object.rot.x = 0.0f;
        newcontestant[i].ss_object.rot.y = angle - 16384.0f;
        newcontestant[i].ss_object.rot.z = 0.0f;
        newcontestant[i].ss_object.scale.x = 0.1f;
        newcontestant[i].ss_object.scale.y = 0.1f;
        newcontestant[i].ss_object.scale.z = 0.1f;

        newcontestant[i].head_open_ss_object.pos.x = range * NuTrigTable[(int) angle & 0xFFFF];
        newcontestant[i].head_open_ss_object.pos.y = 7.0f;
        newcontestant[i].head_open_ss_object.pos.z = range * NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF];
        newcontestant[i].head_open_ss_object.rot.x = 0.0f;
        newcontestant[i].head_open_ss_object.rot.y = angle - 16384.0f;
        newcontestant[i].head_open_ss_object.rot.z = 0.0f;
        newcontestant[i].head_open_ss_object.scale.x = 0.1f;
        newcontestant[i].head_open_ss_object.scale.y = 0.1f;
        newcontestant[i].head_open_ss_object.scale.z = 0.1f;

        newcontestant[i].head_closed_ss_object.pos.x = range * NuTrigTable[(int) angle & 0xFFFF];
        newcontestant[i].head_closed_ss_object.pos.y = 7.0f;
        newcontestant[i].head_closed_ss_object.pos.z = range * NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF];
        newcontestant[i].head_closed_ss_object.rot.x = 0.0f;
        newcontestant[i].head_closed_ss_object.rot.y = angle - 16384.0f;
        newcontestant[i].head_closed_ss_object.rot.z = 0.0f;
        newcontestant[i].head_closed_ss_object.scale.x = 0.1f;
        newcontestant[i].head_closed_ss_object.scale.y = 0.1f;
        newcontestant[i].head_closed_ss_object.scale.z = 0.1f;
        LOADING_increment_loading_bar(1);
    }

    for (i = 0; i < 7; i++) {
        SS_InitObject(newcontestant[i].fact->vote_name, &vote_object[i]);
        LOADING_increment_loading_bar(1);

        SS_LoadSoundBank(newcontestant[i].fact->sound_bank);
        LOADING_increment_loading_bar(1);
    }

    // their pictures for the exit
    for (i = 0; i < 7; i++) {
        if (newcontestant[i].index == 0) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr01.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 1) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr02.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 2) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr05.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 3) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr04.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 4) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr03.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 5) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr06.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 6) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr07.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 7) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr08.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 8) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr09.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 9) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr10.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 10) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr11.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 11) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr15.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 12) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr13.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 13) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr12.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 14) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr14.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 15) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr21.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 16) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr17.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 17) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr18.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 18) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr19.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 19) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr22.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 20) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr20.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 21) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr16.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 22) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr23.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 23) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr24.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        } else if (newcontestant[i].index == 24) {
            toms_material[i + 44] = CreateAlphaBlendTextureXY(128, 128, "raw\\fr_exits\\fr02.raw", 0, 1, 0,
                    PS2_ZMODE_DISABLED, 24);
        }
        LOADING_increment_loading_bar(1);
    }

    for (i = 0; i < 20; i++) {
        strcpy(filename, "ani\\");
        strcat(filename, character_anim[i].file_name);
        character_anim[i].nu_pointer = NuAnimDataLoad(filename);
        if (!character_anim[i].nu_pointer) {
            NuErrorProlog("code\\init.c", 999)("Anim not loaded properly");
        }
        if (character_anim[i].id != i) {
            NuErrorProlog("code\\init.c", 1001)("Character anim id mismatch");
        }
    }
    LOADING_increment_loading_bar(1);
    for (i = 20; i < 33; i++) {
        strcpy(filename, "ani2\\");
        strcat(filename, character_anim[i].file_name);
        character_anim[i].nu_pointer = NuAnimDataLoad(filename);
        if (!character_anim[i].nu_pointer) {
            NuErrorProlog("code\\init.c", 1010)("Anim not loaded properly");
        }
        if (character_anim[i].id != i) {
            NuErrorProlog("code\\init.c", 1012)("Character anim id mismatch");
        }
    }
    LOADING_increment_loading_bar(1);

    anne_anim_ptr[0] = NuAnimDataLoad("hgo\\ANNE\\201_70.ani");
    if (!anne_anim_ptr[0]) {
        NuErrorProlog("code\\init.c", 1019)("anne Anim not loaded properly");
    }
    anne_anim_ptr[1] = NuAnimDataLoad("hgo\\ANNE\\203_71.ani");
    if (!anne_anim_ptr[1]) {
        NuErrorProlog("code\\init.c", 1022)("anne Anim not loaded properly");
    }
    anne_anim_ptr[2] = NuAnimDataLoad("hgo\\ANNE\\204_52.ani");
    // BUG: this and the next tests are of the table itself, which is always there
    if (!anne_anim_ptr) {
        NuErrorProlog("code\\init.c", 1025)("anne Anim not loaded properly");
    }
    anne_anim_ptr[3] = NuAnimDataLoad("hgo\\ANNE\\207_43.ani");
    if (!anne_anim_ptr) {
        NuErrorProlog("code\\init.c", 1028)("anne Anim not loaded properly");
    }
    anne_anim_ptr[4] = NuAnimDataLoad("hgo\\ANNE\\217_48.ani");
    LOADING_increment_loading_bar(1);
    if (!anne_anim_ptr) {
        NuErrorProlog("code\\init.c", 1033)("anne Anim not loaded properly");
    }

    anne_anim_ptr[7] = NuAnimDataLoad("hgo\\ANNE\\220_44.ani");
    if (!anne_anim_ptr) {
        NuErrorProlog("code\\init.c", 1042)("anne Anim not loaded properly");
    }
    anne_anim_ptr[8] = NuAnimDataLoad("hgo\\ANNE\\227_67.ani");
    if (!anne_anim_ptr) {
        NuErrorProlog("code\\init.c", 1046)("anne Anim not loaded properly");
    }

    anne_anim_ptr[11] = NuAnimDataLoad("hgo\\ANNE\\230_45.ani");
    if (!anne_anim_ptr) {
        NuErrorProlog("code\\init.c", 1055)("anne Anim not loaded properly");
    }
    LOADING_increment_loading_bar(1);

    lights_anim_ptr = NuAnimDataLoad("ani\\ani2\\ltbeamlg.ani");

    if (!lights_anim_ptr) {
        NuErrorProlog("code\\init.c", 1062)("Anim not loaded properly");
    }
    top_lights_sweep_anim_ptr = NuAnimDataLoad("ani\\ani2\\topsweep.ani");
    if (!top_lights_sweep_anim_ptr) {
        NuErrorProlog("code\\init.c", 1065)("Anim not loaded properly");
    }
    lights_sweep_anim_ptr = NuAnimDataLoad("ani\\ani2\\lowsweep.ani");
    // BUG: tests the animation before this one
    if (!top_lights_sweep_anim_ptr) {
        NuErrorProlog("code\\init.c", 1070)("Anim not loaded properly");
    }
    LOADING_increment_loading_bar(1);
}

/*
================
INIT_Release_Main_Game_Memory

Releases what INIT_Ready_For_Main_Game has loaded, the sounds as well, and also the pod and the plinth
================
*/
void INIT_Release_Main_Game_Memory(void)
{
    int i;
    int temp;

    SS_ResetSoundRAM();
    LOADING_increment_loading_bar(2);

    printf("start of reset all\n");
    for (i = 0; i < 7; i++) {
        NuHGobjDestroy(newcontestant[i].ss_object.nu_object);
        NuHGobjDestroy(newcontestant[i].head_open_ss_object.nu_object);
        NuHGobjDestroy(newcontestant[i].head_closed_ss_object.nu_object);
        NuHGobjDestroy(newcontestant[i].pod_name.nu_object);
        NuHGobjDestroy(vote_object[i].nu_object);
    }

    for (i = 0; i < 33; i++) {
        NuAnimDataDestroy(character_anim[i].nu_pointer);
    }

    NuHGobjDestroy(lights_ss_object.nu_object);
    NuHGobjDestroy(top_lights_ss_object.nu_object);
    NuHGobjDestroy(anne_object.nu_object);
    NuHGobjDestroy(anne_plinth_object.nu_object);
    NuHGobjDestroy(pod_object.nu_object);
    NuHGobjDestroy(logo_object.nu_object);
    NuHGobjDestroy(NeonGlow_object.nu_object);

    NuAnimDataDestroy(lights_anim_ptr);
    NuAnimDataDestroy(top_lights_sweep_anim_ptr);
    NuAnimDataDestroy(lights_sweep_anim_ptr);

    NuAnimDataDestroy(anne_anim_ptr[0]);
    NuAnimDataDestroy(anne_anim_ptr[1]);
    NuAnimDataDestroy(anne_anim_ptr[2]);
    NuAnimDataDestroy(anne_anim_ptr[3]);
    NuAnimDataDestroy(anne_anim_ptr[4]);
    NuAnimDataDestroy(anne_anim_ptr[7]);
    NuAnimDataDestroy(anne_anim_ptr[8]);
    NuAnimDataDestroy(anne_anim_ptr[11]);
    LOADING_increment_loading_bar(2);

    for (i = 0; i < 12; i++) {
        // nothing in this loop in the release
    }

    for (i = 44; i < 51; i++) {
        temp = toms_material[i]->tid;
        NuMtlDestroy(toms_material[i]);
        NuTexDestroy(temp);
    }

    ResetSkinning();
    LOADING_increment_loading_bar(2);

    printf("end of reset all!\n");
}

/*
================
INIT_ReLoadSound

Loads the sounds of the host and of the seven contestants once more
================
*/
void INIT_ReLoadSound(void)
{
    short i;

    SS_LoadSoundBank("ANNE");
    for (i = 0; i < 7; i++) {
        printf("loading sfx for %s\n", newcontestant[i].fact->sound_bank);
        SS_LoadSoundBank(newcontestant[i].fact->sound_bank);
    }
}
