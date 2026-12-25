// debug.c -- drawings and texts for the programmers. Nothing in the game calls them

#include "common.h"

char *debug_sound_array[34];

/*
================
DEBUG_DrawBackground

Draws a room of 500 units around the origin: floor, ceiling and four walls, each of 10 x 10 squares made of
two triangles. The first triangle, in p, isn't drawn.
================
*/
void DEBUG_DrawBackground(void)
{
    NUVTX_TC1 p[3];
    NUVTX_TC1 q[4];
    int i;
    int j;
    int scale;

    scale = 5;

    p[0].diffuse = 0x40404040;
    p[1].diffuse = -1;
    p[2].diffuse = -1;

    p[0].pnt.x = 0.0f;
    p[0].pnt.y = -100.0f;
    p[0].pnt.z = 0.0f;
    p[0].tc[0] = 0.0f;
    p[0].tc[1] = 0.0f;

    p[1].pnt.x = 50.0f;
    p[1].pnt.y = -100.0f;
    p[1].pnt.z = 0.0f;
    p[1].tc[0] = 1.0f;
    p[1].tc[1] = 0.0f;

    p[2].pnt.x = 0.0f;
    p[2].pnt.y = -100.0f;
    p[2].pnt.z = 50.0f;
    p[2].tc[0] = 0.0f;
    p[2].tc[1] = 1.0f;

    // the floor: a chessboard of light and dark squares
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            q[0].diffuse = 0x40404040;
            q[0].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[0].pnt.y = 0.0f;
            q[0].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[0].tc[0] = 0.0f;
            q[0].tc[1] = 0.0f;

            q[1].diffuse = 0x40404040;
            q[1].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[1].pnt.y = 0.0f;
            q[1].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[1].tc[0] = 1.0f;
            q[1].tc[1] = 0.0f;

            q[2].diffuse = 0x40404040;
            q[2].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[2].pnt.y = 0.0f;
            q[2].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[2].tc[0] = 0.0f;
            q[2].tc[1] = 1.0f;

            q[3].diffuse = 0x40404040;
            q[3].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[3].pnt.y = 0.0f;
            q[3].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[3].tc[0] = 1.0f;
            q[3].tc[1] = 1.0f;

            if ((i + j) & 1) {
                q[0].diffuse = 0x80202020;
                q[1].diffuse = 0x80202020;
                q[2].diffuse = 0x80202020;
                q[3].diffuse = 0x80202020;
            }
            NuRndrTri3dClip(q, 3, 0, toms_material[8]);
            NuRndrTri3dClip(&q[1], 3, 0, toms_material[8]);
        }
    }

    // the ceiling
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            q[0].diffuse = 0x40404040;
            q[0].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[0].pnt.y = scale * 100;
            q[0].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[0].tc[0] = 0.0f;
            q[0].tc[1] = 0.0f;

            q[1].diffuse = 0x40404040;
            q[1].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[1].pnt.y = scale * 100.0f;
            q[1].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[1].tc[0] = 1.0f;
            q[1].tc[1] = 0.0f;

            q[2].diffuse = 0x40404040;
            q[2].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[2].pnt.y = scale * 100.0f;
            q[2].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[2].tc[0] = 0.0f;
            q[2].tc[1] = 1.0f;

            q[3].diffuse = 0x40404040;
            q[3].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[3].pnt.y = scale * 100.0f;
            q[3].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[3].tc[0] = 1.0f;
            q[3].tc[1] = 1.0f;

            NuRndrTri3dClip(q, 3, 0, toms_material[3]);
            NuRndrTri3dClip(&q[1], 3, 0, toms_material[3]);
        }
    }

    // the wall in front, at the lowest z
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            q[0].diffuse = 0x40404040;
            q[0].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[0].pnt.y = j * scale * 10.0f + 0.0f;
            q[0].pnt.z = -scale * 50;
            q[0].tc[0] = 0.0f;
            q[0].tc[1] = 0.0f;

            q[1].diffuse = 0x40404040;
            q[1].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[1].pnt.y = j * scale * 10.0f + 0.0f;
            q[1].pnt.z = -scale * 50;
            q[1].tc[0] = 1.0f;
            q[1].tc[1] = 0.0f;

            q[2].diffuse = 0x40404040;
            q[2].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[2].pnt.y = j * scale * 10.0f + 0.0f + scale * 10.0f;
            q[2].pnt.z = -scale * 50;
            q[2].tc[0] = 0.0f;
            q[2].tc[1] = 1.0f;

            q[3].diffuse = 0x40404040;
            q[3].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[3].pnt.y = j * scale * 10.0f + 0.0f + scale * 10.0f;
            q[3].pnt.z = -scale * 50;
            q[3].tc[0] = 1.0f;
            q[3].tc[1] = 1.0f;

            NuRndrTri3dClip(q, 3, 0, toms_material[3]);
            NuRndrTri3dClip(&q[1], 3, 0, toms_material[3]);
        }
    }

    // the wall behind, at the highest z
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            q[0].diffuse = 0x40404040;
            q[0].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[0].pnt.y = j * scale * 10.0f + 0.0f;
            q[0].pnt.z = scale * 50;
            q[0].tc[0] = 0.0f;
            q[0].tc[1] = 0.0f;

            q[1].diffuse = 0x40404040;
            q[1].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[1].pnt.y = j * scale * 10.0f + 0.0f;
            q[1].pnt.z = scale * 50;
            q[1].tc[0] = 1.0f;
            q[1].tc[1] = 0.0f;

            q[2].diffuse = 0x40404040;
            q[2].pnt.x = -scale * 50 + i * scale * 10.0f;
            q[2].pnt.y = j * scale * 10.0f + 0.0f + scale * 10.0f;
            q[2].pnt.z = scale * 50;
            q[2].tc[0] = 0.0f;
            q[2].tc[1] = 1.0f;

            q[3].diffuse = 0x40404040;
            q[3].pnt.x = -scale * 50 + i * scale * 10.0f + scale * 10.0f;
            q[3].pnt.y = j * scale * 10.0f + 0.0f + scale * 10.0f;
            q[3].pnt.z = scale * 50;
            q[3].tc[0] = 1.0f;
            q[3].tc[1] = 1.0f;

            NuRndrTri3dClip(q, 3, 0, toms_material[3]);
            NuRndrTri3dClip(&q[1], 3, 0, toms_material[3]);
        }
    }

    // the wall at the lowest x
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            q[0].diffuse = 0x40404040;
            q[0].pnt.x = -scale * 50;
            q[0].pnt.y = i * scale * 10.0f;
            q[0].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[0].tc[0] = 0.0f;
            q[0].tc[1] = 0.0f;

            q[1].diffuse = 0x40404040;
            q[1].pnt.x = -scale * 50;
            q[1].pnt.y = i * scale * 10.0f + scale * 10.0f;
            q[1].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[1].tc[0] = 1.0f;
            q[1].tc[1] = 0.0f;

            q[2].diffuse = 0x40404040;
            q[2].pnt.x = -scale * 50;
            q[2].pnt.y = i * scale * 10.0f;
            q[2].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[2].tc[0] = 0.0f;
            q[2].tc[1] = 1.0f;

            q[3].diffuse = 0x40404040;
            q[3].pnt.x = -scale * 50;
            q[3].pnt.y = i * scale * 10.0f + scale * 10.0f;
            q[3].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[3].tc[0] = 1.0f;
            q[3].tc[1] = 1.0f;

            NuRndrTri3dClip(q, 3, 0, toms_material[3]);
            NuRndrTri3dClip(&q[1], 3, 0, toms_material[3]);
        }
    }

    // the wall at the highest x
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            q[0].diffuse = 0x40404040;
            q[0].pnt.x = scale * 50;
            q[0].pnt.y = i * scale * 10.0f;
            q[0].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[0].tc[0] = 0.0f;
            q[0].tc[1] = 0.0f;

            q[1].diffuse = 0x40404040;
            q[1].pnt.x = scale * 50;
            q[1].pnt.y = i * scale * 10.0f + scale * 10.0f;
            q[1].pnt.z = -scale * 50 + j * scale * 10.0f;
            q[1].tc[0] = 1.0f;
            q[1].tc[1] = 0.0f;

            q[2].diffuse = 0x40404040;
            q[2].pnt.x = scale * 50;
            q[2].pnt.y = i * scale * 10.0f;
            q[2].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[2].tc[0] = 0.0f;
            q[2].tc[1] = 1.0f;

            q[3].diffuse = 0x40404040;
            q[3].pnt.x = scale * 50;
            q[3].pnt.y = i * scale * 10.0f + scale * 10.0f;
            q[3].pnt.z = -scale * 50 + j * scale * 10.0f + scale * 10.0f;
            q[3].tc[0] = 1.0f;
            q[3].tc[1] = 1.0f;

            NuRndrTri3dClip(q, 3, 0, toms_material[3]);
            NuRndrTri3dClip(&q[1], 3, 0, toms_material[3]);
        }
    }
}

/*
================
DEBUG_DebugPrints

Prints the values for debugging and the camera's place, and below them the page that SS_debug_menu names:
variables, ambient light, target, lights or sound effects. A star marks the selected line.
================
*/
void DEBUG_DebugPrints(SS_CAMERA_TYPE *camera)
{
    debug_sound_array[0] = "ANGELA_1";
    debug_sound_array[1] = "ANGELA_2";
    debug_sound_array[2] = "ANGELA_3";
    debug_sound_array[3] = "ANGELA_4";
    debug_sound_array[4] = "ANGELA_5";
    debug_sound_array[5] = "ANGELA_6";
    debug_sound_array[6] = "ANGELA_7";
    debug_sound_array[7] = "ANGELA_8";
    debug_sound_array[8] = "ANGELA_9";
    debug_sound_array[9] = "ANGELA_10";
    debug_sound_array[10] = "ANGELA_11";
    debug_sound_array[11] = "ANGELA_12";
    debug_sound_array[12] = "ANGELA_13";

    NuFntMoveAbs(1000, 1000);
    NuFntPrint("\nDEBUG X : %d.\n", SS_debug_x);
    NuFntPrint("DEBUG Y : %d.\n", SS_debug_y);

    NuFntPrint("Sin : %f.\n", NuTrigTable[SS_debug_x & 0xFFFF]);

    NuFntPrint("Camera position = (%02f,%02f,%02f)\n", camera->pos.x, camera->pos.y, camera->pos.z);

    NuFntPrint("Camera rotation = (%04f,%04f,%04f)\n", camera->rot.x, camera->rot.y, camera->rot.z);

    NuFntMoveAbs(8000, 1000);
    NuFntPrint("DEBUG menu : %d.\n", SS_debug_menu);

    switch (SS_debug_menu) {
    case 0:
        NuFntPrint("<<<VARIABLES>>> \n", SS_debug_menu);
        NuFntPrint("SS_game_state = %d\n", SS_game_state);
        NuFntPrint("Game_clock = %d\n", game_clock);
        NuFntPrint("Whose_turn = %d\n", whose_turn);
        NuFntPrint("Old Whose_turn = %d\n", old_whose_turn);
        break;

    case 1:
        NuFntPrint("<<<AMBIENT>>> \n", SS_debug_menu);
        if (SS_debug_selected == 0) {
            NuFntPrint("* R:%f\n", SS_debug_amb[0]);
        } else {
            NuFntPrint("  R:%f\n", SS_debug_amb[0]);
        }
        if (SS_debug_selected == 1) {
            NuFntPrint("* G:%f\n", SS_debug_amb[1]);
        } else {
            NuFntPrint("  G:%f\n", SS_debug_amb[1]);
        }
        if (SS_debug_selected == 2) {
            NuFntPrint("* B:%f\n", SS_debug_amb[2]);
        } else {
            NuFntPrint("  B:%f\n", SS_debug_amb[2]);
        }
        break;

    case 2:
        NuFntPrint("<<<SELECTION>>> \n", SS_debug_menu);
        if (SS_debug_target == 0) {
            NuFntPrint("* Currently Selected: Characters\n");
        } else {
            NuFntPrint("  Currently Selected: Characters\n");
        }
        if (SS_debug_target == 1) {
            NuFntPrint("* Currently Selected: POD_LIGHT\n");
        } else {
            NuFntPrint("  Currently Selected: POD_LIGHT\n");
        }
        if (SS_debug_target == 2) {
            NuFntPrint("* Currently Selected: AMBIENT_ALL\n");
        } else {
            NuFntPrint("  Currently Selected: AMBIENT_ALL\n");
        }
        if (SS_debug_target == 3) {
            NuFntPrint("* Currently Selected: LIGHT BEAM\n");
        } else {
            NuFntPrint("  Currently Selected: LIGHT BEAM\n");
        }
        if (SS_debug_target == 4) {
            NuFntPrint("* Currently Selected: NONE\n");
        } else {
            NuFntPrint("  Currently Selected: NONE\n");
        }
        break;

    case 3:
        NuFntPrint("<<<LIGHTS>>> \n", SS_debug_menu);
        NuFntPrint("\nLIGHT 1\n");
        if (SS_debug_selected == 0) {
            NuFntPrint("* R:%f\n", SS_debug_light[0]);
        } else {
            NuFntPrint("  R:%f\n", SS_debug_light[0]);
        }
        if (SS_debug_selected == 1) {
            NuFntPrint("* G:%f\n", SS_debug_light[1]);
        } else {
            NuFntPrint("  G:%f\n", SS_debug_light[1]);
        }
        if (SS_debug_selected == 2) {
            NuFntPrint("* B:%f\n", SS_debug_light[2]);
        } else {
            NuFntPrint("  B:%f\n", SS_debug_light[2]);
        }

        NuFntPrint("\nLIGHT 2\n");
        if (SS_debug_selected == 3) {
            NuFntPrint("* R:%f\n", SS_debug_light[3]);
        } else {
            NuFntPrint("  R:%f\n", SS_debug_light[3]);
        }
        if (SS_debug_selected == 4) {
            NuFntPrint("* G:%f\n", SS_debug_light[4]);
        } else {
            NuFntPrint("  G:%f\n", SS_debug_light[4]);
        }
        if (SS_debug_selected == 5) {
            NuFntPrint("* B:%f\n", SS_debug_light[5]);
        } else {
            NuFntPrint("  B:%f\n", SS_debug_light[5]);
        }

        NuFntPrint("\nLIGHT 3\n");
        if (SS_debug_selected == 6) {
            NuFntPrint("* R:%f\n", SS_debug_light[6]);
        } else {
            NuFntPrint("  R:%f\n", SS_debug_light[6]);
        }
        if (SS_debug_selected == 7) {
            NuFntPrint("* G:%f\n", SS_debug_light[7]);
        } else {
            NuFntPrint("  G:%f\n", SS_debug_light[7]);
        }
        if (SS_debug_selected == 8) {
            NuFntPrint("* B:%f\n", SS_debug_light[8]);
        } else {
            NuFntPrint("  B:%f\n", SS_debug_light[8]);
        }
        break;

    case 4:
        NuFntPrint("<<<SFX>>> \n", SS_debug_menu);
        NuFntPrint("SFX  = %s\n", debug_sound_array[SS_debug_selected]);
        break;
    }
}
