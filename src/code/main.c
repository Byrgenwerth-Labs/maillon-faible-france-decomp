// main.c -- the start of the program and its main loop

#include "common.h"

int SS_clock = 0;
float SS_float_clock = 0.0f;
short do_once = 0;
int SS_standard_delay;
int SS_game_state;
int SS_debug_x;
int SS_debug_y;
NUPAD *pad1;

/*
================
main

Starts the machine and the library, fades in the loading picture while the console settles, loads what stays
in memory, and then runs the game frame by frame. SS_game_state says which part of the game draws and handles
a frame: a transition, the front end or the show itself. It never returns once the game runs.
================
*/
int main(int argc, char **argv)
{
    int norms_alpha;

    // The first pass starts the machine and the library. The next 32 fade in the loading picture, one step for
    // each frame. The last one loads what stays in memory
    do {
        if (do_once == 0) {
            NuFileInit(3);

            NuPs2Init();
            NuPs2InitIOP();

            NuPs2VideoSetPos(48, 0);

            NuPs2InitVideo(640, 256, 0, 48, 3);

            NuPs2VideoSetPos(800, 600);

            NuPs2InitVU();
            NuTrigInit();
            NuVpInit();
            NuTexInit();
            NuMtlInit();
            NuGobjInit();
            NuRndrInitEx(0x200000);
            NuLightInit();
            InitSkinning(0x200000);

            pad1 = NuPs2OpenPad(1, 0);
            SS_InitSoundModule();
            SS_game_state = FE_START;

            toms_material[52] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\loadbar.raw", 0, 1, 0, 3, 24);

            toms_material[2] = CreateAlphaBlendTextureXY(256, 64, "raw\\raw2\\loadps2.raw", 0, 1, 0, 3, 24);

            toms_material[3] = CreateAlphaBlendTextureXY(32, 32, "raw\\raw2\\black.raw", 0, 1, 0, 3, 24);

            toms_material[0] = SS_CreateMaterial("bmp\\legalps2.bmp", 0);

            NuRndrSwapStreamBuffers();

            do_once = 1;
        }

        if (do_once == 33) {
            INIT_Init_Permanent_Structures();
            SS_LoadSoundBank("ANNE");
            SS_SetSoundMemStart();

            do_once = 34;
        }

        if (do_once > 0 && do_once < 33) {
            if (do_once == 3) {
                NuPs2VideoSetPos(48, 0);
            }

            if (NuRndrBeginScene(-1)) {
                SS_NuRndrRect2di(0, 0, 10240, 7168, 0x80808080, toms_material[3]);

                norms_alpha = do_once * 4;
                NuRndrRect2di(5600, 3360, 4096, 512, ((norms_alpha & 0xFF) << 24) | 0x808080, toms_material[2]);

                NuRndrEndScene();
                NuRndrSwapScreen(-1);

                do_once++;
            }
        }
    } while (do_once != 34);

    NuRndrSwapStreamBuffers();

    if (do_once == 34) {
        // the game: one pass for each frame, until the machine is switched off
        for (;;) {
            SS_clock++;

            SS_float_clock += 0.0166666f;
            SS_SoundLoop();

            CONTROL_ProcessInputs(&camera_1, &newcontestant[0].ss_object);

            if (NuRndrBeginScene(-1)) {
                NuRndrGradClear(3, 0, 0, 1.0f);

                FONT_init_stored_letters();

                if (SS_game_state >= START_OF_TRANSITION_TO_FE && SS_game_state <= END_OF_TRANSITION_TO_FE) {
                    TRANS_Transition_To_FE();
                } else if (SS_game_state >= START_OF_FRONT_END && SS_game_state <= END_OF_FRONT_END) {
                    FRONTEND_FrontEnd(&camera_1);
                } else if (SS_game_state >= START_OF_TRANSITION_TO_GAME && SS_game_state <= END_OF_TRANSITION_TO_GAME) {
                    TRANS_Transition_To_Game();
                } else if (SS_game_state >= START_OF_MAIN_GAME && SS_game_state <= END_OF_MAIN_GAME) {
                    INGAME_InGame(&camera_1);
                }

                FONT_render_stored_letters();

                NuFntScale(16, 16);

                NuRndrEndScene();
            }

            NuRndrSwapScreen(-1);
        }
    }

    return 0;
}
