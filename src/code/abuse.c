// abuse.c -- what the host says to the contestants after a vote, and what they answer. The code calls the host
// Anne, as in the English game

#define ABUSE_C    // for globals.h: this file had SI_temp as a short
#include "common.h"

short speech_counter = 0;
short begin_abuse = 1;
short anne_speech;
char old_character_reply[32];
char insult_index[100][50];
short insult_total;
short i;
int anne_says_goodbye;

/*
================
RemoveDuplicate

Takes the insult that was just written to insult_index out of the list again when it is the given one. The
caller counts insult_total up behind this call.
================
*/
void RemoveDuplicate(char *do_not_add_string)
{
    if (!strcmp(insult_index[insult_total], do_not_add_string)) {
        insult_total--;
    }
}

/*
================
insult_list_generator

Fills insult_index with the names of the insults that suit the contestant whose turn it is, and insult_total
with their number. do_not_add_string is left out of the list: the insult that was used last.
================
*/
void insult_list_generator(char *do_not_add_string)
{
    short j;
    short i;

    for (i = 0; i < 100; i++) {
        for (j = 0; j < 50; j++) {
            insult_index[i][j] = '\0';
        }
    }
    insult_total = 0;

    // the topic of a question that the contestant got wrong. When there is one, its insult is the only one
    if (contestant_topic[newcontestant[whose_turn].index] != -1) {
        if (contestant_topic[newcontestant[whose_turn].index] != 10) {    // 10: a question from the tables
            switch (contestant_topic[newcontestant[whose_turn].index]) {
            case 0:    // leisure
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_3");
                break;
            case 1:    // science
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_1");
                break;
            case 2:    // arts
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_8");
                break;
            case 3:    // nature
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_7");
                break;
            case 4:    // literature
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_9");
                break;
            case 5:    // history
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_2");
                break;
            case 6:    // places
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_6");
                break;
            case 7:    // sport
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_10");
                break;
            case 8:    // people
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_5");
                break;
            case 9:    // entertainment
                strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_4");
                break;
            }
        } else {
            strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_22");
        }
        RemoveDuplicate(do_not_add_string);
        insult_total++;

        if (insult_total == 1) {
            return;
        }
    }

    // insults for the contestant's group
    if (newcontestant[whose_turn].fact->group == 0) {
        strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_18");
        RemoveDuplicate(do_not_add_string);
        insult_total++;
        strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_19");
        RemoveDuplicate(do_not_add_string);
        insult_total++;
        // never true: no contestant has this name
        if (!strcmp("GARY", newcontestant[whose_turn].fact->name)) {
            strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_20");
            RemoveDuplicate(do_not_add_string);
            insult_total++;
        }
    }

    if (newcontestant[whose_turn].fact->group == 1) {
        strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_12");
        RemoveDuplicate(do_not_add_string);
        insult_total++;
        strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_23");
        RemoveDuplicate(do_not_add_string);
        insult_total++;
    }

    if (newcontestant[whose_turn].fact->group == 2) {
        strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_11");
        RemoveDuplicate(do_not_add_string);
        insult_total++;
    }

    // insults for everybody
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_13");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_17");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_21");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_22");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_24");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_27");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INGAME_INSULT_29");
    RemoveDuplicate(do_not_add_string);
    insult_total++;

    strcpy(insult_index[insult_total], "ANNE_INSULT_1");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_2");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_3");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_4");
    RemoveDuplicate(do_not_add_string);
    insult_total++;

    strcpy(insult_index[insult_total], "ANNE_INSULT_6");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_7");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_8");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_9");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_10");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_11");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_12");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_13");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_14");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_15");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_16");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_17");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_18");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_19");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_20");
    RemoveDuplicate(do_not_add_string);
    insult_total++;

    strcpy(insult_index[insult_total], "ANNE_INSULT_22");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_23");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_24");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_25");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_26");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_27");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_28");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    strcpy(insult_index[insult_total], "ANNE_INSULT_29");
    RemoveDuplicate(do_not_add_string);
    insult_total++;
    // not counted, so the callers never choose it
    strcpy(insult_index[insult_total], "ANNE_INSULT_30");
    RemoveDuplicate(do_not_add_string);
}

/*
================
get_abuse_voted_off_weakest_link

One frame of the host's talk with the contestant who was voted off: the name, two insults, the contestant's
reply and the number of votes. anne_speech counts the steps, and each one waits until the last speech is over.
Returns 1 while it goes on and 0 at its end.
================
*/
int get_abuse_voted_off_weakest_link(void)
{
    static char speech[32];
    static char old_speech[32];
    static short topic_specific_insult = 0;
    char num_string[4];
    int temp_speech;
    short how_many_votes;
    short i;

    if (begin_abuse == 1) {
        SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
        printf("SI_Temp = %d\n", SI_temp);
        begin_abuse = 2;
        topic_specific_insult = 0;
        begin_abuse = 0;
        anne_speech = 0;

        alpha_fade = 128;
        ideal_alpha = 0;
    }

    ideal_camera_position = camera_position[voted_off_weakest_link + 3];
    whose_turn = voted_off_weakest_link;

    if (begin_abuse == 0) {
        status_of_fade = 2;

        switch (anne_speech) {
        case 0:    // the name
            if (SS_IsChannelReady(1, 8)) {
                ANIM_Talking = -1;
                printf("speech of weakest link!\n");
                strcpy(speech, "LONGNAME_");
                strcat(speech, newcontestant[whose_turn].fact->sound_bank);
                printf("speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                anne_speech = 1;
            }
            break;
        case 1:    // two insults, for wrong answers only
            if (SS_IsChannelReady(1, 8)) {
                if (newcontestant[whose_turn].questions_wrong > 0) {
                    ANIM_Talking = -1;
                    insult_list_generator("BLANK_STRING_SO_WILL_FAIL");
                    temp_speech = (int) (NuRandFloat() * insult_total);
                    strcpy(speech, insult_index[temp_speech]);
                    SS_PlayStream(insult_index[temp_speech], 1);
                }
                anne_speech = 2;
            }
            break;
        case 2:
            if (SS_IsChannelReady(1, 8)) {
                if (newcontestant[whose_turn].questions_wrong > 0) {
                    strcpy(old_speech, speech);
                    ANIM_Talking = -1;
                    insult_list_generator(old_speech);
                    temp_speech = (int) (NuRandFloat() * insult_total);
                    SS_PlayStream(insult_index[temp_speech], 1);
                }
                anne_speech = 3;
            }
            break;
        case 3:    // the contestant's reply
            if (SS_IsChannelReady(1, 8)) {
                if (newcontestant[whose_turn].questions_wrong > 0) {
                    if (newcontestant[whose_turn].EMOTION_actual_outward_emotion <= 128
                            && newcontestant[whose_turn].EMOTION_actual_perception_of_self_worth <= 128
                            && anne_speech == 3) {
                        temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_ACCEPT");
                        sprintf(num_string, "%d", temp_speech);
                        strcat(speech, num_string);
                        SS_PlayStream(speech, 1);
                        anne_speech = 4;
                        ANIM_Talking = whose_turn;
                        strcpy(old_character_reply, speech);
                    } else if (newcontestant[whose_turn].EMOTION_actual_outward_emotion >= 128
                            && newcontestant[whose_turn].EMOTION_actual_perception_of_self_worth <= 128
                            && anne_speech == 3) {
                        temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_IND");
                        sprintf(num_string, "%d", temp_speech);
                        strcat(speech, num_string);
                        SS_PlayStream(speech, 1);
                        anne_speech = 4;
                        ANIM_Talking = whose_turn;
                        strcpy(old_character_reply, speech);
                    } else if (newcontestant[whose_turn].EMOTION_actual_outward_emotion >= 128
                            && newcontestant[whose_turn].EMOTION_actual_perception_of_self_worth >= 128
                            && anne_speech == 3) {
                        temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_BLAME");
                        sprintf(num_string, "%d", temp_speech);
                        strcat(speech, num_string);
                        SS_PlayStream(speech, 1);
                        anne_speech = 4;
                        ANIM_Talking = whose_turn;
                        strcpy(old_character_reply, speech);
                    } else if (anne_speech == 3) {
                        temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        strcat(speech, "_BLAME");
                        sprintf(num_string, "%d", temp_speech);
                        strcat(speech, num_string);
                        SS_PlayStream(speech, 1);
                        anne_speech = 4;
                        ANIM_Talking = whose_turn;
                        strcpy(old_character_reply, speech);
                    }
                } else {
                    anne_speech = 4;
                }
            }
            break;
        case 4:    // the number of votes, or the other sentences of steps 5 to 7
            if (SS_IsChannelReady(1, 8)) {
                ANIM_Talking = -1;
                temp_speech = (int) (NuRandFloat() * 100.0f) + 1;

                anne_says_goodbye = 1;

                if (temp_speech <= 85) {
                    printf("number of votes speech!\n");
                    strcpy(speech, "ANNE_VOTING_");
                    how_many_votes = 0;
                    for (i = 0; i < 7; i++) {
                        if (newcontestant[i].voted_for == voted_off_weakest_link) {
                            how_many_votes++;
                        }
                    }

                    if (strongest_link_vote != -1) {
                        how_many_votes++;
                    }

                    switch (how_many_votes) {
                    case 1:
                        strcat(speech, "7");
                        break;
                    case 2:
                        strcat(speech, "7");
                        break;
                    case 3:
                        strcat(speech, "8");
                        break;
                    case 4:
                        strcat(speech, "9");
                        break;
                    case 5:
                        strcat(speech, "10");
                        break;
                    case 6:
                        strcat(speech, "11");
                        break;
                    default:
                        strcat(speech, "7");
                        break;
                    }
                    printf("about to play sample %s\n", speech);
                    SS_PlayStream(speech, 1);

                    anne_speech = 8;
                } else {
                    anne_speech = 5;
                }
            }
            break;
        case 5:
            if (newcontestant[whose_turn].questions_wrong) {
                ANIM_Talking = -1;
                printf("alt number of votes speech!\n");
                strcpy(speech, "LONGNAME_");
                strcat(speech, newcontestant[voted_off_weakest_link].fact->sound_bank);
                printf("speech = %s\n", speech);
                SS_PlayStream(speech, 1);
            }

            anne_speech = 6;
            break;
        case 6:
            if (SS_IsChannelReady(1, 8)) {
                strcpy(speech, "ANNE_VOTING_13");
                SS_PlayStream(speech, 1);

                anne_speech = 7;
            }
            break;
        case 7:
            if (SS_IsChannelReady(1, 8)) {
                strcpy(speech, "ANNE_VOTING_14");
                SS_PlayStream(speech, 1);
                anne_speech = 8;
            }
            break;
        case 8:    // the end
            if (SS_IsChannelReady(1, 8)) {
                ANIM_Talking = -1;
                anne_speech = 0;
                begin_abuse = 1;
                for (i = 0; i < 24; i++) {
                    contestant_topic[i] = -1;
                }
                return 0;
            }
            break;
        }
    }
    return 1;
}

/*
================
get_abuse_votees_of_weakest_link

One frame of the host's talk with a contestant who voted for the weakest link: the name, an insult, a reply, a
sentence of the host's about the vote, and the contestant's reason for it. anne_speech counts the steps. Returns 2
while it goes on and 1 at its end.
================
*/
int get_abuse_votees_of_weakest_link(int votee)
{
    char speech[32];
    int temp_speech;
    char num_string[4];

    whose_turn = votee;

    if (begin_abuse == 1) {
        LIGHT_State = LIGHT_STUDIO_GREEN;
        begin_abuse = 0;
        anne_speech = 0;
    }

    ideal_camera_position = camera_position[votee + 3];

    switch (anne_speech) {
    case 0:    // the name
        if (SS_IsChannelReady(1, 8)) {
            ANIM_Talking = -1;
            strcpy(speech, "LONGNAME_");
            strcat(speech, newcontestant[whose_turn].fact->sound_bank);
            printf("speech = %s\n", speech);
            SS_PlayStream(speech, 1);
            anne_speech = 1;
        }
        break;
    case 1:    // an insult, for wrong answers only
        if (SS_IsChannelReady(1, 8)) {
            if (newcontestant[whose_turn].questions_wrong > 0) {
                ANIM_Talking = -1;
                insult_list_generator("DUD_STRING_THAT_DOES_NOTHING");
                temp_speech = (int) (NuRandFloat() * insult_total);
                SS_PlayStream(insult_index[temp_speech], 1);
            }
            anne_speech = 2;
        }
        // fall through
    case 2:    // the contestant's reply
        if (SS_IsChannelReady(1, 8)) {
            if (newcontestant[whose_turn].questions_wrong > 0) {
                if (newcontestant[whose_turn].EMOTION_actual_outward_emotion <= 128
                        && newcontestant[whose_turn].EMOTION_actual_perception_of_self_worth <= 128
                        && anne_speech == 2) {
                    temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_ACCEPT");
                    sprintf(num_string, "%d", temp_speech);
                    strcat(speech, num_string);
                    SS_PlayStream(speech, 1);
                    anne_speech = 3;
                    ANIM_Talking = whose_turn;
                    strcpy(old_character_reply, speech);
                } else if (newcontestant[whose_turn].EMOTION_actual_outward_emotion >= 128
                        && newcontestant[whose_turn].EMOTION_actual_perception_of_self_worth <= 128
                        && anne_speech == 2) {
                    temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_IND");
                    sprintf(num_string, "%d", temp_speech);
                    strcat(speech, num_string);
                    SS_PlayStream(speech, 1);
                    anne_speech = 3;
                    ANIM_Talking = whose_turn;
                    strcpy(old_character_reply, speech);
                } else if (anne_speech == 2) {
                    temp_speech = (int) (NuRandFloat() * 3.0f) + 1;
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_BLAME");
                    sprintf(num_string, "%d", temp_speech);
                    strcat(speech, num_string);
                    SS_PlayStream(speech, 1);
                    anne_speech = 3;
                    ANIM_Talking = whose_turn;
                    strcpy(old_character_reply, speech);
                }
            } else {
                anne_speech = 3;
            }
        }
        break;
    case 3:    // a sentence of the host's about the vote
        if (SS_IsChannelReady(1, 8)) {
            ANIM_Talking = -1;
            if (voted_off_weakest_link == strongest_link) {
                printf("VOTED OFF RIVAL\n");
                strcpy(speech, "ANNE_VOTING_17");
            } else {
                temp_speech = (int) (NuRandFloat() * 100.0f);
                if (temp_speech >= 66) {
                    strcpy(speech, "ANNE_VOTING_4");
                } else if (newcontestant[voted_off_weakest_link].fact->gender == 0) {
                    strcpy(speech, "ANNE_VOTING_5");
                } else {
                    strcpy(speech, "ANNE_VOTING_6");
                }
            }
            printf("speech = %s\n", speech);
            printf("about to play %s \n", speech);
            SS_PlayStream(speech, 1);
            anne_speech = 4;
            speech_counter = 0;
        }
        break;
    case 4: {    // the contestant's reason
        int rand;
        int i;

        if (SS_IsChannelReady(1, 8)) {
            // Looks up to 40 times for a reason that fits the contestant's dislikes. BUG: the cast takes NuRandFloat()
            // alone, which is below 1. So rand is always 0, and the first reason that applies is taken at once
            for (i = 0; i < 40; i++) {
                if (newcontestant[voted_off_weakest_link].amount_lost > bank_amounts[3]) {
                    rand = (int) NuRandFloat() * 256;
                    if ((newcontestant[whose_turn].fact->hates_losing_money > 48 && rand < 32) || rand < 23) {
                        ANIM_Talking = whose_turn;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        if (newcontestant[voted_off_weakest_link].fact->gender == 0) {
                            strcat(speech, "_AR05");
                        } else {
                            strcat(speech, "_AR06");
                        }
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        anne_speech = 5;
                        break;
                    }
                }

                if (newcontestant[voted_off_weakest_link].question_accuracy < 50) {
                    rand = (int) NuRandFloat() * 256;
                    if ((newcontestant[whose_turn].fact->hates_questions_wrong > 224 && rand < 32) || rand < 23) {
                        ANIM_Talking = whose_turn;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        if (newcontestant[voted_off_weakest_link].fact->gender == 0) {
                            strcat(speech, "_AR01");
                        } else {
                            strcat(speech, "_AR02");
                        }
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        anne_speech = 5;
                        break;
                    }
                }

                if (voted_off_weakest_link == strongest_link) {
                    ANIM_Talking = whose_turn;
                    strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                    strcat(speech, "_AR09");
                    printf("speech = %s\n", speech);
                    SS_PlayStream(speech, 1);
                    anne_speech = 5;
                    break;
                }

                // the contestant's own time, not that of the one who was voted off
                if (newcontestant[whose_turn].time_avg > 550) {
                    rand = (int) NuRandFloat() * 256;
                    if ((newcontestant[whose_turn].fact->hates_dithering > 48 && rand < 32) || rand < 23) {
                        ANIM_Talking = whose_turn;
                        strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                        if (newcontestant[voted_off_weakest_link].fact->gender == 0) {
                            strcat(speech, "_AR03");
                        } else {
                            strcat(speech, "_AR04");
                        }
                        printf("speech = %s\n", speech);
                        SS_PlayStream(speech, 1);
                        anne_speech = 5;
                        break;
                    }
                }
            }

            if (anne_speech == 4) {
                printf("doesn't like the person! -> default behaviour\n");
                ANIM_Talking = whose_turn;
                strcpy(speech, newcontestant[whose_turn].fact->sound_bank);
                if (newcontestant[voted_off_weakest_link].fact->gender == 0) {
                    strcat(speech, "_AR07");
                } else {
                    strcat(speech, "_AR08");
                }
                printf("speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                anne_speech = 5;
            }
        }
        break;
    }
    case 5:
        if (SS_IsChannelReady(1, 8)) {
            ANIM_Talking = -1;
            anne_speech = 6;
            SS_standard_delay = 75;
        }
        break;
    case 6:
        ANIM_Talking = -1;
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            anne_speech = 0;
            speech_counter = 0;
            begin_abuse = 1;
            return 1;
        }
        break;
    }
    return 2;
}
