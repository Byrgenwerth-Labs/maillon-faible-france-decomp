// trans.c -- the ways from the game back to the menus and from the menus into the game: releases the memory
// of the one and loads the other

#include "common.h"

int leisure;
int science;
int arts;
int nature;
int literature;
int history;
int places;
int sport;
int people;
int entertainment;

/*
================
TRANS_Transition_To_FE

Runs once for each picture while SS_game_state is one of the TRANS_TO_FE states: fades out, releases the game,
loads the menus and fades in again. Then the state is that of the password, the credits, the white screen or
the main menu.
================
*/
void TRANS_Transition_To_FE(void)
{
    Playing_Mpeg = 0;
    switch (SS_game_state) {
    case TRANS_TO_FE_RELEASE_GAME_MEMORY:
        SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY1;
        break;
    case TRANS_TO_FE_RELEASE_GAME_MEMORY1:
        NuRndrRect2di(5600, 3360, 4096, 512, 0x80808080, toms_material[2]);

        status_of_fade = SS_Fade();

        ideal_alpha = 0;
        if (status_of_fade == 2) {
            SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY2;
        }
        break;
    case TRANS_TO_FE_RELEASE_GAME_MEMORY2:
        {
            int temp;

            for (temp = 0; temp < 48; temp++) {
                SS_StopChannel(temp);
            }

            LOADING_init_loading_bar(16, 2);

            INIT_Release_Main_Game_Memory();
            INIT_Pieces_To_Reload();
            NuRndrSwapStreamBuffers();

            INIT_Ready_For_Front_End();

            LIGHT_State = LIGHT_STUDIO_GREEN;

            SS_game_state = TRANS_TO_FE_RELEASE_GAME_MEMORY3;
            break;
        }
    case TRANS_TO_FE_RELEASE_GAME_MEMORY3:
        NuRndrRect2di(5600, 3360, 4096, 512, 0x80808080, toms_material[2]);

        status_of_fade = SS_Fade();

        ideal_alpha = 128;
        if (status_of_fade == 1) {
            if (game_mode == TOURNAMENT) {
                SS_game_state = FE_DISPLAY_PASSWORD;
                password_countdown = 250;

                if (start_championship_round >= 3) {
                    SS_game_state = FE_CREDITS;
                    password_countdown = 0;
                }
                break;
            }

            if (show_credits == 1) {
                SS_game_state = FE_CREDITS;
            } else {
                if (game_started == 1) {
                    SS_game_state = FE_WHITE;
                }
                if (game_started == 0) {
                    SS_game_state = FE_MAIN_MENU;
                }
            }
        }
        break;
    }
}

/*
================
TRANS_Transition_To_Game

Runs once for each picture while SS_game_state is one of the TRANS_TO_GAME states: shows the loading picture,
chooses the questions, gives the contestants their places, and loads the game. Then the state is
START_THE_GAME.
================
*/
void TRANS_Transition_To_Game(void)
{
    Playing_Mpeg = 0;
    switch (SS_game_state) {
    case TRANS_TO_GAME_BLACKEN_SCREEN:
        MenuMusic = 1;
        SS_standard_delay = 5;

        NuRndrRect2di(0, 0, 8192, 4096, 0x80808080, toms_material[4]);

        NuRndrRect2di(8176, 0, 2048, 4096, 0x80808080, toms_material[5]);

        if (fade_now == 0) {
            if (SS_IsChannelReady(2, 8)) {
                SS_StopChannel(0);
                SS_StopChannel(1);
                SS_StopChannel(2);
                SS_game_state = TRANS_TO_GAME_INIT_GAME;
            }
        }
        if (fade_now > 0) {
            check_state_change();
        }
        SS_Fade();
        break;
    case TRANS_TO_GAME_INIT_GAME:
        {
            char temporary_huge_buffer[500000];
            int i;

            NuRndrRect2di(0, 0, 8192, 4096, 0x80808080, toms_material[4]);

            NuRndrRect2di(8176, 0, 2048, 4096, 0x80808080, toms_material[5]);

            if (SS_standard_delay) {
                SS_standard_delay--;
            } else {
                // how often each pair of topics comes, as chosen under Bend The Rules: less, normal or more
                if (art_ent == 0) {
                    entertainment = 1;
                    arts = 1;
                }
                if (art_ent == 1) {
                    entertainment = 5;
                    arts = 5;
                }
                if (art_ent == 2) {
                    entertainment = 9;
                    arts = 9;
                }
                if (hist == 0) {
                    literature = 1;
                    history = 1;
                }
                if (hist == 1) {
                    literature = 5;
                    history = 5;
                }
                if (hist == 2) {
                    literature = 9;
                    history = 9;
                }
                if (peo_pla == 0) {
                    places = 1;
                    people = 1;
                }
                if (peo_pla == 1) {
                    places = 5;
                    people = 5;
                }
                if (peo_pla == 2) {
                    places = 9;
                    people = 9;
                }
                if (sci_nat == 0) {
                    nature = 1;
                    science = 1;
                }
                if (sci_nat == 1) {
                    nature = 5;
                    science = 5;
                }
                if (sci_nat == 2) {
                    nature = 9;
                    science = 9;
                }
                if (spo_lei == 0) {
                    leisure = 1;
                    sport = 1;
                }
                if (spo_lei == 1) {
                    leisure = 5;
                    sport = 5;
                }
                if (spo_lei == 2) {
                    leisure = 9;
                    sport = 9;
                }
                set_question_mode(difficulty_decision);

                Load_Question_Bank(temporary_huge_buffer, leisure, science, arts, nature, literature, history, places,
                        sport, people, entertainment);

                // fewer than seven players: spread them over the places. Number 24 is the blank contestant
                if (number_of_active_contestants == 5) {
                    newcontestant[5].fact = &contestant_fact[newcontestant[4].index];
                    newcontestant[5].index = newcontestant[4].index;
                    newcontestant[4].fact = &contestant_fact[newcontestant[3].index];
                    newcontestant[4].index = newcontestant[3].index;
                    newcontestant[3].fact = &contestant_fact[newcontestant[2].index];
                    newcontestant[3].index = newcontestant[2].index;
                    newcontestant[2].fact = &contestant_fact[newcontestant[1].index];
                    newcontestant[2].index = newcontestant[1].index;
                    newcontestant[1].fact = &contestant_fact[newcontestant[0].index];
                    newcontestant[1].index = newcontestant[0].index;

                    newcontestant[0].fact = &contestant_fact[24];
                    newcontestant[0].index = 24;
                }
                if (number_of_active_contestants == 4) {
                    newcontestant[4].fact = &contestant_fact[newcontestant[3].index];
                    newcontestant[4].index = newcontestant[3].index;
                    newcontestant[3].fact = &contestant_fact[newcontestant[2].index];
                    newcontestant[3].index = newcontestant[2].index;
                    newcontestant[2].fact = &contestant_fact[newcontestant[1].index];
                    newcontestant[2].index = newcontestant[1].index;
                    newcontestant[1].fact = &contestant_fact[newcontestant[0].index];
                    newcontestant[1].index = newcontestant[0].index;

                    newcontestant[0].fact = &contestant_fact[24];
                    newcontestant[0].index = 24;
                }
                if (number_of_active_contestants == 3) {
                    newcontestant[4].fact = &contestant_fact[newcontestant[2].index];
                    newcontestant[4].index = newcontestant[2].index;

                    newcontestant[3].fact = &contestant_fact[newcontestant[1].index];
                    newcontestant[3].index = newcontestant[1].index;

                    newcontestant[2].fact = &contestant_fact[newcontestant[0].index];
                    newcontestant[2].index = newcontestant[0].index;

                    newcontestant[1].fact = &contestant_fact[24];
                    newcontestant[1].index = 24;
                    newcontestant[0].fact = &contestant_fact[24];
                    newcontestant[0].index = 24;
                }
                if (number_of_active_contestants == 2) {
                    newcontestant[2].fact = &contestant_fact[newcontestant[0].index];
                    newcontestant[2].index = newcontestant[0].index;
                    newcontestant[4].fact = &contestant_fact[newcontestant[1].index];
                    newcontestant[4].index = newcontestant[1].index;

                    newcontestant[1].fact = &contestant_fact[24];
                    newcontestant[1].index = 24;
                    newcontestant[0].fact = &contestant_fact[24];
                    newcontestant[0].index = 24;
                }

                INIT_Release_Front_End_Memory();
                INIT_Ready_For_Main_Game();

                NuRndrSwapStreamBuffers();

                for (i = 0; i < 7; i++) {
                    newcontestant[i].fact->animation = REST;
                }

                init_contestants();
                panning_clock = 0;
                next_round = 0;
                SS_game_state = START_THE_GAME;
            }
            break;
        }
    }
}
