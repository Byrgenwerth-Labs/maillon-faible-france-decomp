// loading.c -- the loading bar, with a question to pass the time

#include "common.h"

int loading_bar;
int total_loading_bar;

/*
================
LOADING_init_loading_bar

Empties the bar. duration is the number of steps that fill it, type the picture it belongs to: 1 for the game,
2 for the front end. For the game it also chooses a random question of 100 letters or less, which is shown
meanwhile.
================
*/
void LOADING_init_loading_bar(int duration, int type)
{
    int i;

    loading_bar = 0;
    total_loading_bar = duration;
    if (type == 1) {
        question_num = (int) (NuRandFloat() * 255.0f);
        for (i = 0; i < 50; i++) {
            get_question(0);
            if (strlen(question_text) <= 100) {
                break;
            }
        }
        question_num = 0;
    }
}

/*
================
LOADING_increment_loading_bar

Moves the bar on by one step and shows it for four frames. It ends the scene that the caller has begun and
begins a new one. With type 1 there is a question over the bar up to 75 percent, and then its answer up to 95
percent. Does nothing while the legal text is shown.
================
*/
void LOADING_increment_loading_bar(int type)
{
    int i;

    if (SS_game_state == FE_LEGAL) {
        return;
    }
    NuRndrSwapStreamBuffers();

    loading_bar++;
    if (loading_bar > total_loading_bar) {
        loading_bar = total_loading_bar;
    }

    for (i = 0; i < 4; i++) {
        FONT_render_stored_letters();
        NuRndrEndScene();
        NuRndrSwapScreen(-1);

        NuPs2ReadPad(pad0);
        NuPs2ReadPad(pad1);

        NuRndrBeginScene(-1);
        NuRndrGradClear(2, 0, 0, 1.0f);
        FONT_init_stored_letters();

        switch (type) {
        case 2:
            NuRndrRect2di(5872, 3632, loading_bar * 3408 / total_loading_bar, 208, 0x80808080, toms_material[52]);
            break;
        case 1:
            NuRndrRect2di(5648, 3024, loading_bar * 3328 / total_loading_bar, 208, 0x80808080, toms_material[52]);

            if (loading_bar * 100 / total_loading_bar > 0 && loading_bar * 100 / total_loading_bar <= 75) {
                FONT_WriteQuestion(question_text, 16, 640, 3072, 0x8080807F, LEFT_JUSTIFY);
            }

            if (loading_bar * 100 / total_loading_bar >= 75 && loading_bar * 100 / total_loading_bar < 95) {
                NuRndrRect2di(0, 3424, 10240, 2400, 0x80000000, toms_material[52]);

                FONT_WriteStringFlash(question_answers[correct_answer], 20, 5120, 3136, 0x8000FFFF, CENTRE);
            }
            break;
        }
    }
}
