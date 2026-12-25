// anim.c -- chooses the animations of the seven contestants and draws them

#include "common.h"

short ANIM_Talking = -1;
int talking_frame = 120;
int target_talking_frame = 60;
float global_time;
int rest_triggered;
int ip;
int random_animation;
int random_num;
int new_anim;
int animations_to_play[10];
int animation_finished;
int animation_decided;
int first_animation_complete;
short animate_timer;
short set_clock;
int animation_count;

/*
================
SS_DrawCharacters

Chooses the next animation of each contestant whose last one is over, mostly by chance, and draws those who
are still in the game. When the one who was voted off is ready to go, the state changes from GOODBYE to
WALK_OF_SHAME.
================
*/
void SS_DrawCharacters(void)
{
    float total_keyframes;
    float frame_number;
    float time;
    float angle;
    float range;
    float keys_per_keyframe;
    SS_OBJECT_TYPE *ss_object_head;

    if (animate_timer >= 2) {
        animate_timer--;
    }
    NuRandFloat();

    for (ip = 0; ip < 7; ip++) {
        // choose the next animation, by what goes on in the game
        if (SS_game_state == START_THE_GAME || SS_game_state == GET_READY_FOR_THE_ROUND
                || SS_game_state == MEET_NEXT_CHARACTER || SS_game_state == SAY_SPEECH) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
            pick_waiting:
                random_animation = (int) (NuRandFloat() * 11.0f);
                random_num = (int) (NuRandFloat() * 100.0f);
                new_anim = newcontestant[ip].fact->animation;

                switch (random_animation) {
                case 0:
                    if (random_num < 100) {
                        new_anim = REST;
                    }
                    break;
                case 1:
                    if (random_num < 100) {
                        new_anim = FIDGET;
                    }
                    break;
                case 2:
                    if (random_num < 100) {
                        new_anim = ADJUST_FEET;
                    }
                    break;
                case 3:
                    if (random_num < 50) {
                        new_anim = HIPS;
                    }
                    break;
                case 4:
                    if (random_num < 50) {
                        new_anim = HANDS_BACK;
                    }
                    break;
                case 5:
                    if (random_num < 25) {
                        new_anim = FLICK_HAIR;
                    }
                    break;
                case 6:
                    if (random_num < 25) {
                        new_anim = LOOK_LEFT;
                    }
                    break;
                case 7:
                    if (random_num < 25) {
                        new_anim = LOOK_RIGHT;
                    }
                    break;
                case 8:
                    if (random_num < 50) {
                        new_anim = LEAN_ON_PODIUM;
                    }
                    break;
                case 9:
                    if (random_num < 25) {
                        new_anim = SCRATCH_HEAD;
                    }
                    break;
                case 10:
                    if (random_num < 25) {
                        new_anim = STRETCH;
                    }
                    break;
                }
                if (new_anim == newcontestant[ip].fact->animation) {
                    goto pick_waiting;
                } else {
                    newcontestant[ip].fact->animation = new_anim;
                }
            }
        }
        if (SS_game_state == PREPARE_FOR_NEW_CONTESTANT) {
            rest_triggered = 0;
        }

        if (SS_game_state >= LETS_PLAY && SS_game_state <= PASS) {
            if (newcontestant[whose_turn].fact->player_type == 1) {
                if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                pick_human_plays:
                    random_animation = (int) (NuRandFloat() * 9.0f);
                    random_num = (int) (NuRandFloat() * 100.0f);
                    new_anim = newcontestant[ip].fact->animation;

                    switch (random_animation) {
                    case 0:
                        if (random_num < 100) {
                            new_anim = REST;
                        }
                        break;
                    case 1:
                        if (random_num < 100) {
                            new_anim = FIDGET;
                        }
                        break;
                    case 2:
                        if (random_num < 100) {
                            new_anim = ADJUST_FEET;
                        }
                        break;
                    case 3:
                        if (random_num < 50) {
                            new_anim = HIPS;
                        }
                        break;
                    case 4:
                        if (random_num < 50) {
                            new_anim = HANDS_BACK;
                        }
                        break;
                    case 5:
                        if (random_num < 25) {
                            new_anim = FLICK_HAIR;
                        }
                        break;
                    case 6:
                        if (random_num < 50) {
                            new_anim = INSPIRATION;
                        }
                        break;
                    case 7:
                        if (random_num < 50) {
                            new_anim = LEAN_ON_PODIUM;
                        }
                        break;
                    case 8:
                        if (random_num < 25) {
                            new_anim = SCRATCH_HEAD;
                        }
                        break;
                    }
                    if (new_anim == newcontestant[ip].fact->animation) {
                        goto pick_human_plays;
                    } else {
                        newcontestant[ip].fact->animation = new_anim;
                    }
                }
            }

            if (ip != whose_turn || newcontestant[whose_turn].fact->player_type == 2) {
                if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                pick_other_plays:
                    random_animation = (int) (NuRandFloat() * 6.0f);
                    random_num = (int) (NuRandFloat() * 100.0f);
                    new_anim = newcontestant[ip].fact->animation;

                    switch (random_animation) {
                    case 0:
                        if (random_num < 100) {
                            new_anim = REST;
                        }
                        break;
                    case 1:
                        if (random_num < 40) {
                            new_anim = FLICK_HAIR;
                        }
                        break;
                    case 2:
                        if (random_num < 40) {
                            new_anim = INSPIRATION;
                        }
                        break;
                    case 3:
                        if (random_num < 40) {
                            new_anim = STRETCH;
                        }
                        break;
                    case 4:
                        if (random_num < 40) {
                            new_anim = LOOK_LEFT;
                        }
                        break;
                    case 5:
                        if (random_num < 40) {
                            new_anim = LOOK_RIGHT;
                        }
                        break;
                    }
                    if (new_anim == newcontestant[ip].fact->animation) {
                        goto pick_other_plays;
                    } else {
                        newcontestant[ip].fact->animation = new_anim;
                    }
                }
                if (ip == whose_turn && rest_triggered == 0) {
                    if (newcontestant[whose_turn].fact->status_of_animation == ANI_COMPLETE) {
                        newcontestant[whose_turn].fact->animation = REST;
                        rest_triggered = 1;
                    }
                }
            }

            animate_timer = 14000;
        }

        if (SS_game_state >= HEAD_TO_HEAD && SS_game_state <= SUDDEN_DEATH_RESULT) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
            pick_head_to_head:
                random_animation = (int) (NuRandFloat() * 11.0f);
                random_num = (int) (NuRandFloat() * 100.0f);
                new_anim = newcontestant[ip].fact->animation;

                switch (random_animation) {
                case 0:
                    if (random_num < 100) {
                        new_anim = REST;
                    }
                    break;
                case 1:
                    if (random_num < 100) {
                        new_anim = FIDGET;
                    }
                    break;
                case 2:
                    if (random_num < 100) {
                        new_anim = ADJUST_FEET;
                    }
                    break;
                case 3:
                    if (random_num < 50) {
                        new_anim = HIPS;
                    }
                    break;
                case 4:
                    if (random_num < 50) {
                        new_anim = HANDS_BACK;
                    }
                    break;
                case 5:
                    if (random_num < 25) {
                        new_anim = FLICK_HAIR;
                    }
                    break;
                case 6:
                    if (random_num < 50) {
                        new_anim = INSPIRATION;
                    }
                    break;
                case 7:
                    if (random_num < 50) {
                        new_anim = LEAN_ON_PODIUM;
                    }
                    break;
                case 8:
                    if (random_num < 25) {
                        new_anim = FLICK_HAIR;
                    }
                    break;
                case 9:
                    if (random_num < 50) {
                        new_anim = LOOK_LEFT;
                    }
                    break;
                case 10:
                    if (random_num < 50) {
                        new_anim = LOOK_RIGHT;
                    }
                    break;
                }
                if (new_anim == newcontestant[ip].fact->animation) {
                    goto pick_head_to_head;
                } else {
                    newcontestant[ip].fact->animation = new_anim;
                }
            }
        }
        if (SS_game_state == TIME_OVER) {
            if (animate_timer) {
                animate_timer--;

            pick_time_over:
                random_animation = (int) (NuRandFloat() * 18.0f);

                if (random_animation == 0 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == FIDGET) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = FIDGET;
                }
                if (random_animation == 1 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == FIDGET) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = FIDGET;
                }
                if (random_animation == 2 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == FIDGET) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = FIDGET;
                }
                if (random_animation == 3 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == ADJUST_FEET) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = ADJUST_FEET;
                }
                if (random_animation == 4 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == HIPS) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = HIPS;
                }
                if (random_animation == 5 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == HANDS_BACK) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = HANDS_BACK;
                }
                if (random_animation == 6 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == LEAN_ON_PODIUM) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = LEAN_ON_PODIUM;
                }
                if (random_animation == 7 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == REST) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = REST;
                }
                if (random_animation == 8 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == INSPIRATION) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = INSPIRATION;
                }
                if (random_animation == 9 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == LEAN_ON_PODIUM) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = LEAN_ON_PODIUM;
                }
                if (random_animation == 10 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == LOOK_LEFT) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = LOOK_LEFT;
                }
                if (random_animation == 11 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == LOOK_RIGHT) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = LOOK_RIGHT;
                }
                // the numbers from 13 on come here as well, and choose again below
                if (random_animation >= 12 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == FLICK_HAIR) {
                        goto pick_time_over;
                    }
                    newcontestant[ip].fact->animation = FLICK_HAIR;
                }
                if (random_animation == 13 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == FIDGET) {
                        goto pick_waiting;
                    }
                    newcontestant[ip].fact->animation = FIDGET;
                }
                if (random_animation == 14 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == ADJUST_FEET) {
                        goto pick_waiting;
                    }
                    newcontestant[ip].fact->animation = ADJUST_FEET;
                }
                if (random_animation == 15 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == LEAN_ON_PODIUM) {
                        goto pick_waiting;
                    }
                    newcontestant[ip].fact->animation = LEAN_ON_PODIUM;
                }
                if (random_animation == 16 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == ADJUST_FEET) {
                        goto pick_waiting;
                    }
                    newcontestant[ip].fact->animation = ADJUST_FEET;
                }
                if (random_animation == 17 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    if (newcontestant[ip].fact->animation == FIDGET) {
                        goto pick_waiting;
                    }
                    newcontestant[ip].fact->animation = FIDGET;
                }
            } else if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[ip].fact->animation = REST;
            }
        }

        if (SS_game_state == TARGET_REACHED) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[ip].fact->animation = REST;
            }
        }

        if (SS_game_state >= JB_VOTE_INTRO && SS_game_state <= HUMAN_VOTING) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[ip].fact->animation = REST;
            }
            if (SS_game_state == AI_VOTING) {
                if (ip == whose_turn) {
                    newcontestant[whose_turn].fact->animation = WRITING;
                } else if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                    newcontestant[ip].fact->animation = REST;
                }
            }

            if (SS_game_state == HUMAN_VOTING && valid_button_press == 1) {
                if (ip == whose_turn) {
                    newcontestant[whose_turn].fact->animation = WRITING;
                }
            } else if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[ip].fact->animation = REST;
            }
        }

        if (SS_game_state == VOTING_OVER) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[ip].fact->animation = REST;
            }
        }

        if (SS_game_state == PREPARE_TO_REVEAL) {
            newcontestant[whose_turn].fact->clock = 0;
        }
        if (SS_game_state == VOTE_REVEAL) {
            newcontestant[ip].fact->animation = REST;

            if (whose_turn == 7) {
                newcontestant[ip].fact->animation = REST;
            }
            if (ip == whose_turn) {
                newcontestant[whose_turn].fact->animation = PRESS_BUTTON;
            }
        }

        if (SS_game_state == STRONGEST_LINK_DECIDES) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[ip].fact->animation = REST;
            }
        }
        if (SS_game_state == SHOW_STATS) {
            if (newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
            pick_stats:
                random_animation = (int) (NuRandFloat() * 6.0f);
                random_num = (int) (NuRandFloat() * 100.0f);
                new_anim = newcontestant[ip].fact->animation;

                switch (random_animation) {
                case 0:
                    if (random_num < 100) {
                        new_anim = FIDGET;
                    }
                    break;
                case 1:
                    if (random_num < 100) {
                        new_anim = ADJUST_FEET;
                    }
                    break;
                case 2:
                    if (random_num < 50) {
                        new_anim = HIPS;
                    }
                    break;
                case 3:
                    if (random_num < 50) {
                        new_anim = HANDS_BACK;
                    }
                    break;
                case 4:
                    if (random_num < 25) {
                        new_anim = FLICK_HAIR;
                    }
                    break;
                case 5:
                    if (random_num < 100) {
                        new_anim = LEAN_ON_PODIUM;
                    }
                    break;
                }
                if (new_anim == newcontestant[ip].fact->animation) {
                    goto pick_stats;
                } else {
                    newcontestant[ip].fact->animation = new_anim;
                }
            }
            animation_decided = 0;
        }

        if (SS_game_state == START_ABUSE) {
            if (anne_says_goodbye == 0) {
                if (abuse_complete >= 2) {
                    animation_count = 2;

                pick_abuse:
                    random_animation = (int) (NuRandFloat() * 5.0f);

                    if (random_animation == 0 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                        if (newcontestant[ip].fact->animation == FIDGET) {
                            goto pick_abuse;
                        }
                        newcontestant[ip].fact->animation = FIDGET;
                    }
                    if (random_animation == 1 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                        if (newcontestant[ip].fact->animation == LEAN_ON_PODIUM) {
                            goto pick_abuse;
                        }
                        newcontestant[ip].fact->animation = LEAN_ON_PODIUM;
                    }
                    if (random_animation == 2 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                        if (newcontestant[ip].fact->animation == LEAN_ON_PODIUM) {
                            goto pick_abuse;
                        }
                        newcontestant[ip].fact->animation = LEAN_ON_PODIUM;
                    }
                    if (random_animation == 3 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                        if (newcontestant[ip].fact->animation == ADJUST_FEET) {
                            goto pick_abuse;
                        }
                        newcontestant[ip].fact->animation = ADJUST_FEET;
                    }
                    if (random_animation == 4 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                        if (newcontestant[ip].fact->animation == FIDGET) {
                            goto pick_abuse;
                        }
                        newcontestant[ip].fact->animation = FIDGET;
                    }
                }

                if (ip == voted_off_weakest_link && abuse_complete < 2) {
                    if (animation_count == 4) {
                    pick_accused:
                        random_animation = (int) (NuRandFloat() * 3.0f);

                        if (random_animation == 0 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                            if (newcontestant[ip].fact->animation == FIDGET) {
                                goto pick_accused;
                            }
                            newcontestant[ip].fact->animation = FIDGET;
                        }
                        if (random_animation == 1 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                            if (newcontestant[ip].fact->animation == LEAN_ON_PODIUM) {
                                goto pick_accused;
                            }
                            newcontestant[ip].fact->animation = LEAN_ON_PODIUM;
                        }
                        if (random_animation == 2 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                            if (newcontestant[ip].fact->animation == ADJUST_FEET) {
                                goto pick_accused;
                            }
                            newcontestant[ip].fact->animation = ADJUST_FEET;
                        }
                    }

                    if (animation_count == 2) {
                    pick_shocked:
                        random_animation = (int) (NuRandFloat() * 2.0f);

                        if (random_animation == 0 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                            if (newcontestant[ip].fact->animation == HANDS_IN_FACE) {
                                goto pick_shocked;
                            }
                            newcontestant[ip].fact->animation = HANDS_IN_FACE;
                            animation_count = 4;
                        }
                        if (random_animation == 1 && newcontestant[ip].fact->status_of_animation == ANI_COMPLETE) {
                            if (newcontestant[ip].fact->animation == DAMN_IT) {
                                goto pick_shocked;
                            }
                            newcontestant[ip].fact->animation = DAMN_IT;
                            animation_count = 4;
                        }
                    }
                }
            }

            if (anne_says_goodbye == 1) {
                if (newcontestant[voted_off_weakest_link].fact->status_of_animation == ANI_COMPLETE) {
                    newcontestant[voted_off_weakest_link].fact->animation = REST;
                }
            }
            animation_decided = 0;
        }

        if (SS_game_state == GOODBYE) {
            anne_says_goodbye = 0;

            if (newcontestant[voted_off_weakest_link].fact->status_of_animation == ANI_COMPLETE) {
                newcontestant[voted_off_weakest_link].fact->animation = REST;
                animation_decided = 0;
            }

            if (newcontestant[voted_off_weakest_link].fact->animation == REST) {
                newcontestant[voted_off_weakest_link].fact->clock = 0;
                SS_game_state = WALK_OF_SHAME;
            }
        }

        if (SS_game_state == WALK_OF_SHAME && animation_decided == 0) {
            animation_decided = 1;
            newcontestant[whose_turn].fact->status_of_animation = ANI_IN_PROGRESS;

            if (newcontestant[whose_turn].fact->gender == 1) {
                if (whose_turn < 4) {
                    if (newcontestant[voted_off_weakest_link].EMOTION_actual_perception_of_self_worth >= 128) {
                        newcontestant[whose_turn].fact->animation = FEMALE_WALK_STOMP_RIGHT;
                    } else if (newcontestant[voted_off_weakest_link].EMOTION_actual_outward_emotion >= 128) {
                        newcontestant[whose_turn].fact->animation = FEMALE_WALK_DEJECTED_RIGHT;
                    } else {
                        newcontestant[whose_turn].fact->animation = FEMALE_WALK_HAPPY_RIGHT;
                    }
                }
                if (whose_turn >= 4) {
                    if (newcontestant[voted_off_weakest_link].EMOTION_actual_perception_of_self_worth >= 128) {
                        newcontestant[whose_turn].fact->animation = FEMALE_WALK_STOMP_LEFT;
                    } else if (newcontestant[voted_off_weakest_link].EMOTION_actual_outward_emotion >= 128) {
                        newcontestant[whose_turn].fact->animation = FEMALE_WALK_DEJECTED_LEFT;
                    } else {
                        newcontestant[whose_turn].fact->animation = FEMALE_WALK_HAPPY_LEFT;
                    }
                }
            }
            if (newcontestant[whose_turn].fact->gender == 0) {
                if (whose_turn < 4) {
                    if (newcontestant[voted_off_weakest_link].EMOTION_actual_perception_of_self_worth >= 128) {
                        newcontestant[whose_turn].fact->animation = MALE_WALK_STOMP_RIGHT;
                    } else if (newcontestant[voted_off_weakest_link].EMOTION_actual_outward_emotion >= 128) {
                        newcontestant[whose_turn].fact->animation = MALE_WALK_DEJECTED_RIGHT;
                    } else {
                        newcontestant[whose_turn].fact->animation = MALE_WALK_HAPPY_RIGHT;
                    }
                }
                if (whose_turn >= 4) {
                    if (newcontestant[voted_off_weakest_link].EMOTION_actual_perception_of_self_worth >= 128) {
                        newcontestant[whose_turn].fact->animation = MALE_WALK_STOMP_LEFT;
                    } else if (newcontestant[voted_off_weakest_link].EMOTION_actual_outward_emotion >= 128) {
                        newcontestant[whose_turn].fact->animation = MALE_WALK_DEJECTED_LEFT;
                    } else {
                        newcontestant[whose_turn].fact->animation = MALE_WALK_HAPPY_LEFT;
                    }
                }
            }
        }
        if (SS_game_state == NEXT_ROUND) {
            newcontestant[ip].fact->animation = REST;
        }

        // place the body and both heads on the circle around Anne
        range = 2.0f;
        angle = (ip - 3) * 6000.0f;
        newcontestant[ip].ss_object.pos.x = (range + 0.5) * NuTrigTable[(int) angle & 0xFFFF];
        newcontestant[ip].ss_object.pos.y = -1.4f;
        newcontestant[ip].ss_object.pos.z = (range + 0.5) * NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF];
        newcontestant[ip].ss_object.rot.x = 0.0f;
        newcontestant[ip].ss_object.rot.y = angle - 16384.0f;
        newcontestant[ip].ss_object.rot.z = 0.0f;

        newcontestant[ip].head_open_ss_object.pos.x = (range + 0.5) * NuTrigTable[(int) angle & 0xFFFF];
        newcontestant[ip].head_open_ss_object.pos.y = -1.4f;
        newcontestant[ip].head_open_ss_object.pos.z = (range + 0.5) * NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF];
        newcontestant[ip].head_open_ss_object.rot.x = 0.0f;
        newcontestant[ip].head_open_ss_object.rot.y = angle - 16384.0f;
        newcontestant[ip].head_open_ss_object.rot.z = 0.0f;

        newcontestant[ip].head_closed_ss_object.pos.x = (range + 0.5) * NuTrigTable[(int) angle & 0xFFFF];
        newcontestant[ip].head_closed_ss_object.pos.y = -1.4f;
        newcontestant[ip].head_closed_ss_object.pos.z = (range + 0.5) * NuTrigTable[(int) (angle + 16384.0f) & 0xFFFF];
        newcontestant[ip].head_closed_ss_object.rot.x = 0.0f;
        newcontestant[ip].head_closed_ss_object.rot.y = angle - 16384.0f;
        newcontestant[ip].head_closed_ss_object.rot.z = 0.0f;

        if (newcontestant[ip].fact->player_type) {
            NUMTX mtx_array[256];
            NUMTX temp_mtx;
            short layerlist[] = { 0 };

            // how far the animation is
            total_keyframes = character_anim[newcontestant[ip].fact->animation].number_of_frames;

            keys_per_keyframe = 2.0f;
            frame_number = newcontestant[ip].fact->clock;
            time = frame_number / keys_per_keyframe;

            if (total_keyframes * keys_per_keyframe <= frame_number) {
                newcontestant[ip].fact->status_of_animation = ANI_COMPLETE;
                newcontestant[ip].fact->clock = 0;
            } else {
                newcontestant[ip].fact->status_of_animation = ANI_IN_PROGRESS;
            }

            // draw the body
            LIGHT_LightCharacter(ip);

            SS_DrawObject_NoLight(&newcontestant[ip].ss_object,
                    character_anim[newcontestant[ip].fact->animation].nu_pointer, time);

            // draw the head: the one with the open mouth is shown in turns with the other while the contestant talks
            if (ANIM_Talking == ip && talking_frame > target_talking_frame) {
                ss_object_head = &newcontestant[ip].head_open_ss_object;
            } else {
                ss_object_head = &newcontestant[ip].head_closed_ss_object;
            }

            temp_mtx = numtx_identity;
            NuMtxSetScale(&temp_mtx, &ss_object_head->scale);
            NuMtxRotateZ(&temp_mtx, ss_object_head->rot.z);
            NuMtxRotateX(&temp_mtx, ss_object_head->rot.x);
            NuMtxRotateY(&temp_mtx, ss_object_head->rot.y);
            NuMtxTranslate(&temp_mtx, &ss_object_head->pos);
            NuHGobjEvalAnim(ss_object_head->nu_object, character_anim[newcontestant[ip].fact->animation].nu_pointer,
                    time, 0, NULL, mtx_array);

            LIGHT_LightCharacter(ip);

            NuHGobjRndrMtxDwa(ss_object_head->nu_object, &temp_mtx, 1, layerlist, mtx_array, NULL);

            if (SS_game_state != PAUSE_MENU) {
                if (talking_frame > 0) {
                    talking_frame--;
                } else {
                    talking_frame = 70;
                    target_talking_frame = (int) (NuRandFloat() * 50.0f) + 10;
                }
            }
        }
    }
}
