// frontend.c -- the menus: legal texts and films at the start, main menu, choice of the players, rules,
// difficulty, the passwords of the championship, and the credits

#include "common.h"

short pad_flash = 60;
short black_delay = -1;
int password = -1;
int order_count = 0;
short anne_said_rules = 0;
short credit_scroll_y = 1;
short max_lines = 2;
short page_number = 0;
short old_page_number = 0;
short scroll_timer = 0;
short alpha_white = 0;
int number_of_demos_played = 0;
short anne_multi_player_comment = 0;
// The championship's passwords: three for each contestant, for the rounds 2 to 4. The lowest five bits are the
// contestant, counted from 1. Above them are eight steps through the faces, two bits each: 0 up, 1 down, 2 left,
// 3 right
int champ_codes[72] = {
    1332366, 442833, 1369219, 939140, 444361, 722052, 1302890, 87415, 1318547, 1316216, 1761730, 844132, 1017482,
    853360, 935278, 1773935, 1971350, 497014, 517493, 943756, 2015598, 1179277, 975206, 2089332, 504969, 1789995,
    414674, 793226, 1364334, 1594003, 758916, 1161586, 1650740, 869520, 327626, 779905, 1126776, 1046569, 1041451,
    2095153, 1283120, 1784165, 1833003, 1702539, 1971062, 452245, 1828396, 413239, 1389509, 1067987, 1397815,
    806443, 1791341, 1387558, 938860, 310826, 818122, 805734, 1160246, 1244706, 1702769, 412533, 447543, 1649711,
    1076182, 938863, 1807310, 2092396, 315344, 1768996, 1993581, 519021
};
// flags: 0x01 a heading, 0x10 a new page, 0x80 the end. A ypos of -1 is 12 lines below the one before
credit_struct ps2_credits[] = {
    { 0x10, 0, "" },
    { 0x09, 10, "Activision Studios" },
    { 0x09, 28, "Head of Studio" },
    { 0x09, -1, "Executive Producer / Programming" },
    { 0x08, -1, "Tom Heath" },
    { 0x09, 70, "Programming" },
    { 0x08, -1, "Simon Franco" },
    { 0x08, -1, "Norman Liu" },
    { 0x09, 112, "Additional Programming" },
    { 0x08, -1, "Stephen Harding" },
    { 0x08, -1, "Gary Vine" },
    { 0x10, 0, "" },
    { 0x09, 20, "Graphic Artist" },
    { 0x08, -1, "Ed Niblett" },
    { 0x09, 50, "Art Director" },
    { 0x08, -1, "Jason Millson" },
    { 0x09, 80, "Producer" },
    { 0x08, -1, "Julie Man" },
    { 0x09, 110, "Production Coordinator" },
    { 0x08, -1, "Daniel Rose" },
    { 0x10, 0, "" },
    { 0x09, 20, "Additional Production" },
    { 0x08, -1, "Graham Fuchs" },
    { 0x09, 50, "Design" },
    { 0x08, -1, "Tom Heath" },
    { 0x09, 80, "VP, European Studios" },
    { 0x08, -1, "Julian Lynn-Evans" },
    { 0x09, 110, "EVP, Worldwide Studios" },
    { 0x08, -1, "Larry Goldberg" },
    { 0x30, 0, "" },
    { 0x09, 10, "Special Thanks" },
    { 0x08, -1, "Jenny Heath" },
    { 0x08, -1, "Ko-Shuey Harding" },
    { 0x08, -1, "Jackie Millson" },
    { 0x08, -1, "Wendy Vine" },
    { 0x08, -1, "Kate Young" },
    { 0x08, -1, "Sin Yee Liu" },
    { 0x08, -1, "Laird Malamed" },
    { 0x08, -1, "Mark Lamia" },
    { 0x08, -1, "Stephanie O' Malley" },
    { 0x08, -1, "Peter Muravez" },
    { 0x10, 0, "" },
    { 0x09, 10, "Activision UK" },
    { 0x09, 28, "Senior VP European Publishing" },
    { 0x08, -1, "Scott Dodkins" },
    { 0x09, 58, "Director of Strategic" },
    { 0x09, -1, "Marketing Europe" },
    { 0x08, -1, "Roger Walkden" },
    { 0x09, 100, "Marketing Manager" },
    { 0x08, -1, "Carolyn London" },
    { 0x09, 130, "PR Manager" },
    { 0x08, -1, "Nina Jenkins" },
    { 0x10, 0, "" },
    { 0x09, 20, "Head of Publishing Services" },
    { 0x08, -1, "Nathalie Dove" },
    { 0x09, 50, "Creative Services Manager" },
    { 0x08, -1, "Jackie Whale" },
    { 0x09, 80, "European Operations Manager" },
    { 0x08, -1, "Heather Clarke" },
    { 0x09, 110, "Production Administrator" },
    { 0x08, -1, "Victoria Fisher" },
    { 0x10, 0, "" },
    { 0x09, 20, "Accounts Payable Controller" },
    { 0x08, -1, "Sarah Bryson" },
    { 0x09, 50, "Localisation Project Manager" },
    { 0x08, -1, "Simon Dawes" },
    { 0x09, 80, "Licensing" },
    { 0x08, -1, "Paul Comben" },
    { 0x09, 110, "Packaging Design" },
    { 0x08, -1, "Wellington Design, Aylesbury" },
    { 0x10, 0, "" },
    { 0x09, 10, "Activision US" },
    { 0x09, 28, "Attorney," },
    { 0x09, -1, "Business & Legal Affairs" },
    { 0x08, -1, "Greg Deutsch" },
    { 0x09, 70, "Paralegal" },
    { 0x08, -1, "Michael Larson" },
    { 0x09, 100, "Brand Manager" },
    { 0x08, -1, "Jennifer Stornetta" },
    { 0x09, 130, "VP, Global Brand Manager" },
    { 0x08, -1, "Tricia Bertero" },
    { 0x10, 0, "" },
    { 0x09, 10, "EVP, Global Brand Manager" },
    { 0x08, -1, "Kathy Vrabeck" },
    { 0x09, 40, "Financial Analyst," },
    { 0x09, -1, "Studio Operations" },
    { 0x08, -1, "Stacy Sooter" },
    { 0x09, 82, "Director of Corp. Communications" },
    { 0x08, -1, "Michelle Nino" },
    { 0x09, 112, "VP of Corp. Communications" },
    { 0x08, -1, "Maryanne Lataif" },
    { 0x10, 0, "" },
    { 0x09, 10, "Activision Quality Assurance" },
    { 0x09, 28, "Project Lead" },
    { 0x08, -1, "Jason Levine" },
    { 0x09, 58, "Senior Project Lead" },
    { 0x08, -1, "Ben Deguzman" },
    { 0x09, 88, "QA Console Manager" },
    { 0x08, -1, "Joe Favazza" },
    { 0x09, 118, "Floor Lead" },
    { 0x08, -1, "Charles Price" },
    { 0x10, 0, "" },
    { 0x09, 30, "Testers" },
    { 0x08, -1, "Rama Griffith" },
    { 0x08, -1, "Aaron Justman" },
    { 0x08, -1, "Maurice Wilson" },
    { 0x08, -1, "Mark Yao" },
    { 0x08, -1, "Frank Yu" },
    { 0x08, -1, "Paul Goldilla" },
    { 0x08, -1, "Kayvon Shahir" },
    { 0x10, 0, "" },
    { 0x09, 20, "Question Lead" },
    { 0x08, -1, "Jason Levine" },
    { 0x09, 50, "Question Testers" },
    { 0x08, -1, "Brad Arnold" },
    { 0x08, -1, "Jay Sosnicki" },
    { 0x08, -1, "Chris Keim" },
    { 0x08, -1, "Todd Komesu" },
    { 0x08, -1, "Michael Sparks" },
    { 0x08, -1, "Kragen Lum" },
    { 0x10, 0, "" },
    { 0x08, 20, "Sam Nouriani" },
    { 0x08, -1, "Nadine Theuzillot" },
    { 0x08, -1, "Tim Vanlaw" },
    { 0x08, -1, "Jason Wong" },
    { 0x08, -1, "Marilena Morini" },
    { 0x08, -1, "Bruce Campbell" },
    { 0x08, -1, "Alex Coleman" },
    { 0x08, -1, "Chad Fazzaro" },
    { 0x08, -1, "Jay Franke" },
    { 0x08, -1, "Sion Gibson" },
    { 0x10, 0, "" },
    { 0x08, 20, "Anthony Korotko" },
    { 0x08, -1, "Matt McClure" },
    { 0x08, -1, "Jeff Moxley" },
    { 0x08, -1, "Geoff Olsen" },
    { 0x08, -1, "Jason Potter" },
    { 0x08, -1, "Brad Saavedra" },
    { 0x08, -1, "Chad Siedhoff" },
    { 0x08, -1, "Henry Villaneuva" },
    { 0x08, -1, "Jon Virtes" },
    { 0x08, -1, "Glenn Vistante" },
    { 0x10, 0, "" },
    { 0x08, 20, "Eric Zimmerman" },
    { 0x08, -1, "Nick Falzon" },
    { 0x08, -1, "David Feinberg" },
    { 0x08, -1, "Collin Hayden" },
    { 0x08, -1, "Paul Kennedy" },
    { 0x08, -1, "Andy Lamp" },
    { 0x08, -1, "Jay Richards" },
    { 0x08, -1, "John Rosser" },
    { 0x08, -1, "Jefrey Sedivy" },
    { 0x08, -1, "Jesse Shannon" },
    { 0x10, 0, "" },
    { 0x08, 20, "Kevin Spangler" },
    { 0x08, -1, "Omari Valentine" },
    { 0x08, -1, "Hans Wakelin" },
    { 0x08, -1, "Jon Palevsky" },
    { 0x08, -1, "Willie Bolton" },
    { 0x08, -1, "Jason Levine" },
    { 0x08, -1, "Ben DeGuzman" },
    { 0x08, -1, "Joe Favazza" },
    { 0x08, -1, "Jeremy Gage" },
    { 0x10, 0, "" },
    { 0x09, 30, "QA Special Thanks" },
    { 0x08, -1, "Tanya Langston" },
    { 0x08, -1, "Nadine Theuzillot" },
    { 0x08, -1, "Jason Wong" },
    { 0x08, -1, "Jim Summers" },
    { 0x08, -1, "Tim Vanlaw" },
    { 0x08, -1, "Sam Nouriani" },
    { 0x08, -1, "Jeremy Gage" },
    { 0x10, 0, "" },
    { 0x08, 20, "Alex Coleman" },
    { 0x08, -1, "Jon Virtes" },
    { 0x08, -1, "Michael Beck" },
    { 0x08, -1, "Jason Potter" },
    { 0x08, -1, "Glenn Vistante" },
    { 0x08, -1, "Bruce Campbell" },
    { 0x08, -1, "Nicholas Favazza" },
    { 0x08, -1, "Nathan Lum" },
    { 0x10, 0, "" },
    { 0x09, 10, "BBC Interactive Multimedia" },
    { 0x09, 28, "Producer" },
    { 0x08, -1, "Gigi Misra" },
    { 0x09, 58, "Executive Producer" },
    { 0x08, -1, "Dave Anderson" },
    { 0x09, 88, "Director, Multimedia" },
    { 0x08, -1, "Dave Lee" },
    { 0x09, 118, "Head of Rights and Acquisitions" },
    { 0x08, -1, "Sian Teasdale" },
    { 0x10, 0, "" },
    { 0x09, 10, "BBC TV Production Team" },
    { 0x09, 28, "Executive Producer" },
    { 0x08, -1, "Ruth Davies" },
    { 0x09, 58, "Assistant Producer" },
    { 0x08, -1, "Becca Walker" },
    { 0x09, 88, "Directors" },
    { 0x08, -1, "Simon Staffurth" },
    { 0x08, -1, "James Ditchfield" },
    { 0x10, 0, "" },
    { 0x09, 20, "Special Thanks" },
    { 0x08, 50, "To all the people who" },
    { 0x08, -1, "make the show the success it is." },
    { 0x08, -1, "" },
    { 0x08, -1, "The Weakest Link" },
    { 0x08, -1, "is based on the format created by" },
    { 0x08, -1, "Fintan Coyle" },
    { 0x08, -1, "Cathy Dunning" },
    { 0x10, 0, "" },
    { 0x09, 60, "Console Engine" },
    { 0x08, -1, "Designed and developed by" },
    { 0x08, -1, "Traveller's Tales Limited." },
    { 0x08, -1, "" },
    { 0x10, 0, "" },
    { 0x09, 40, "Special Thanks" },
    { 0x08, 60, "Jon Burton" },
    { 0x08, -1, "Steve Monks" },
    { 0x08, -1, "Dave Dootson" },
    { 0x08, -1, "Leon Warren" },
    { 0x10, 0, "" },
    { 0x09, 60, "Special Thanks" },
    { 0x08, -1, "Jon Briggs" },
    { 0x08, -1, "and all at the" },
    { 0x08, -1, "Excellent Voice Company" },
    { 0x10, 0, "" },
    { 0x09, 40, "Original music" },
    { 0x08, -1, "Paul Farrer (PRS)." },
    { 0x08, -1, "Copyright 2000 for the world" },
    { 0x08, -1, "by The Music Factor Ltd. (PRS)," },
    { 0x08, -1, "courtesy of" },
    { 0x08, -1, "Paul Rodriguez Music Ltd." },
    { 0x10, 0, "" },
    { 0x09, 20, "Audio post-production" },
    { 0x08, -1, "Game Audio Ltd. and DevSound" },
    { 0x09, 60, "Motion Capture" },
    { 0x08, -1, "AudioMotion Ltd." },
    { 0x09, 100, "Image and audio processing" },
    { 0x08, -1, "Evolutions" },
    { 0x08, -1, "Television Matinee" },
    { 0x10, 0, "" },
    { 0x09, 20, "Film Studios" },
    { 0x08, -1, "BBC Television Centre" },
    { 0x08, -1, "Magic Eye Studios" },
    { 0x08, -1, "Pinewood Studios" },
    { 0x09, 95, "Sound Studios" },
    { 0x08, -1, "Hobson's International" },
    { 0x10, 0, "" },
    { 0x09, 40, "Question compilation" },
    { 0x08, -1, "Freequizzes Ltd." },
    { 0x09, 80, "Script writing" },
    { 0x08, -1, "Mark Angus" },
    { 0x10, 0, "" },
    { 0x09, 30, "Contestant Voices" },
    { 0x08, -1, "Andrew Bicknell" },
    { 0x08, -1, "Mike Hurley" },
    { 0x08, -1, "Enn Reitel" },
    { 0x08, -1, "Ruth Jones" },
    { 0x08, -1, "Caron Pascoe" },
    { 0x08, -1, "Laura Shavin" },
    { 0x10, 0, "" },
    { 0x09, 30, "Contestant Images" },
    { 0x08, -1, "Tony Hughes" },
    { 0x08, -1, "Angela Cook" },
    { 0x08, -1, "Bruni Brar" },
    { 0x08, -1, "Simon Dawes" },
    { 0x08, -1, "Valerie Bowe" },
    { 0x08, -1, "Alex Wylde" },
    { 0x08, -1, "Tamsin Lucas" },
    { 0x08, -1, "Nicola Young" },
    { 0x10, 0, "" },
    { 0x08, 30, "Debbie McLaren" },
    { 0x08, -1, "Moreen Majiwa" },
    { 0x08, -1, "Sharon Smith" },
    { 0x08, -1, "Omdip Dale" },
    { 0x08, -1, "Clifford Muguwe" },
    { 0x08, -1, "Liz Smith" },
    { 0x08, -1, "Atif Mir" },
    { 0x08, -1, "Scott Dodkins" },
    { 0x10, 0, "" },
    { 0x08, 30, "Julian Lynn-Evans" },
    { 0x08, -1, "Tom Heath" },
    { 0x08, -1, "Roger Walkden" },
    { 0x08, -1, "Nathalie Dove" },
    { 0x08, -1, "Julie Man" },
    { 0x08, -1, "Jason Millson" },
    { 0x08, -1, "Gary Vine" },
    { 0x08, -1, "Heather Clarke" },
    { 0x10, 0, "" },
    { 0x08, 30, "...and of course," },
    { 0x08, -1, "a huge thank you to" },
    { 0x08, -1, "Anne Robinson" },
    { 0x08, -1, "for making our game" },
    { 0x08, -1, "the genuine article," },
    { 0x08, -1, "and for providing us with" },
    { 0x08, -1, "hours of much-needed abuse." },
    { 0x10, 0, "" },
    { 0x09, 45, "Special Thanks" },
    { 0x08, 65, "John Penrose" },
    { 0x08, -1, "John Webber" },
    { 0x08, -1, "Tracey Chapman" },
    { 0x10, 0, "" },
    { 0x08, 50, "The Weakest Link promo 'Rules'" },
    { 0x08, -1, "provided courtesy of the" },
    { 0x08, -1, "National Broadcast Company, Inc." },
    { 0x10, 0, "" },
    { 0x08, 50, "\"PlayStation\" and \"PlayStation logo\"" },
    { 0x08, -1, "and the Sony Computer Entertainment" },
    { 0x08, -1, "logo are trademarks of" },
    { 0x08, -1, "Sony Computer Entertainment, Inc." },
    { 0x10, 0, "" },
    { 0x08, -1, "" },
    { 0x80, 30, "" }
};
int main_option = 0;
int player_select_x = 0;
int player_select_y = 0;
int MenuMusic = 0;
short JB_Speech = 0;
short JB_Championship = 0;
short anne_too_long = 0;
int option_no = 1;
int x_offset = 0;
int delay = 0;
int who_banks = 0;
int comp_ans = 1;
int abuse = 1;
int art_ent = 1;
int hist = 1;
int peo_pla = 1;
int sci_nat = 1;
int spo_lei = 1;
int who_banks_new = 0;
int comp_ans_new = 1;
int abuse_new = 1;
int art_ent_new = 1;
int hist_new = 1;
int peo_pla_new = 1;
int sci_nat_new = 1;
int spo_lei_new = 1;
short random_players[7];
short number_of_random_players;
short go_back_password;
short accept_settings;
short password_countdown;
short show_x;
int password_table[9];
int password_pos;
int start_championship_player;
int start_championship_round;
int password_entered;
int previous_state;
short Sound_Clock;
short Character_Sound_Clock;
int curr_round;
int winner;
short human_detected;
short password_mode;
short flashing;
short game_started;
short white_wait;
short random_pod;
int demo_mode;
short demo_count;
short screen_count;
short CR_Index;
int human_ai_decision;
int fill_gap_decision;
int difficulty_decision;
int y_offset;
int ideal_y_offset;
int ideal_x_offset;
int x_pos[10];
int ideal_x_pos[10];
int curr_state;
int next_state;
int fade_now;
int fade_status;
int back_pressed;

/*
================
lets_find_all_the_players

Puts all chosen contestants into newcontestant, in the order in which they were chosen, and returns their
number. The places behind them, up to maximum_players, get the blank contestant.
================
*/
int lets_find_all_the_players(int maximum_players)
{
    int i;
    int number_of_c = 0;
    int temp_order = 0;

    do {
        temp_order++;

        for (i = 0; i < 24; i++) {
            if (contestant_fact[i].order == temp_order) {
                if (contestant_fact[i].player_type == 1) {
                    newcontestant[number_of_c].fact = &contestant_fact[i];
                    newcontestant[number_of_c].index = i;
                    number_of_c++;
                }
                if (contestant_fact[i].player_type == 2) {
                    newcontestant[number_of_c].fact = &contestant_fact[i];
                    newcontestant[number_of_c].index = i;
                    number_of_c++;
                }
            }
        }
    } while (number_of_c < number_of_active_contestants);

    for (i = number_of_c; i < maximum_players; i++) {
        newcontestant[i].fact = &contestant_fact[24];
        newcontestant[i].fact->player_type = 0;
    }

    return number_of_c;
}

/*
================
reset_contestant_choices

Takes all contestants out of the game
================
*/
void reset_contestant_choices(void)
{
    int i;

    number_of_active_contestants = 0;

    for (i = 0; i < 24; i++) {
        contestant_fact[i].player_type = 0;
    }
}

/*
================
draw_left_arrow

Draws the blinking arrow at the left of the chosen option. i is the number of arrows in this picture, as every
call moves the blinking on.
================
*/
void draw_left_arrow(int i)
{
    if (i * 15 < delay && (option_no - 1) * 800 + 1792 - y_offset >= 481) {
        SS_NuRndrRectUV2di(3360, (option_no - 1) * 800 + 1792 - y_offset, 512, 256, 0.5f, 0.0f, 0.75f, 1.0f,
                0x8080807F, toms_material[35]);
    }

    delay++;
    if (i * 30 < delay) {
        delay = 0;
    }
}

/*
================
draw_right_arrow

Draws the blinking arrow at the right of the chosen option, like draw_left_arrow
================
*/
void draw_right_arrow(int i)
{
    if (i * 15 < delay && (option_no - 1) * 800 + 1792 - y_offset >= 481) {
        SS_NuRndrRectUV2di(7520, (option_no - 1) * 800 + 1792 - y_offset, 512, 256, 0.75f, 0.0f, 1.0f, 1.0f,
                0x8080807F, toms_material[35]);
    }

    delay++;
    if (i * 30 < delay) {
        delay = 0;
    }
}

/*
================
check_password

Looks whether the last nine faces that the cursor was on make a password: a start and eight steps to a
neighbour. If it is one of champ_codes, password is its number there. Otherwise password stays as it is.
================
*/
void check_password(void)
{
    int lp;
    int cur;
    int prev;
    int tmp;
    int tmp2;
    int start;
    int check;

    check = 0;
    tmp = password_pos;

    start = password_table[tmp];
    prev = start;
    for (lp = 0; lp < 8; lp++) {
        check *= 4;
        cur = password_table[(tmp + lp + 1) % 9];
        tmp2 = cur - prev;
        switch (tmp2) {
        default:
            return;
        case -1:
            check += 2;
            break;
        case 1:
            check += 3;
            break;
        case -8:
            break;
        case 8:
            check++;
            break;
        }
        prev = cur;
    }

    check *= 32;
    check += start + 1;

    for (lp = 0; lp < 72; lp++) {
        if (check == champ_codes[lp]) {
            password = lp;
            break;
        }
    }
}

/*
================
check_state_change

Fades from one menu to the next. When SS_game_state has changed, it gets its old value back for 24 calls,
while the screen gets dark, and then the new one.
================
*/
void check_state_change(void)
{
    if (fade_now > 0) {
        fade_now--;
    }
    if (curr_state != SS_game_state && SS_game_state >= FE_WHITE && fade_now == 0) {
        fade_now = 40;
        next_state = SS_game_state;
        SS_game_state = curr_state;
    }

    if (fade_now == 40) {
        ideal_alpha = 128;
    }
    if (fade_now == 16) {
        ideal_alpha = 0;
        SS_game_state = next_state;
        curr_state = next_state;
    }

    if (fade_status == 2 && SS_game_state >= FE_BBC) {
        curr_state = SS_game_state;
    }
}

/*
================
FRONTEND_FrontEnd

Runs the menu that SS_game_state names, once for each picture: moves the camera and draws the studio behind
it, answers the buttons, plays the speech, and draws the menu with its title and the row of buttons at the
bottom. It ends with TRANS_TO_GAME_BLACKEN_SCREEN.
================
*/
void FRONTEND_FrontEnd(SS_CAMERA_TYPE *ss_camera)
{
    int i;
    int j;
    int p;
    int temp3;
    int diff;
    int red;
    int gre;
    int blu;
    static int temp;
    static int temp1;
    NUVEC target_pos;
    int new_password;
    int lp;
    int starticonhead;
    int frame;
    int SI_temp;
    char speech[32];
    char temp_name[32];

    // the buttons in paddata_db, which has those just pressed: 0x1000 up, 0x4000 down, 0x8000 left, 0x2000 right,
    // 0x40 accept, 0x10 cancel, 0x20 enter a password, 0x800 start

    NuRandFloat();

    // the studio behind the menus, seen by a camera that sways
    if (SS_game_state == FE_MAIN_MENU || SS_game_state == FE_PLAYER_SELECT || SS_game_state == FE_MULTI_SELECT
            || SS_game_state == FE_BEND_THE_RULES || SS_game_state == FE_HUMAN_OR_AI
            || SS_game_state == FE_FILL_GAPS_OR_NOT || SS_game_state == FE_DISPLAY_PASSWORD
            || SS_game_state == FE_DIFFICULTY) {
        ss_camera->pos.y = 30.0f;
        ss_camera->rot.x = 3840.0f;
        ss_camera->pos.x = NuTrigTable[(SS_clock * 83) & 0xFFFF] * 30.0f;
        ss_camera->pos.z = NuTrigTable[(SS_clock * 64 + 16384) & 0xFFFF] * 10.0f + -60.0f;
        ss_camera->rot.z = NuTrigTable[(SS_clock * 43) & 0xFFFF] * 1024.0f;
        target_pos.x = 0.0f;
        target_pos.y = 0.0f;
        target_pos.z = 0.0f;
        // BUG: x twice, instead of z. Both are 0
        ss_camera->rot.y = NuAtan2D(target_pos.x - ss_camera->pos.x, target_pos.x - ss_camera->pos.z);

        SS_SetWorldCamera(ss_camera);
        LIGHT_DrawStudio();

        SS_NuRndrRect2di(0, 0, 10240, 4096, 0x8080807F, toms_material[12]);
    }

    // the 24 faces, with the one bright whose password was entered
    if (password_entered == 1) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 3; j++) {
                temp = j * 8 + i;

                if (i == player_select_x && j == player_select_y) {
                    SS_NuRndrRect2di(i * 848 + 2368 - x_offset, (j * 25 + 120) * 16, 1024, 512, 0x8080807F,
                            toms_material[28]);
                }

                SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 336, 0x804D2C66,
                        contestant[temp].material);

                if (temp == start_championship_player) {
                    SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 336, 0x80747474,
                            contestant[temp].material);
                }

                SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 736, 368, 0x8080807F,
                        toms_material[27]);

                SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16 - 4, 752, 368, 0x8080807F,
                        toms_material[27]);
            }
        }
    }

    // the 24 faces, with a mark on those who play: 1 is a human player, 2 the computer
    if ((SS_game_state == FE_MULTI_SELECT || SS_game_state == FE_HUMAN_OR_AI || SS_game_state == FE_PLAYER_SELECT)
            && password_entered == 0) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 3; j++) {
                temp = j * 8 + i;

                red = 116;
                gre = 116;
                blu = 116;

                if (i == player_select_x && j == player_select_y) {
                    SS_NuRndrRect2di(i * 848 + 2368 - x_offset, (j * 25 + 120) * 16, 1024, 512, 0x8080807F,
                            toms_material[28]);
                }

                switch (contestant_fact[temp].player_type) {
                case 1:
                    SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x80704926,
                            contestant[temp].material);

                    SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x8080807F,
                            toms_material[29]);
                    break;
                case 2:
                    if (SS_game_state == FE_MULTI_SELECT) {
                        SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x804D2C66,
                                contestant[temp].material);

                        SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x8080807F,
                                toms_material[30]);
                    } else if (fade_now == 0) {
                        SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x804D2C66,
                                contestant[temp].material);

                        SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x8080807F,
                                toms_material[30]);
                    } else {
                        SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x80747474,
                                contestant[temp].material);
                    }

                    break;
                case 0:
                    SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 704, 352, 0x80747474,
                            contestant[temp].material);
                }

                SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16, 736, 368, 0x8080807F,
                        toms_material[27]);

                SS_NuRndrRect2di(i * 848 + 2464 - x_offset, (j * 25 + 123) * 16 - 4, 752, 368, 0x8080807F,
                        toms_material[27]);
            }
        }
    }

    // the faces slide in and out
    if (x_offset < ideal_x_offset) {
        x_offset += 1280;
    }
    if (x_offset > ideal_x_offset) {
        x_offset -= 1280;
    }

    if (password_mode == 1) {
        SS_NuRndrRectUV2di(1248, 960, 7856, 1200, 0.0f, 0.0f, 1.0f, 1.0f, 0x80808080, toms_material[36]);

        FONT_WriteStringFlash("Highlight the character in your", 16, 8800, 1040, 0x8080807F, RIGHT_JUSTIFY);
        FONT_WriteStringFlash("password, and press the", 16, 8800, 1248, 0x8080807F, RIGHT_JUSTIFY);
        FONT_WriteStringFlash("sequence of directions given.", 16, 8800, 1456, 0x8080807F, RIGHT_JUSTIFY);
        temp = player_select_y * 8 + player_select_x;
    }

    // who is under the cursor
    if ((SS_game_state == FE_PLAYER_SELECT || SS_game_state == FE_HUMAN_OR_AI || SS_game_state == FE_MULTI_SELECT)
            && password_mode == 0) {
        temp = player_select_y * 8 + player_select_x;

        SS_NuRndrRect2di(2400, 888, 4480, 256, 0x8080807F, toms_material[16]);
        FONT_WriteStringFlash("Name:", 12, 3312, 936, 0x8080807F, LEFT_JUSTIFY);
        FONT_WriteStringFlash(contestant_fact[temp].name, 12, 4384, 936, 0x8080807F, LEFT_JUSTIFY);

        SS_NuRndrRect2di(2400, 1264, 4480, 256, 0x8080807F, toms_material[16]);
        FONT_WriteStringFlash("Age:", 12, 3312, 1320, 0x8080807F, LEFT_JUSTIFY);
        FONT_WriteNumberFlash(contestant_fact[temp].age, 12, 4384, 1320, 0x8080807F, LEFT_JUSTIFY);

        SS_NuRndrRect2di(2400, 1640, 4480, 256, 0x8080807F, toms_material[16]);
        FONT_WriteStringFlash(contestant_fact[temp].occupation, 12, 3312, 1704, 0x8080807F, LEFT_JUSTIFY);

        SS_NuRndrRectUV2di(7072, 888, 2048, 992, 0.01f, 0.01f, 0.99f, 0.99f, 0x80747474, contestant[temp].material);

        SS_NuRndrRectUV2di(7072, 888, 2048, 1024, 0.0f, 0.0f, 1.0f, 1.0f, 0x8080807F, toms_material[26]);
    }

    // without a button for 3000 pictures, most menus go back to the main menu
    if ((pad0->paddata_db & 0x1000) || (pad0->paddata_db & 0x8000) || (pad0->paddata_db & 0x2000)
            || (pad0->paddata_db & 0x4000) || (pad0->paddata_db & 0x10) || (pad0->paddata_db & 0x80)
            || (pad0->paddata_db & 0x20) || (pad0->paddata_db & 0x40) || (pad0->paddata_db & 0x800)
            || (pad0->paddata_db & 0x100) || (pad0->paddata_db & 8) || (pad0->paddata_db & 2) || (pad0->paddata_db & 4)
            || (pad0->paddata_db & 1)) {
        screen_count = 0;
    }
    if (SS_game_state > FE_MAIN_MENU && SS_game_state != FE_HUMAN_OR_AI) {
        screen_count++;
    }

    switch (SS_game_state) {
    case FE_START:
        FE_fade_speed = 8;

        SS_game_state = FE_LEGAL;

        SS_standard_delay = 66;
        alpha_fade = 128;
        ideal_alpha = 0;
        break;
    case FE_LEGAL:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            SS_game_state = FE_ACTIVISION;
            SS_standard_delay = 20;
        }
        SS_NuRndrRect2di(1024, -192, 8192, 4096, 0x80808080, toms_material[0]);

        if (SS_standard_delay == 34) {
            INIT_Ready_For_Front_End();
            LIGHT_State = LIGHT_STUDIO_GREEN;
        }

        if (SS_standard_delay == 33) {
            ideal_alpha = 128;
        }

        break;
    case FE_ACTIVISION:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            alpha_fade = 0;
            SS_PlayMPEG("MPEG\\PAL\\640_512\\ACTI.PSS");
            SS_game_state = FE_BBC;
            SS_standard_delay = 0;

            temp = toms_material[0]->tid;
            NuMtlDestroy(toms_material[0]);
            NuTexDestroy(temp);
        }

        break;
    case FE_BBC:
        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            SS_PlayMPEG("MPEG\\PAL\\640_512\\BBC.PSS");
            SS_PlayMPEG("MPEG\\PAL\\640_512\\TRAIL_UK.PSS");

            SS_game_state = FE_WHITE;
            SS_standard_delay = 155;
            game_started = 1;
        }

        break;
    case FE_WHITE:
        if (SS_IsChannelReady(0, 4) && MenuMusic == 0) {
            SS_PlaySoundFX("FRONTEND_1", 0);
            MenuMusic = 1;
        }

        if (SS_standard_delay) {
            SS_standard_delay--;
        } else {
            if (alpha_white < 128) {
                alpha_white += 32;
            }

            if (alpha_white >= 128 && white_wait == 30) {
                SS_game_state = FE_MAIN_MENU;

                curr_state = FE_MAIN_MENU;

                anne_too_long = 0;
                Sound_Clock = 900;
                white_wait = 0;
            }

            white_wait++;
        }

        SS_NuRndrRect2di(0, 0, 10240, 4000, ((alpha_white & 0xFF) << 24) | 0x808080, toms_material[1]);
        break;
    case FE_MAIN_MENU:
        {
            int lp;

            if (demo_mode == 0) {
                reset_contestant_choices();
            }

            if ((pad0->paddata_db & 0x1000) || (pad0->paddata_db & 0x8000) || (pad0->paddata_db & 0x2000)
                    || (pad0->paddata_db & 0x4000) || (pad0->paddata_db & 0x10) || (pad0->paddata_db & 0x80)
                    || (pad0->paddata_db & 0x20) || (pad0->paddata_db & 0x40) || (pad0->paddata_db & 0x800)
                    || (pad0->paddata_db & 0x100) || (pad0->paddata_db & 8) || (pad0->paddata_db & 2)
                    || (pad0->paddata_db & 4) || (pad0->paddata_db & 1)) {
                demo_count = 0;
            }
            demo_count++;

            // the demonstration: a game of seven random computer players
            if (demo_count >= 3000) {
                demo_count = 0;
                demo_mode = 1;

                for (i = 0; i < 7; i++) {
                pick_demo_player:
                    temp = (int) (NuRandFloat() * 24.0f);

                    for (p = 0; p < i; p++) {
                        if (temp == newcontestant[p].index) {
                            goto pick_demo_player;
                        }
                    }
                    newcontestant[i].fact = &contestant_fact[temp];
                    newcontestant[i].fact->player_type = 2;
                    newcontestant[i].index = temp;
                }

                difficulty_decision = 0;
                number_of_active_contestants = 7;

                SS_StopChannel(0);
                SS_StopChannel(1);
                SS_StopChannel(2);

                JB_Speech = 0;
                SS_game_state = TRANS_TO_GAME_BLACKEN_SCREEN;
                Sound_Clock = 900;
                MenuMusic = 1;

                number_of_demos_played++;
            }

            JB_Speech = 0;
            JB_Championship = 0;
            anne_said_rules = 0;
            player_select_x = 0;
            player_select_y = 0;
            password_entered = 0;

            if (alpha_white > 0) {
                alpha_white -= 4;
            }
            if (alpha_white == 0) {
                game_started = 0;
            }

            if (SS_IsChannelReady(0, 4) && MenuMusic == 1) {
                SS_PlaySoundFX("FRONTEND_2", 0);
            }

            if (Sound_Clock == 0 && anne_too_long == 0 && fade_now == 0) {
                SS_PlayStream("JB_FE_6", 1);
                anne_too_long = 1;
                Sound_Clock = 1800;
            }

            if (Sound_Clock == 0 && anne_too_long == 1 && fade_now == 0) {
                strcpy(speech, "ANNE_TOOLONG_");
                SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                sprintf(temp_name, "%d", SI_temp);
                strcat(speech, temp_name);
                printf("too long speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                anne_too_long = 2;
            }

            if (anne_too_long == 2 && fade_now == 0) {
                if (SS_IsChannelReady(1, 8)) {
                    SS_PlayStream("JB_FE_6", 1);
                    anne_too_long = 1;
                    Sound_Clock = 1800;
                }
            }

            Sound_Clock = Sound_Clock - 1 >= 0 ? Sound_Clock - 1 : 900;

            order_count = 0;

            if ((pad0->paddata_db & 0x1000) && main_option && fade_now == 0 && game_started == 0) {
                main_option--;
                SS_PlaySoundFX("FRONTEND_7", 2);
            }
            if ((pad0->paddata_db & 0x4000) && main_option != 3 && fade_now == 0 && game_started == 0) {
                main_option++;
                SS_PlaySoundFX("FRONTEND_7", 2);
            }

            if (fade_now == 0 && (pad0->paddata_db & 0x40) && game_started == 0) {
                switch (main_option) {
                case 0:
                    SS_StopChannel(2);
                    SS_PlaySoundFX("BANK_STING_4", 2);
                    game_mode = SINGLE_PLAYER;

                    Sound_Clock = 0;
                    anne_too_long = 0;
                    Character_Sound_Clock = 15;
                    SS_game_state = FE_PLAYER_SELECT;
                    reset_contestant_choices();
                    player_select_x = 0;
                    player_select_y = 0;
                    break;
                case 1:
                    SS_StopChannel(2);
                    SS_PlaySoundFX("BANK_STING_4", 2);
                    game_mode = MULTI_PLAYER;
                    back_pressed = 0;

                    Sound_Clock = 0;
                    Character_Sound_Clock = 15;
                    anne_too_long = 0;
                    SS_game_state = FE_MULTI_SELECT;
                    reset_contestant_choices();
                    player_select_x = 0;
                    player_select_y = 0;
                    break;
                case 2:
                    SS_StopChannel(2);
                    SS_PlaySoundFX("BANK_STING_4", 2);
                    SS_game_state = FE_PLAYER_SELECT;

                    Sound_Clock = 0;
                    Character_Sound_Clock = 15;
                    anne_too_long = 0;
                    game_mode = TOURNAMENT;
                    start_championship_round = 0;
                    for (lp = 0; lp < 9; lp++) {
                        password_table[lp] = -1;
                    }
                    password_entered = 0;
                    password_pos = 0;
                    password_table[password_pos++] = 0;
                    password = -1;
                    break;
                case 3:
                    SS_StopChannel(2);
                    SS_PlaySoundFX("BANK_STING_4", 2);

                    option_no = 1;
                    for (i = 0; i < 10; i++) {
                        if (i < 3) {
                            x_pos[i] = 0;
                            ideal_x_pos[i] = 0;
                            ideal_y_offset = i * 800;
                            y_offset = 0;
                        } else {
                            x_pos[i] = -500;
                            ideal_x_pos[i] = -500;
                        }
                    }

                    anne_too_long = 0;
                    SS_game_state = FE_BEND_THE_RULES;
                    reset_contestant_choices();
                    player_select_x = 0;
                    player_select_y = 0;

                    Sound_Clock = 0;
                    break;
                case 4:
                    SS_PlaySoundFX("BANK_STING_4", 2);
                    SS_game_state = FE_OPTIONS;
                    break;
                }
            }

            if (main_option == 0) {
                SS_NuRndrRect2di(1248, 888, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Single Player", 16, 7520, 960, 0x8020C0BF, RIGHT_JUSTIFY);
            } else {
                SS_NuRndrRect2di(1248, 888, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Single Player", 16, 7520, 960, 0x8080807F, RIGHT_JUSTIFY);
            }

            if (main_option == 1) {
                SS_NuRndrRect2di(1248, 1384, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Multiplayer", 16, 7520, 1456, 0x8020C0BF, RIGHT_JUSTIFY);
            } else {
                SS_NuRndrRect2di(1248, 1384, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Multiplayer", 16, 7520, 1456, 0x8080807F, RIGHT_JUSTIFY);
            }

            if (main_option == 2) {
                SS_NuRndrRect2di(1248, 1880, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Championship", 16, 7520, 1952, 0x8020C0BF, RIGHT_JUSTIFY);
            } else {
                SS_NuRndrRect2di(1248, 1880, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Championship", 16, 7520, 1952, 0x8080807F, RIGHT_JUSTIFY);
            }

            if (main_option == 3) {
                SS_NuRndrRect2di(1248, 2376, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Bend The Rules", 16, 7520, 2448, 0x8020C0BF, RIGHT_JUSTIFY);
            } else {
                SS_NuRndrRect2di(1248, 2376, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Bend The Rules", 16, 7520, 2448, 0x8080807F, RIGHT_JUSTIFY);
            }

            if (game_started == 0) {
                check_state_change();
            }

            break;
        }
    case FE_DIFFICULTY:
        if (screen_count >= 3000) {
            SS_game_state = FE_MAIN_MENU;
            SS_StopChannel(1);
            SS_StopChannel(2);
            Sound_Clock = 180;
            SS_PlaySoundFX("BANK_STING_7", 2);
            screen_count = 0;
        }

        password_entered = 0;

        if (MenuMusic == 1 && fade_now == 0) {
            if (SS_IsChannelReady(0, 4)) {
                SS_PlaySoundFX("FRONTEND_2", 0);
            }
        }

        if (anne_said_rules == 0 && fade_now == 0) {
            SS_StopChannel(1);

            if (start_championship_round <= 0) {
                SS_PlayStream("ANNE_RULES_1", 1);
            }
            if (start_championship_round == 1) {
                SS_PlayStream("ANNE_RULES_2", 1);
            }
            if (start_championship_round == 2) {
                SS_PlayStream("ANNE_RULES_3", 1);
            }
            if (start_championship_round == 3) {
                SS_PlayStream("ANNE_RULES_4", 1);
            }
            anne_said_rules = 1;
        }

        if (anne_said_rules == 1 && fade_now == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                SS_StopChannel(1);
                SS_StopChannel(2);
                if (SI_temp < 51) {
                    SS_PlayStream("ANNE_EXPLAIN_RULES_1", 1);
                    anne_said_rules = 2;
                } else {
                    SS_PlayStream("ANNE_EXPLAIN_RULES_2", 1);
                    anne_said_rules = 2;
                }
            }
        }

        if ((pad0->paddata_db & 0x1000) && difficulty_decision && fade_now == 0) {
            SS_PlaySoundFX("FRONTEND_7", 2);
            difficulty_decision--;
        }
        if ((pad0->paddata_db & 0x4000) && difficulty_decision != 2 && fade_now == 0) {
            SS_PlaySoundFX("FRONTEND_7", 2);
            difficulty_decision++;
        }

        if ((pad0->paddata_db & 0x40) && fade_now == 0) {
            SS_StopChannel(0);
            SS_StopChannel(1);
            SS_StopChannel(2);
            SS_StopChannel(3);
            SS_StopChannel(4);
            SS_StopChannel(5);

            SS_PlaySoundFX("FRONTEND_5", 1);
            SS_PlayStream("STING_MAIN", 2);
            JB_Speech = 0;
            SS_game_state = TRANS_TO_GAME_BLACKEN_SCREEN;
            Sound_Clock = 900;

            number_of_random_players = 0;
            for (i = 0; i < 7; i++) {
                random_players[i] = -1;
            }
        }

        if ((pad0->paddata_db & 0x10) && fade_now == 0) {
            SS_StopChannel(1);
            JB_Speech = 3;
            SS_PlaySoundFX("BANK_STING_7", 2);

            if (previous_state == FE_FILL_GAPS_OR_NOT) {
                number_of_active_contestants -= number_of_random_players;

                for (i = 0; i < 7; i++) {
                    if (random_players[i] != -1) {
                        contestant_fact[random_players[i]].player_type = 0;
                    }
                    random_players[i] = -1;
                }

                number_of_random_players = 0;
                SS_game_state = FE_FILL_GAPS_OR_NOT;
            }

            if (previous_state == FE_PLAYER_SELECT) {
                for (i = 0; i < 7; i++) {
                    newcontestant[i].fact->player_type = 0;
                }

                for (i = 0; i < 9; i++) {
                    password_table[i] = -1;
                }
                SS_game_state = FE_PLAYER_SELECT;
                start_championship_round = 0;
                password = -1;
            }
        }

        if (difficulty_decision == 0) {
            SS_NuRndrRect2di(1248, 1200, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Normal", 16, 7040, 1280, 0x8020C0BF, RIGHT_JUSTIFY);
        } else {
            SS_NuRndrRect2di(1248, 1200, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Normal", 16, 7040, 1280, 0x8080807F, RIGHT_JUSTIFY);
        }

        if (difficulty_decision == 1) {
            SS_NuRndrRect2di(1248, 1600, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Easy", 16, 7040, 1680, 0x8020C0BF, RIGHT_JUSTIFY);
        } else {
            SS_NuRndrRect2di(1248, 1600, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Easy", 16, 7040, 1680, 0x8080807F, RIGHT_JUSTIFY);
        }

        if (difficulty_decision == 2) {
            SS_NuRndrRect2di(1248, 2000, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Junior", 16, 7040, 2080, 0x8020C0BF, RIGHT_JUSTIFY);
        } else {
            SS_NuRndrRect2di(1248, 2000, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Junior", 16, 7040, 2080, 0x8080807F, RIGHT_JUSTIFY);
        }

        check_state_change();
        break;
    case FE_PLAYER_SELECT:
        if (screen_count >= 3000) {
            SS_game_state = FE_MAIN_MENU;
            SS_StopChannel(1);
            SS_StopChannel(2);
            Sound_Clock = 180;
            SS_PlaySoundFX("BANK_STING_7", 2);
            screen_count = 0;
            password_mode = 0;
        }

        ideal_x_offset = 0;
        Character_Sound_Clock = Character_Sound_Clock > 0 ? Character_Sound_Clock - 1 : 0;
        Sound_Clock = Sound_Clock > 0 ? Sound_Clock - 1 : 0;

        anne_said_rules = 0;
        if (game_mode == SINGLE_PLAYER) {
            password_entered = 0;
        }

        if (game_mode == TOURNAMENT) {
            if ((pad0->paddata_db & 0x20) && password_mode == 0 && password_entered != 1 && fade_now == 0) {
                SS_PlaySoundFX("FRONTEND_5", 2);
                password_mode = 1;
                password = -1;
            }

            if (temp1 != temp && password_mode == 1) {
                temp = temp1 = player_select_y * 8 + player_select_x;
                printf("TEMP is %d, TEMP1 is %d\n", temp, temp1);
                password_table[password_pos++] = temp;
                if (password_pos >= 9) {
                    password_pos = 0;
                }
                check_password();

                if (password != -1) {
                    JB_Speech = 2;
                    start_championship_player = password / 3;
                    start_championship_round = password % 3 + 1;

                    password_entered = 1;
                    password_mode = 0;
                }
            }
        }

        if (MenuMusic == 1) {
            if (SS_IsChannelReady(0, 4)) {
                SS_PlaySoundFX("FRONTEND_2", 0);
            }
        }

        if (JB_Speech == 0 && game_mode == SINGLE_PLAYER) {
            temp3 = (int) (NuRandFloat() * 100.0f);
            if (temp3 < 75) {
                SS_PlaySoundFX("JBMENU_1", 1);
            } else {
                SS_PlayStream("ANNE_SINGLE_PLAYER", 1);
            }
            JB_Speech = 1;
        }

        if (JB_Speech == 0 && game_mode == TOURNAMENT) {
            temp3 = (int) (NuRandFloat() * 100.0f);
            if (temp3 < 75) {
                SS_PlaySoundFX("JBMENU_3", 1);
            } else {
                SS_PlayStream("ANNE_CHAMPIONSHIP", 1);
            }
            JB_Speech = 1;
        }

        if (JB_Speech == 1 && fade_now == 0) {
            if (SS_IsChannelReady(1, 8)) {
                Sound_Clock = 1800;
                if (game_mode == SINGLE_PLAYER) {
                    JB_Speech = 3;
                } else {
                    JB_Speech = 2;
                }
            }
        }
        if ((JB_Speech == 3 || JB_Speech == 4) && (Sound_Clock == 0 && anne_too_long == 0)) {
            if (SS_IsChannelReady(1, 8)) {
                JB_Speech = 3;
                SS_PlayStream("JB_FE_7", 1);
                anne_too_long = 1;
                Sound_Clock = 1800;
            }
        }

        if ((JB_Speech == 3 || JB_Speech == 4) && (Sound_Clock == 0 && anne_too_long == 1)) {
            if (SS_IsChannelReady(1, 8)) {
                JB_Speech = 3;
                strcpy(speech, "ANNE_TOOLONG_");
                SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                sprintf(temp_name, "%d", SI_temp);
                strcat(speech, temp_name);
                printf("too long speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                anne_too_long = 2;
            }
        }

        if (anne_too_long == 2) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("JB_FE_7", 1);
                anne_too_long = 1;
                Sound_Clock = 1800;
            }
        }

        if (JB_Speech == 3 && Character_Sound_Clock <= 0 && fade_now == 0 && Sound_Clock > 0
                && (anne_too_long == 0 || anne_too_long == 1)
                && (game_mode == SINGLE_PLAYER || game_mode == TOURNAMENT)) {
            if (SS_IsChannelReady(1, 8)) {
                temp = player_select_y * 8 + player_select_x;
                SS_PlayStream(contestant_fact[temp].character_intro, 1);

                JB_Speech = 4;
            }
        }

        if (password_entered == 0 && fade_now == 0) {
            if ((pad0->paddata_db & 0x1000) && player_select_y && fade_now == 0) {
                if (JB_Speech == 4) {
                    SS_StopChannel(1);
                }
                player_select_y--;
                temp = player_select_y * 8 + player_select_x;
                SS_PlaySoundFX("FRONTEND_11", 2);
                Character_Sound_Clock = 15;
                Sound_Clock = 1800;
                JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
            }
            if ((pad0->paddata_db & 0x4000) && player_select_y != 2 && fade_now == 0) {
                if (JB_Speech == 4) {
                    SS_StopChannel(1);
                }
                player_select_y++;
                temp = player_select_y * 8 + player_select_x;
                SS_PlaySoundFX("FRONTEND_11", 2);
                Character_Sound_Clock = 15;
                JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
                Sound_Clock = 1800;
            }
            if ((pad0->paddata_db & 0x8000) && player_select_x && fade_now == 0) {
                if (JB_Speech == 4) {
                    SS_StopChannel(1);
                }
                player_select_x--;
                temp = player_select_y * 8 + player_select_x;
                SS_PlaySoundFX("FRONTEND_11", 2);
                Character_Sound_Clock = 15;
                JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
                Sound_Clock = 1800;
            }
            if ((pad0->paddata_db & 0x2000) && player_select_x != 7 && fade_now == 0) {
                if (JB_Speech == 4) {
                    SS_StopChannel(1);
                }
                player_select_x++;
                temp = player_select_y * 8 + player_select_x;
                SS_PlaySoundFX("FRONTEND_11", 2);
                Character_Sound_Clock = 15;
                JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
                Sound_Clock = 1800;
            }
            temp = player_select_y * 8 + player_select_x;
        }

        if ((pad0->paddata_db & 0x10) && fade_now == 0) {
            if (password_mode == 1) {
                password_mode = 0;
                SS_game_state = FE_PLAYER_SELECT;
                SS_PlaySoundFX("BANK_STING_7", 2);
            } else if (password_mode == 0 && password != -1) {
                password_mode = 0;
                SS_game_state = FE_PLAYER_SELECT;
                SS_StopChannel(1);
                SS_PlaySoundFX("BANK_STING_7", 2);
                password = -1;
                password_entered = 0;
                start_championship_round = 0;
            } else {
                SS_StopChannel(1);
                SS_PlaySoundFX("BANK_STING_7", 2);

                SS_game_state = FE_MAIN_MENU;
                anne_too_long = 0;
                Sound_Clock = 900;
                password = -1;
            }
        }

        if (fade_now == 0 && (pad0->paddata_db & 0x40) && password_mode == 0) {
            Sound_Clock = 180;
            SS_game_state = FE_DIFFICULTY;
            previous_state = FE_PLAYER_SELECT;

            SS_StopChannel(1);
            SS_StopChannel(2);
            SS_PlaySoundFX("FRONTEND_5", 2);

            random_pod = (int) (NuRandFloat() * 6.0f);

            newcontestant[random_pod].fact = &contestant_fact[temp];
            newcontestant[random_pod].index = temp;
            newcontestant[random_pod].fact->player_type = 1;

            for (i = 0; i < 7; i++) {
                if (i != random_pod) {
                pick_opponent:
                    temp = (int) (NuRandFloat() * 24.0f);

                    for (p = 0; p < i; p++) {
                        if (temp == newcontestant[p].index) {
                            goto pick_opponent;
                        }
                    }
                    if (temp == newcontestant[random_pod].index) {
                        goto pick_opponent;
                    }

                    newcontestant[i].fact = &contestant_fact[temp];
                    newcontestant[i].fact->player_type = 2;
                    newcontestant[i].index = temp;
                }
            }

            number_of_active_contestants = 7;

            newcontestant[random_pod].fact->player_type = 1;
        }

        check_state_change();
        break;
    case FE_TOURNAMENT:
        break;
    case FE_MULTI_SELECT:
        if (screen_count >= 3000) {
            SS_StopChannel(1);
            SS_PlaySoundFX("BANK_STING_7", 2);
            SS_game_state = FE_MAIN_MENU;
            anne_too_long = 0;
            Sound_Clock = 900;
            Character_Sound_Clock = 15;
            back_pressed = 100;
            screen_count = 0;
        }

        anne_multi_player_comment = 0;
        Sound_Clock = Sound_Clock > 0 ? Sound_Clock - 1 : 0;
        Character_Sound_Clock = Character_Sound_Clock > 0 ? Character_Sound_Clock - 1 : 0;

        if (MenuMusic == 1) {
            if (SS_IsChannelReady(0, 4)) {
                SS_PlaySoundFX("FRONTEND_2", 0);
            }
        }

        if (JB_Speech == 0) {
            temp3 = (int) (NuRandFloat() * 100.0f);
            if (temp3 < 75) {
                SS_PlaySoundFX("JBMENU_2", 1);
            } else {
                SS_PlayStream("ANNE_MULTIPLAYER", 1);
            }
            JB_Speech = 1;
        }

        if (JB_Speech == 1 && fade_now == 0) {
            if (SS_IsChannelReady(1, 8)) {
                JB_Speech = 2;
            }
        }
        if (JB_Speech == 2 && fade_now == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("JB_FE_8", 1);
                JB_Speech = 3;
                Sound_Clock = 1800;
            }
        }

        if ((JB_Speech == 3 || JB_Speech == 4) && (Sound_Clock == 0 && anne_too_long == 0)) {
            if (SS_IsChannelReady(1, 8)) {
                JB_Speech = 3;
                SS_PlayStream("JB_FE_8", 1);
                anne_too_long = 1;

                Sound_Clock = 1800;
            }
        }

        if ((JB_Speech == 3 || JB_Speech == 4) && (Sound_Clock == 0 && anne_too_long == 1)) {
            if (SS_IsChannelReady(1, 8)) {
                JB_Speech = 3;
                strcpy(speech, "ANNE_TOOLONG_");
                SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                sprintf(temp_name, "%d", SI_temp);
                strcat(speech, temp_name);
                printf("too long speech = %s\n", speech);
                SS_PlayStream(speech, 1);
                anne_too_long = 2;
            }
        }

        if (anne_too_long == 2) {
            if (SS_IsChannelReady(1, 8)) {
                SS_PlayStream("JB_FE_8", 1);
                anne_too_long = 1;
                Sound_Clock = 1800;
            }
        }

        if (JB_Speech == 3 && Character_Sound_Clock <= 0 && fade_now == 0 && anne_too_long < 2 && Sound_Clock > 0) {
            if (SS_IsChannelReady(1, 8)) {
                temp = player_select_y * 8 + player_select_x;
                SS_PlayStream(contestant_fact[temp].character_intro, 1);

                JB_Speech = 4;
            }
        }

        ideal_x_offset = 0;

        if (0) {
            // nothing under this test in the release
        }

        if ((pad0->paddata_db & 0x1000) && player_select_y && fade_now == 0) {
            if (JB_Speech == 4) {
                SS_StopChannel(1);
            }
            player_select_y--;
            SS_PlaySoundFX("FRONTEND_11", 2);
            Character_Sound_Clock = 15;
            JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
            Sound_Clock = 1800;
        }
        if ((pad0->paddata_db & 0x4000) && player_select_y != 2 && fade_now == 0) {
            if (JB_Speech == 4) {
                SS_StopChannel(1);
            }
            player_select_y++;
            SS_PlaySoundFX("FRONTEND_11", 2);
            Character_Sound_Clock = 15;
            JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
            Sound_Clock = 1800;
        }

        if ((pad0->paddata_db & 0x8000) && player_select_x && fade_now == 0) {
            if (JB_Speech == 4) {
                SS_StopChannel(1);
            }
            player_select_x--;
            SS_PlaySoundFX("FRONTEND_11", 2);
            Character_Sound_Clock = 15;
            JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
            Sound_Clock = 1800;
        }
        if ((pad0->paddata_db & 0x2000) && player_select_x != 7 && fade_now == 0) {
            if (JB_Speech == 4) {
                SS_StopChannel(1);
            }
            player_select_x++;
            SS_PlaySoundFX("FRONTEND_11", 2);
            Character_Sound_Clock = 15;
            JB_Speech = JB_Speech != 4 ? JB_Speech : 3;
            Sound_Clock = 1800;
        }

        if ((pad0->paddata_db & 0x10) && fade_now == 0) {
            SS_StopChannel(1);
            SS_PlaySoundFX("BANK_STING_7", 2);

            SS_game_state = FE_MAIN_MENU;
            anne_too_long = 0;
            Sound_Clock = 900;
            Character_Sound_Clock = 15;
            back_pressed = 100;
        }

        if ((pad0->paddata_db & 0x40) && number_of_active_contestants != 7 && fade_now == 0) {
            back_pressed = 0;
            SS_PlaySoundFX("FRONTEND_5", 2);
            human_ai_decision = 0;
            SS_game_state = FE_HUMAN_OR_AI;
        }

        for (i = 0; i < 24; i++) {
            if (contestant_fact[i].player_type == 1) {
                human_detected = 1;
            } else {
                human_detected = 0;
            }
            if (human_detected == 1) {
                break;
            }
        }
        if ((pad0->paddata_db & 0x800) && number_of_active_contestants >= 2 && fade_now == 0) {
            number_of_active_contestants = lets_find_all_the_players(7);

            if (human_detected == 1) {
                back_pressed = 100;
                SS_PlaySoundFX("FRONTEND_5", 2);
                SS_game_state = FE_FILL_GAPS_OR_NOT;
                fill_gap_decision = 0;
                human_detected = 0;
                SS_StopChannel(1);

                for (i = 0; i < 7; i++) {
                    random_players[i] = -1;
                }
            }
        }
        temp = player_select_y * 8 + player_select_x;

        if (number_of_active_contestants == 7) {
            if ((pad0->paddata_db & 0x40) && contestant_fact[temp].player_type && fade_now == 0 && back_pressed == 0) {
                human_ai_decision = 0;
                SS_PlaySoundFX("FRONTEND_5", 2);
                SS_game_state = FE_HUMAN_OR_AI;
            }

            if (contestant_fact[temp].player_type) {
                show_x = 1;
            }

            if (contestant_fact[temp].player_type == 0) {
                show_x = 0;
            }
        }

        if (number_of_active_contestants != 7) {
            show_x = 1;
        }
        if (fade_now == 16) {
            fade_now = 0;
        }
        if (back_pressed) {
            check_state_change();
            back_pressed--;
        }

        break;
    case FE_BEND_THE_RULES:
        {
            int alpha[8];

            if (screen_count >= 3000) {
                SS_game_state = FE_MAIN_MENU;
                SS_StopChannel(1);
                SS_StopChannel(2);
                Sound_Clock = 180;
                SS_PlaySoundFX("BANK_STING_7", 2);
                screen_count = 0;
            }

            Sound_Clock = MAX(0, Sound_Clock - 1);

            if (MenuMusic == 1) {
                if (SS_IsChannelReady(0, 4)) {
                    SS_PlaySoundFX("FRONTEND_2", 0);
                }
            }

            if (JB_Speech == 0) {
                temp3 = (int) (NuRandFloat() * 100.0f);
                if (temp3 < 75) {
                    SS_PlaySoundFX("JBMENU_4", 1);
                } else {
                    SS_PlayStream("ANNE_BEND_THE_RULES", 1);
                }
                JB_Speech = 1;
            }

            if (JB_Speech == 1 && fade_now == 0 && Sound_Clock == 0 && anne_too_long == 0) {
                if (SS_IsChannelReady(1, 8)) {
                    SS_PlayStream("JB_FE_1", 1);
                    JB_Speech = 2;
                    anne_too_long = 1;
                    Sound_Clock = 450;
                }
            }

            if (anne_too_long == 1 && Sound_Clock == 0) {
                if (SS_IsChannelReady(1, 8)) {
                    strcpy(speech, "ANNE_TOOLONG_");
                    SI_temp = (int) (NuRandFloat() * 9.0f) + 1;
                    sprintf(temp_name, "%d", SI_temp);
                    strcat(speech, temp_name);
                    printf("too long speech = %s\n", speech);
                    SS_PlayStream(speech, 1);
                    anne_too_long = 2;
                }
            }

            if (anne_too_long == 2) {
                if (SS_IsChannelReady(1, 8)) {
                    SS_PlayStream("JB_FE_1", 1);

                    anne_too_long = 1;
                    Sound_Clock = 750;
                }
            }

            if ((pad0->paddata_db & 0x4000) && option_no != 8 && fade_now == 0) {
                option_no++;
                SS_PlaySoundFX("FRONTEND_8", 2);
                Sound_Clock = 450;
            }

            if ((pad0->paddata_db & 0x1000) && option_no != 1 && fade_now == 0) {
                option_no--;
                SS_PlaySoundFX("FRONTEND_8", 2);
                Sound_Clock = 450;
            }

            if ((pad0->paddata_db & 0x40) && fade_now == 0) {
                SS_StopChannel(1);
                SS_PlaySoundFX("FRONTEND_5", 2);
                SS_game_state = FE_MAIN_MENU;
                anne_too_long = 0;
                Sound_Clock = 900;
                accept_settings = 1;
            }

            if ((pad0->paddata_db & 0x10) && fade_now == 0) {
                SS_StopChannel(1);
                SS_PlaySoundFX("BANK_STING_7", 2);
                SS_game_state = FE_MAIN_MENU;
                anne_too_long = 0;
                Sound_Clock = 900;
                accept_settings = 0;
            }

            if (accept_settings == 1 && fade_now == 20) {
                who_banks_new = who_banks;
                comp_ans_new = comp_ans;
                abuse_new = abuse;
                art_ent_new = art_ent;
                hist_new = hist;
                peo_pla_new = peo_pla;
                sci_nat_new = sci_nat;
                spo_lei_new = spo_lei;
                accept_settings = -1;
            }

            if (accept_settings == 0 && fade_now == 20) {
                who_banks = who_banks_new;
                comp_ans = comp_ans_new;
                abuse = abuse_new;
                art_ent = art_ent_new;
                hist = hist_new;
                peo_pla = peo_pla_new;
                sci_nat = sci_nat_new;
                spo_lei = spo_lei_new;
                accept_settings = -1;
            }

            for (i = 0; i < 8; i++) {
                alpha[i] = 128;
                alpha[option_no - 1] = 80;
            }

            if (option_no == 1) {
                if ((pad0->paddata_db & 0x8000) && who_banks && fade_now == 0) {
                    who_banks--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && who_banks != 1 && fade_now == 0) {
                    who_banks++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 2) {
                if ((pad0->paddata_db & 0x8000) && art_ent && fade_now == 0) {
                    art_ent--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && art_ent != 2 && fade_now == 0) {
                    art_ent++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 3) {
                if ((pad0->paddata_db & 0x8000) && hist && fade_now == 0) {
                    hist--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && hist != 2 && fade_now == 0) {
                    hist++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 4) {
                if ((pad0->paddata_db & 0x8000) && peo_pla && fade_now == 0) {
                    peo_pla--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && peo_pla != 2 && fade_now == 0) {
                    peo_pla++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 5) {
                if ((pad0->paddata_db & 0x8000) && sci_nat && fade_now == 0) {
                    sci_nat--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && sci_nat != 2 && fade_now == 0) {
                    sci_nat++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 6) {
                if ((pad0->paddata_db & 0x8000) && spo_lei && fade_now == 0) {
                    spo_lei--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && spo_lei != 2 && fade_now == 0) {
                    spo_lei++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 7) {
                if ((pad0->paddata_db & 0x8000) && comp_ans && fade_now == 0) {
                    comp_ans--;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
                if ((pad0->paddata_db & 0x2000) && comp_ans != 1 && fade_now == 0) {
                    comp_ans++;
                    SS_PlaySoundFX("FRONTEND_9", 2);
                }
            }
            if (option_no == 8) {
                if ((pad0->paddata_db & 0x8000) && abuse != 1 && fade_now == 0) {
                    abuse--;
                    SS_PlaySoundFX("FRONTEND_9", 1);
                }
                if ((pad0->paddata_db & 0x2000) && abuse != 2 && fade_now == 0) {
                    abuse++;
                    SS_PlaySoundFX("FRONTEND_9", 1);
                }
            }

            ideal_y_offset = (option_no - 1) * 800;

            y_offset = (y_offset * 12 + ideal_y_offset) / 13;

            for (i = 1; i < 9; i++) {
                diff = abs(y_offset - (i - 1) * 800);
                if (diff >= 801) {
                    diff -= 800;
                } else {
                    diff = 0;
                }
                x_pos[i] = (int) (0.0 - diff * 10.0 / 16.0);
            }

            SS_NuRndrRect2di((x_pos[1] + 78) * 16, 1600 - y_offset, 7392, 1024, ((alpha[0] & 0xFF) << 24) | 0x80807F,
                    toms_material[36]);

            if (option_no == 1) {
                FONT_WriteStringFlash("Who Banks", 16, (x_pos[1] + 355) * 16, 1696 - y_offset, 0x8020C0BF, CENTRE);
            } else {
                FONT_WriteStringFlash("Who Banks", 16, (x_pos[1] + 355) * 16, 1696 - y_offset, 0x8080807F, CENTRE);
            }
            if (who_banks == 0) {
                FONT_WriteStringFlash("The relevant player", 16, (x_pos[1] + 355) * 16, 1968 - y_offset, 0x8080807F,
                        CENTRE);

                if (option_no == 1) {
                    draw_right_arrow(1);
                }
            }
            if (who_banks == 1) {
                FONT_WriteStringFlash("Always human player", 16, (x_pos[1] + 355) * 16, 1968 - y_offset, 0x8080807F,
                        CENTRE);

                if (option_no == 1) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[2] + 78) * 16, 2400 - y_offset, 7392, 1024, ((alpha[1] & 0xFF) << 24) | 0x80807F,
                    toms_material[36]);

            if (option_no == 2) {
                FONT_WriteStringFlash("Arts & Entertainment", 16, (x_pos[2] + 355) * 16, 2496 - y_offset, 0x8020C0BF,
                        CENTRE);
            } else {
                FONT_WriteStringFlash("Arts & Entertainment", 16, (x_pos[2] + 355) * 16, 2496 - y_offset, 0x8080807F,
                        CENTRE);
            }
            if (art_ent == 0) {
                FONT_WriteStringFlash("Less", 16, (x_pos[2] + 355) * 16, 2768 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 2) {
                    draw_right_arrow(1);
                }
            }
            if (art_ent == 1) {
                FONT_WriteStringFlash("Normal", 16, (x_pos[2] + 355) * 16, 2768 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 2) {
                    draw_left_arrow(2);
                    draw_right_arrow(2);
                }
            }
            if (art_ent == 2) {
                FONT_WriteStringFlash("More", 16, (x_pos[2] + 355) * 16, 2768 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 2) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[3] + 78) * 16, 3200 - y_offset, 7392, 1024, ((alpha[2] & 0xFF) << 24) | 0x808080,
                    toms_material[36]);

            if (option_no == 3) {
                FONT_WriteStringFlash("History & Literature", 16, (x_pos[3] + 355) * 16, 3296 - y_offset, 0x8020C0BF,
                        CENTRE);
            } else {
                FONT_WriteStringFlash("History & Literature", 16, (x_pos[3] + 355) * 16, 3296 - y_offset, 0x8080807F,
                        CENTRE);
            }
            if (hist == 0) {
                FONT_WriteStringFlash("Less", 16, (x_pos[3] + 355) * 16, 3568 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 3) {
                    draw_right_arrow(1);
                }
            }
            if (hist == 1) {
                FONT_WriteStringFlash("Normal", 16, (x_pos[3] + 355) * 16, 3568 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 3) {
                    draw_left_arrow(2);
                    draw_right_arrow(2);
                }
            }
            if (hist == 2) {
                FONT_WriteStringFlash("More", 16, (x_pos[3] + 355) * 16, 3568 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 3) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[4] + 78) * 16, 4000 - y_offset, 7392, 1024, ((alpha[3] & 0xFF) << 24) | 0x808080,
                    toms_material[36]);

            if (option_no == 4) {
                FONT_WriteStringFlash("People & Places", 16, (x_pos[4] + 355) * 16, 4096 - y_offset, 0x8020C0BF,
                        CENTRE);
            } else {
                FONT_WriteStringFlash("People & Places", 16, (x_pos[4] + 355) * 16, 4096 - y_offset, 0x8080807F,
                        CENTRE);
            }

            if (peo_pla == 0) {
                FONT_WriteStringFlash("Less", 16, (x_pos[4] + 355) * 16, 4368 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 4) {
                    draw_right_arrow(1);
                }
            }
            if (peo_pla == 1) {
                FONT_WriteStringFlash("Normal", 16, (x_pos[4] + 355) * 16, 4368 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 4) {
                    draw_left_arrow(2);
                    draw_right_arrow(2);
                }
            }
            if (peo_pla == 2) {
                FONT_WriteStringFlash("More", 16, (x_pos[4] + 355) * 16, 4368 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 4) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[5] + 78) * 16, 4800 - y_offset, 7392, 1024, ((alpha[4] & 0xFF) << 24) | 0x808080,
                    toms_material[36]);

            if (option_no == 5) {
                FONT_WriteStringFlash("Science & Nature", 16, (x_pos[5] + 355) * 16, 4864 - y_offset, 0x8020C0BF,
                        CENTRE);
            } else {
                FONT_WriteStringFlash("Science & Nature", 16, (x_pos[5] + 355) * 16, 4864 - y_offset, 0x8080807F,
                        CENTRE);
            }
            if (sci_nat == 0) {
                FONT_WriteStringFlash("Less", 16, (x_pos[5] + 355) * 16, 5168 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 5) {
                    draw_right_arrow(1);
                }
            }
            if (sci_nat == 1) {
                FONT_WriteStringFlash("Normal", 16, (x_pos[5] + 355) * 16, 5168 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 5) {
                    draw_left_arrow(2);
                    draw_right_arrow(2);
                }
            }
            if (sci_nat == 2) {
                FONT_WriteStringFlash("More", 16, (x_pos[5] + 355) * 16, 5168 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 5) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[6] + 78) * 16, 5600 - y_offset, 7392, 1024, ((alpha[5] & 0xFF) << 24) | 0x808080,
                    toms_material[36]);

            if (option_no == 6) {
                FONT_WriteStringFlash("Sport & Leisure", 16, (x_pos[6] + 355) * 16, 5696 - y_offset, 0x8020C0BF,
                        CENTRE);
            } else {
                FONT_WriteStringFlash("Sport & Leisure", 16, (x_pos[6] + 355) * 16, 5696 - y_offset, 0x8080807F,
                        CENTRE);
            }
            if (spo_lei == 0) {
                FONT_WriteStringFlash("Less", 16, (x_pos[6] + 355) * 16, 5968 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 6) {
                    draw_right_arrow(1);
                }
            }
            if (spo_lei == 1) {
                FONT_WriteStringFlash("Normal", 16, (x_pos[6] + 355) * 16, 5968 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 6) {
                    draw_left_arrow(2);
                    draw_right_arrow(2);
                }
            }
            if (spo_lei == 2) {
                FONT_WriteStringFlash("More", 16, (x_pos[6] + 355) * 16, 5968 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 6) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[7] + 78) * 16, 6400 - y_offset, 7392, 1024, ((alpha[6] & 0xFF) << 24) | 0x80807F,
                    toms_material[36]);

            if (option_no == 7) {
                FONT_WriteStringFlash("Computer Answers", 16, (x_pos[7] + 355) * 16, 6496 - y_offset, 0x8020C0BF,
                        CENTRE);
            } else {
                FONT_WriteStringFlash("Computer Answers", 16, (x_pos[7] + 355) * 16, 6496 - y_offset, 0x8080807F,
                        CENTRE);
            }
            if (comp_ans == 0) {
                FONT_WriteStringFlash("Shown", 16, (x_pos[7] + 355) * 16, 6768 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 7) {
                    draw_right_arrow(1);
                }
            }
            if (comp_ans == 1) {
                FONT_WriteStringFlash("Not Shown", 16, (x_pos[7] + 355) * 16, 6768 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 7) {
                    draw_left_arrow(1);
                }
            }

            SS_NuRndrRect2di((x_pos[8] + 78) * 16, 7200 - y_offset, 7392, 1024, ((alpha[7] & 0xFF) << 24) | 0x80807F,
                    toms_material[36]);

            if (option_no == 8) {
                FONT_WriteStringFlash("Voting Abuse", 16, (x_pos[8] + 355) * 16, 7296 - y_offset, 0x8020C0BF, CENTRE);
            } else {
                FONT_WriteStringFlash("Voting Abuse", 16, (x_pos[8] + 355) * 16, 7296 - y_offset, 0x8080807F, CENTRE);
            }
            if (abuse == 1) {
                FONT_WriteStringFlash("Normal", 16, (x_pos[8] + 355) * 16, 7568 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 8) {
                    draw_right_arrow(1);
                }
            }
            if (abuse == 2) {
                FONT_WriteStringFlash("More", 16, (x_pos[8] + 355) * 16, 7568 - y_offset, 0x8080807F, CENTRE);

                if (option_no == 8) {
                    draw_left_arrow(1);
                }
            }

            check_state_change();
            break;
        }
    case FE_HUMAN_OR_AI:
        Character_Sound_Clock = Character_Sound_Clock > 0 ? Character_Sound_Clock - 1 : 0;

        if (JB_Speech < 3) {
            SS_StopChannel(1);
            JB_Speech = 3;
        }

        if (SS_IsChannelReady(0, 4) && MenuMusic == 1) {
            SS_PlaySoundFX("FRONTEND_2", 0);
        }

        if (anne_multi_player_comment == 0) {
            if (SS_IsChannelReady(1, 8)) {
                SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                if (SI_temp < 51) {
                    SI_temp = (int) (NuRandFloat() * 100.0f) + 1;
                    if (SI_temp < 51) {
                        SS_PlayStream("ANNE_INTERESTING_CHOICE", 1);
                    } else {
                        SS_PlayStream("ANNE_NOT_MY_CHOICE", 1);
                    }
                }
                anne_multi_player_comment = 1;
            }
        }

        if (JB_Speech < 4 && Character_Sound_Clock <= 0 && fade_now == 0 && anne_multi_player_comment == 1) {
            if (SS_IsChannelReady(1, 8)) {
                temp = player_select_y * 8 + player_select_x;
                SS_PlayStream(contestant_fact[temp].character_intro, 1);

                JB_Speech = 4;
            }
        }

        ideal_x_offset = 11200;

        if ((pad0->paddata_db & 0x1000) && human_ai_decision && fade_now == 0) {
            SS_PlaySoundFX("FRONTEND_7", 2);
            human_ai_decision--;
        }
        if ((pad0->paddata_db & 0x4000) && human_ai_decision != 2 && fade_now == 0) {
            SS_PlaySoundFX("FRONTEND_7", 2);
            human_ai_decision++;
        }

        if ((pad0->paddata_db & 0x10) && fade_now == 0) {
            SS_StopChannel(1);
            Sound_Clock = 180;
            SS_PlaySoundFX("BANK_STING_7", 2);

            SS_game_state = FE_MULTI_SELECT;
        }

        if ((pad0->paddata_db & 0x40) && fade_now == 0) {
            SS_StopChannel(1);
            Sound_Clock = 180;

            temp = player_select_y * 8 + player_select_x;

            if (human_ai_decision == 2) {
                if (contestant_fact[temp].player_type) {
                    number_of_active_contestants--;
                    contestant_fact[temp].player_type = 0;
                    SS_game_state = FE_MULTI_SELECT;
                    SS_PlaySoundFX("FRONTEND_5", 2);
                } else {
                    SS_PlaySoundFX("ANNE_09", 2);
                }
            }

            if (human_ai_decision == 0) {
                if (contestant_fact[temp].player_type == 0) {
                    number_of_active_contestants++;
                }
                order_count++;
                contestant_fact[temp].player_type = 1;
                contestant_fact[temp].order = order_count;
                SS_game_state = FE_MULTI_SELECT;

                SS_PlaySoundFX("FRONTEND_5", 2);
            }
            if (human_ai_decision == 1) {
                if (contestant_fact[temp].player_type == 0) {
                    number_of_active_contestants++;
                }
                order_count++;
                contestant_fact[temp].player_type = 2;
                contestant_fact[temp].order = order_count;
                SS_game_state = FE_MULTI_SELECT;

                SS_PlaySoundFX("FRONTEND_5", 2);
            }
        }

        temp = player_select_y * 8 + player_select_x;

        if (human_ai_decision == 0) {
            SS_NuRndrRect2di(1248, 2000, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Human Player", 16, 4640, 2080, 0x8020C0BF, LEFT_JUSTIFY);
        } else {
            SS_NuRndrRect2di(1248, 2000, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Human Player", 16, 4640, 2080, 0x8080807F, LEFT_JUSTIFY);
        }

        if (human_ai_decision == 1) {
            SS_NuRndrRect2di(1248, 2400, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Computer Controlled", 16, 4640, 2480, 0x8020C0BF, LEFT_JUSTIFY);
        } else {
            SS_NuRndrRect2di(1248, 2400, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Computer Controlled", 16, 4640, 2480, 0x8080807F, LEFT_JUSTIFY);
        }

        if (human_ai_decision == 2) {
            SS_NuRndrRect2di(1248, 2800, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Remove", 16, 4640, 2880, 0x8020C0BF, LEFT_JUSTIFY);
        } else {
            SS_NuRndrRect2di(1248, 2800, 6912, 512, 0x8080807F, toms_material[14]);

            FONT_WriteStringFlash("Remove", 16, 4640, 2880, 0x8080807F, LEFT_JUSTIFY);
        }

        break;
    case FE_FILL_GAPS_OR_NOT:
        {
            int second_line;
            int first_line;

            if (screen_count >= 3000) {
                SS_game_state = FE_MAIN_MENU;
                SS_StopChannel(1);
                SS_StopChannel(2);
                Sound_Clock = 180;
                SS_PlaySoundFX("BANK_STING_7", 2);
                screen_count = 0;
            }

            if ((pad0->paddata_db & 0x1000) && fill_gap_decision && number_of_active_contestants != 7
                    && fade_now == 0) {
                SS_PlaySoundFX("FRONTEND_7", 2);
                fill_gap_decision--;
            }
            if ((pad0->paddata_db & 0x4000) && fill_gap_decision != 1 && number_of_active_contestants != 7
                    && fade_now == 0) {
                SS_PlaySoundFX("FRONTEND_7", 2);
                fill_gap_decision++;
            }

            if ((pad0->paddata_db & 0x10) && fade_now == 0) {
                SS_PlaySoundFX("BANK_STING_7", 2);

                SS_game_state = FE_MULTI_SELECT;
            }

            if ((pad0->paddata_db & 0x40) && fade_now == 0) {
                SS_StopChannel(1);
                SS_StopChannel(2);
                Sound_Clock = 120;
                SS_PlaySoundFX("FRONTEND_5", 2);
                SS_game_state = FE_DIFFICULTY;
                previous_state = FE_FILL_GAPS_OR_NOT;

                for (i = number_of_active_contestants; i < 7; i++) {
                pick_filler:
                    temp = (int) (NuRandFloat() * 24.0f);

                    for (p = 0; p < i; p++) {
                        if (temp == newcontestant[p].index) {
                            goto pick_filler;
                        }
                    }
                    newcontestant[i].fact = &contestant_fact[temp];

                    if (fill_gap_decision == 1) {
                        newcontestant[i].fact->player_type = 0;
                        order_count++;
                        newcontestant[i].fact->order = order_count;
                    }
                    if (fill_gap_decision == 0) {
                        newcontestant[i].fact->player_type = 2;
                        order_count++;
                        newcontestant[i].fact->order = order_count;
                        random_players[i] = temp;
                        number_of_random_players++;
                    }

                    newcontestant[i].index = temp;
                }

                SS_ReInitSound();

                if (fill_gap_decision == 0) {
                    number_of_active_contestants = 7;
                }
            }

            if (number_of_active_contestants >= 5) {
                second_line = number_of_active_contestants;
                first_line = 4;
            } else {
                second_line = 0;
                first_line = number_of_active_contestants;
            }

            for (i = 0; i < first_line; i++) {
                if (random_players[i] == -1) {
                    switch (newcontestant[i].fact->player_type) {
                    case 1:
                        SS_NuRndrRect2di(7264 - i * 1056, 1520, 896, 416, 0x80704926,
                                contestant[newcontestant[i].index].material);

                        SS_NuRndrRect2di(7264 - i * 1056, 1520, 896, 432, 0x8080807F, toms_material[27]);
                        break;
                    case 2:
                        SS_NuRndrRect2di(7264 - i * 1056, 1520, 896, 416, 0x804D2C66,
                                contestant[newcontestant[i].index].material);

                        SS_NuRndrRect2di(7264 - i * 1056, 1520, 896, 432, 0x8080807F, toms_material[27]);
                        break;
                    }
                }
            }

            for (i = 4; i < second_line; i++) {
                if (random_players[i] == -1) {
                    switch (newcontestant[i].fact->player_type) {
                    case 1:
                        SS_NuRndrRect2di(7264 - (i - 4) * 1056, 1040, 896, 416, 0x80704926,
                                contestant[newcontestant[i].index].material);

                        SS_NuRndrRect2di(7264 - (i - 4) * 1056, 1040, 896, 432, 0x8080807F, toms_material[27]);
                        break;
                    case 2:
                        SS_NuRndrRect2di(7264 - (i - 4) * 1056, 1040, 896, 416, 0x804D2C66,
                                contestant[newcontestant[i].index].material);

                        SS_NuRndrRect2di(7264 - (i - 4) * 1056, 1040, 896, 432, 0x8080807F, toms_material[27]);
                        break;
                    }
                }
            }

            if (number_of_active_contestants != 7 && number_of_active_contestants != 1) {
                if (fill_gap_decision == 0) {
                    SS_NuRndrRect2di(1248, 2240, 6912, 512, 0x8080807F, toms_material[14]);

                    FONT_WriteStringFlash("Full game with 7 players", 16, 3952, 2320, 0x8020C0BF, LEFT_JUSTIFY);
                } else {
                    SS_NuRndrRect2di(1248, 2240, 6912, 512, 0x8080807F, toms_material[14]);

                    FONT_WriteStringFlash("Full game with 7 players", 16, 3952, 2320, 0x8080807F, LEFT_JUSTIFY);
                }

                if (fill_gap_decision == 1) {
                    SS_NuRndrRect2di(1248, 2640, 6912, 512, 0x8080807F, toms_material[14]);

                    FONT_WriteStringFlash("Start at Round", 16, 2880, 2720, 0x8020C0BF, LEFT_JUSTIFY);

                    FONT_WriteNumberFlash(8 - number_of_active_contestants, 16, 5248, 2720, 0x8020C0BF, LEFT_JUSTIFY);

                    FONT_WriteStringNumberFlash("with ", number_of_active_contestants, 16, 5552, 2720, 0x8020C0BF,
                            LEFT_JUSTIFY);

                    FONT_WriteStringFlash(" players", 16, 6528, 2720, 0x8020C0BF, LEFT_JUSTIFY);
                } else {
                    SS_NuRndrRect2di(1248, 2640, 6912, 512, 0x8080807F, toms_material[14]);

                    FONT_WriteStringFlash("Start at Round", 16, 2880, 2720, 0x8080807F, LEFT_JUSTIFY);

                    FONT_WriteNumberFlash(8 - number_of_active_contestants, 16, 5248, 2720, 0x8080807F, LEFT_JUSTIFY);

                    FONT_WriteStringNumberFlash("with ", number_of_active_contestants, 16, 5552, 2720, 0x8080807F,
                            LEFT_JUSTIFY);

                    FONT_WriteStringFlash(" players", 16, 6528, 2720, 0x8080807F, LEFT_JUSTIFY);
                }
            }

            if (number_of_active_contestants == 7 && number_of_random_players == 0) {
                SS_NuRndrRect2di(1248, 2240, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Full game with 7 players", 16, 3952, 2320, 0x80494848, LEFT_JUSTIFY);

                SS_NuRndrRect2di(1248, 2640, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Start at Round", 16, 2880, 2720, 0x8020C0BF, LEFT_JUSTIFY);

                FONT_WriteNumberFlash(8 - number_of_active_contestants, 16, 5248, 2720, 0x8020C0BF, LEFT_JUSTIFY);

                FONT_WriteStringNumberFlash("with ", number_of_active_contestants, 16, 5552, 2720, 0x8020C0BF,
                        LEFT_JUSTIFY);

                FONT_WriteStringFlash(" players", 16, 6528, 2720, 0x8020C0BF, LEFT_JUSTIFY);

                fill_gap_decision = 1;
            }
            if (number_of_random_players > 0) {
                SS_NuRndrRect2di(1248, 2240, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Full game with 7 players", 16, 3952, 2320, 0x8020C0BF, LEFT_JUSTIFY);

                SS_NuRndrRect2di(1248, 2640, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Start at Round", 16, 2880, 2720, 0x8080807F, LEFT_JUSTIFY);

                FONT_WriteNumberFlash(number_of_random_players + 1, 16, 5248, 2720, 0x8080807F, LEFT_JUSTIFY);

                FONT_WriteStringNumberFlash("with ", number_of_active_contestants - number_of_random_players, 16, 5552,
                        2720, 0x8080807F, LEFT_JUSTIFY);

                FONT_WriteStringFlash(" players", 16, 6528, 2720, 0x8080807F, LEFT_JUSTIFY);
            }

            if (number_of_active_contestants == 1) {
                SS_NuRndrRect2di(1248, 2240, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Full game with 7 players", 16, 3952, 2320, 0x8020C0BF, LEFT_JUSTIFY);

                SS_NuRndrRect2di(1248, 2640, 6912, 512, 0x8080807F, toms_material[14]);

                FONT_WriteStringFlash("Start at Round", 16, 2880, 2720, 0x80494848, LEFT_JUSTIFY);

                FONT_WriteNumberFlash(8 - number_of_active_contestants, 16, 5248, 2720, 0x80494848, LEFT_JUSTIFY);

                FONT_WriteStringNumberFlash("with ", number_of_active_contestants, 16, 5552, 2720, 0x80494848,
                        LEFT_JUSTIFY);

                FONT_WriteStringFlash(" players", 16, 6528, 2720, 0x80494848, LEFT_JUSTIFY);

                fill_gap_decision = 0;
            }

            check_state_change();
            break;
        }
    case FE_DISPLAY_PASSWORD:
        if (MenuMusic == 1) {
            if (SS_IsChannelReady(0, 4)) {
                SS_PlaySoundFX("FRONTEND_2", 0);
            }
        }

        new_password = champ_codes[winner * 3 + (curr_round - 1)];
        starticonhead = (new_password & 0x1F) - 1;

        for (lp = 0; lp < 3; lp++) {
            SS_NuRndrRect2di(800, (lp * 45 + 55) * 16, 8640, 1024, 0x8080807F, toms_material[36]);
        }

        switch (curr_round) {
        case 1:
            FONT_WriteStringFlash("Here is the Password for", 16, 9200, 992, 0x8080807F, RIGHT_JUSTIFY);

            FONT_WriteStringFlash("Championship Round 2", 16, 9200, 1232, 0x8080807F, RIGHT_JUSTIFY);
            break;
        case 2:
            FONT_WriteStringFlash("Here is the Password for", 16, 9200, 992, 0x8080807F, RIGHT_JUSTIFY);

            FONT_WriteStringFlash("Championship Round 3", 16, 9200, 1232, 0x8080807F, RIGHT_JUSTIFY);
            break;
        case 3:
            FONT_WriteStringFlash("Here is the Password for", 16, 9200, 992, 0x8080807F, RIGHT_JUSTIFY);

            FONT_WriteStringFlash("Championship Round 4", 16, 9200, 1232, 0x8080807F, RIGHT_JUSTIFY);
            break;
        }

        FONT_WriteStringFlash("To use password, place cursor on the player", 16, 9200, 2416, 0x8080807F, RIGHT_JUSTIFY);

        FONT_WriteStringFlash("displayed above and follow the directions.", 16, 9200, 2656, 0x8080807F, RIGHT_JUSTIFY);

        SS_NuRndrRect2di(3008, 1744, 704, 336, 0x80747474, contestant[starticonhead].material);

        SS_NuRndrRect2di(3008, 1744, 736, 352, 0x8080807F, toms_material[27]);

        FONT_WriteStringFlash(contestant_fact[starticonhead].name, 14, 3840, 1856, 0x8080807F, LEFT_JUSTIFY);

        for (lp = 0; lp < 8; lp++) {
            frame = (new_password >> (19 - lp * 2)) & 3;

            switch (frame) {
            case 0:
                SS_NuRndrRectUV2di((lp * 29 + 330) * 16, 1840, 416, 208, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F,
                        toms_material[35]);
                break;
            case 1:
                SS_NuRndrRectUV2di((lp * 29 + 330) * 16, 1840, 416, 208, 0.25f, 0.0f, 0.5f, 1.0f, 0x8080807F,
                        toms_material[35]);
                break;
            case 2:
                SS_NuRndrRectUV2di((lp * 29 + 330) * 16, 1840, 416, 208, 0.5f, 0.0f, 0.75f, 1.0f, 0x8080807F,
                        toms_material[35]);
                break;
            case 3:
                SS_NuRndrRectUV2di((lp * 29 + 330) * 16, 1840, 416, 208, 0.75f, 0.0f, 1.0f, 1.0f, 0x8080807F,
                        toms_material[35]);
                break;
            }
        }

        if (password_countdown == 0) {
            if ((pad0->paddata_db & 0x40) && fade_now == 0) {
                reset_contestant_choices();
                SS_game_state = FE_PLAYER_SELECT;
                game_mode = TOURNAMENT;
                start_championship_player = winner;
                start_championship_round = curr_round;
                go_back_password = 25;

                password = winner * 3 + (curr_round - 1);
                anne_too_long = 0;
                Sound_Clock = 900;
                SS_PlaySoundFX("BANK_STING_7", 2);
            }
        }

        if (password_countdown > 0) {
            password_countdown--;
        }

        if (fade_now == 20 && go_back_password == 25) {
            password_mode = 0;
            password_entered = 1;
            go_back_password = 0;
        }

        check_state_change();
        break;
    case FE_CREDITS:
        SS_NuRndrRect2di(0, 0, 10240, 4096, 0x80808080, toms_material[39]);

        if (fade_now == 0) {
            if (MenuMusic == 1 || MenuMusic == 0) {
                if (SS_IsChannelReady(0, 4)) {
                    SS_PlaySoundFX("FRONTEND_2", 0);

                    MenuMusic = 1;
                }
            }

            if (MenuMusic == 1) {
                if (SS_IsChannelReady(0, 4)) {
                    SS_PlaySoundFX("FRONTEND_2", 0);

                    MenuMusic = 1;
                }
            }

            if (credit_scroll_y == 40 && scroll_timer > 0) {
                scroll_timer--;
            } else if (credit_scroll_y + max_lines < 40) {
                old_page_number = page_number;

                do {
                    page_number++;
                    if (ps2_credits[page_number].ypos == -1) {
                        ps2_credits[page_number].ypos = ps2_credits[page_number - 1].ypos + 12;
                    }
                } while (!(ps2_credits[page_number].flags & 0x10) && !(ps2_credits[page_number].flags & 0x80));

                max_lines = ps2_credits[page_number - 1].ypos + 22;
                printf("max lines = %d\n", max_lines);

                credit_scroll_y = 200;
                scroll_timer = 200;
            } else {
                credit_scroll_y--;
                scroll_timer = 200;
            }

            if (((pad0->paddata_db & 0x40) && fade_now == 0)
                    || ((ps2_credits[page_number].flags & 0x80) && black_delay == -1)) {
                FE_fade_speed = 4;
                ideal_alpha = 128;
                black_delay = 132;
            } else {
                for (i = old_page_number; i < page_number; i++) {
                    if (ps2_credits[i].ypos == -1) {
                        ps2_credits[i].ypos = ps2_credits[i - 1].ypos + 12;
                    }
                    if (ps2_credits[i].flags & 0x01) {
                        FONT_WriteStringFlash(ps2_credits[i].text, 16, 9120,
                                (credit_scroll_y + ps2_credits[i].ypos) * 16, 0x8020C0BF, RIGHT_JUSTIFY);
                    } else {
                        FONT_WriteStringFlash(ps2_credits[i].text, 15, 9120,
                                (credit_scroll_y + ps2_credits[i].ypos) * 16, 0x8080807F, RIGHT_JUSTIFY);
                    }
                }
            }
        }

        SS_NuRndrRect2di(0, 0, 10240, 512, 0x80808080, toms_material[40]);
        SS_NuRndrRect2di(0, 3072, 10240, 512, 0x80808080, toms_material[41]);

        if (black_delay == -1) {
            check_state_change();
        }

        if (black_delay == 132) {
            SS_PlaySoundFX("BANK_STING_7", 2);
        }
        if (black_delay > 0) {
            black_delay--;
        }

        if (black_delay == 0) {
            SS_game_state = FE_MAIN_MENU;
            FE_fade_speed = 8;
            ideal_alpha = 0;
            black_delay = -1;
            page_number = 0;
            max_lines = 2;

            credit_scroll_y = 1;
            anne_too_long = 0;
            Sound_Clock = 900;
        }

        break;
    default:
        SS_game_state = FE_MAIN_MENU;
        anne_too_long = 0;
        Sound_Clock = 900;
        break;
    }

    // the title
    if (SS_game_state >= FE_MAIN_MENU && SS_game_state < END_OF_FRONT_END) {
        SS_NuRndrRectUV2di(3040, 192, 7360, 512, 0.0f, 0.0f, 1.0f, 1.0f, 0x8080807F, toms_material[15]);

        if (SS_game_state == FE_MAIN_MENU) {
            FONT_WriteStringFlash("WELCOME TO THE WEAKEST LINK", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }
        if (SS_game_state == FE_PLAYER_SELECT) {
            if (password_mode == 1) {
                FONT_WriteStringFlash("ENTER PASSWORD", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
            }

            if (game_mode == TOURNAMENT && password_mode != 1) {
                if (password_entered == 0) {
                    if (JB_Championship == 0 && JB_Speech == 2 && Sound_Clock && fade_now == 0) {
                        if (SS_IsChannelReady(1, 8)) {
                            SS_PlayStream("JB_FE_2", 1);
                            JB_Championship = 1;
                        }
                    }

                    if (start_championship_round == 0) {
                        FONT_WriteStringFlash("CHAMPIONSHIP ROUND 1", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
                    }

                    if (JB_Championship == 1) {
                        if (SS_IsChannelReady(1, 8)) {
                            JB_Championship = 2;
                            JB_Speech = 3;
                        }
                    }
                }

                if (password_entered == 1) {
                    if (JB_Championship == 2) {
                        if (SS_IsChannelReady(1, 8)) {
                            JB_Championship = 0;
                        }
                    }
                    switch (start_championship_round) {
                    case 1:
                        if (JB_Championship == 0 && JB_Speech == 2 && Sound_Clock && fade_now == 0) {
                            if (SS_IsChannelReady(1, 8)) {
                                SS_PlayStream("JB_FE_3", 1);
                                JB_Championship = 1;
                                JB_Speech = 3;
                            }
                        }
                        FONT_WriteStringFlash("CHAMPIONSHIP ROUND 2", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
                        break;
                    case 2:
                        if (JB_Championship == 0 && JB_Speech == 2 && Sound_Clock && fade_now == 0) {
                            if (SS_IsChannelReady(1, 8)) {
                                SS_PlayStream("JB_FE_4", 1);
                                JB_Championship = 1;
                                JB_Speech = 3;
                            }
                        }
                        FONT_WriteStringFlash("CHAMPIONSHIP ROUND 3", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
                        break;
                    case 3:
                        if (JB_Championship == 0 && JB_Speech == 2 && Sound_Clock && fade_now == 0) {
                            if (SS_IsChannelReady(1, 8)) {
                                SS_PlayStream("JB_FE_5", 1);
                                JB_Championship = 1;
                                JB_Speech = 3;
                            }
                        }
                        FONT_WriteStringFlash("CHAMPIONSHIP ROUND 4", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
                        break;
                    }
                }
            }

            if (game_mode != TOURNAMENT) {
                start_championship_round = -1;
                FONT_WriteStringFlash("CHOOSE SINGLE PLAYER", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
            }
        }

        if (SS_game_state == FE_MULTI_SELECT || SS_game_state == FE_HUMAN_OR_AI) {
            FONT_WriteStringFlash("CHOOSE MULTIPLE PLAYERS", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }

        if (SS_game_state == FE_FILL_GAPS_OR_NOT) {
            FONT_WriteStringFlash("TODAY'S CONTESTANTS", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }

        if (SS_game_state == FE_BEND_THE_RULES) {
            FONT_WriteStringFlash("BEND THE RULES", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }

        if (SS_game_state == FE_CREDITS) {
            FONT_WriteStringFlash("CREDITS", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }

        if (SS_game_state == FE_DIFFICULTY) {
            FONT_WriteStringFlash("CHOOSE DIFFICULTY", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }

        if (SS_game_state == FE_DISPLAY_PASSWORD) {
            FONT_WriteStringFlash("CONGRATULATIONS", 16, 9120, 336, 0x8020C0BF, RIGHT_JUSTIFY);
        }
    }

    // the logo, and at the bottom what the buttons do
    if (SS_game_state > FE_MAIN_MENU && SS_game_state < END_OF_FRONT_END) {
        SS_NuRndrRectUV2di(0, 0, 3968, 3584, 0.0f, 0.0f, 0.96875f, 0.9375f, 0x8080807F, toms_material[13]);

        if (SS_game_state == FE_DISPLAY_PASSWORD && password_countdown == 0) {
            SS_NuRndrRect2di(3760, 3184, 512, 256, 0x8080807F, toms_material[31]);
            SS_NuRndrRect2di(4272, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(4784, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(5296, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(5808, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(6320, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(6832, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(7344, 3184, 512, 256, 0x8080807F, toms_material[33]);

            SS_NuRndrRectUV2di(4080, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F, toms_material[34]);
            FONT_WriteStringFlash("Continue Championship", 13, 4464, 3232, 0x8080807F, LEFT_JUSTIFY);
        }

        if (SS_game_state == FE_CREDITS) {
            SS_NuRndrRect2di(4016, 3184, 512, 256, 0x8080807F, toms_material[31]);
            SS_NuRndrRect2di(4528, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(5040, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(5552, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(6064, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(6576, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(7088, 3184, 512, 256, 0x8080807F, toms_material[33]);

            SS_NuRndrRectUV2di(4288, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F, toms_material[34]);
            FONT_WriteStringFlash("Return to Main Menu", 13, 4672, 3232, 0x8080807F, LEFT_JUSTIFY);
        }

        if (SS_game_state == FE_BEND_THE_RULES || SS_game_state == FE_DIFFICULTY
                || SS_game_state == FE_FILL_GAPS_OR_NOT) {
            SS_NuRndrRect2di(3216, 3184, 512, 256, 0x8080807F, toms_material[31]);
            SS_NuRndrRect2di(3728, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(4240, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(4752, 3184, 512, 256, 0x8080807F, toms_material[33]);

            FONT_WriteStringFlash("Accept", 13, 3904, 3232, 0x8080807F, LEFT_JUSTIFY);

            SS_NuRndrRectUV2di(3488, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F, toms_material[34]);

            SS_NuRndrRect2di(6400, 3184, 512, 256, 0x8080807F, toms_material[31]);
            SS_NuRndrRect2di(6912, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(7424, 3184, 512, 256, 0x8080807F, toms_material[32]);
            SS_NuRndrRect2di(7936, 3184, 512, 256, 0x8080807F, toms_material[33]);
            FONT_WriteStringFlash("Cancel", 13, 7088, 3232, 0x8080807F, LEFT_JUSTIFY);

            SS_NuRndrRectUV2di(6672, 3224, 288, 144, 0.75f, 0.0f, 1.0f, 1.0f, 0x8080807F, toms_material[34]);
        }

        if (SS_game_state == FE_PLAYER_SELECT || SS_game_state == FE_MULTI_SELECT || SS_game_state == FE_HUMAN_OR_AI
                || SS_game_state == FE_FILL_GAPS_OR_NOT) {
            if (game_mode == TOURNAMENT && password_mode != 1 && password_entered != 1) {
                SS_NuRndrRect2di(4016, 3184, 512, 256, 0x8080807F, toms_material[31]);
                SS_NuRndrRect2di(4528, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(5040, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(5552, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(6064, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(6576, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(7088, 3184, 512, 256, 0x8080807F, toms_material[33]);
                SS_NuRndrRectUV2di(4544, 3224, 288, 144, 0.25f, 0.0f, 0.5f, 1.0f, 0x8080807F, toms_material[34]);
                FONT_WriteStringFlash("Enter Password", 13, 4960, 3232, 0x8080807F, LEFT_JUSTIFY);
            } else if (password_mode == 1) {
                SS_NuRndrRect2di(4016, 3184, 512, 256, 0x8080807F, toms_material[31]);
                SS_NuRndrRect2di(4528, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(5040, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(5552, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(6064, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(6576, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(7088, 3184, 512, 256, 0x8080807F, toms_material[33]);
                SS_NuRndrRectUV2di(4544, 3224, 288, 144, 0.75f, 0.0f, 1.0f, 1.0f, 0x8080807F, toms_material[34]);
                FONT_WriteStringFlash("Cancel Password", 13, 4960, 3232, 0x8080807F, LEFT_JUSTIFY);
            } else if (SS_game_state == FE_MULTI_SELECT || SS_game_state == FE_HUMAN_OR_AI) {
                if (number_of_active_contestants >= 2 && human_detected == 1) {
                    if (flashing >= 16 && SS_game_state == FE_MULTI_SELECT) {
                        SS_NuRndrRect2di(4016, 3184, 512, 256, 0x8080807F, toms_material[31]);
                        SS_NuRndrRect2di(4528, 3184, 512, 256, 0x8080807F, toms_material[32]);
                        SS_NuRndrRect2di(5040, 3184, 512, 256, 0x8080807F, toms_material[32]);
                        SS_NuRndrRect2di(5552, 3184, 512, 256, 0x8080807F, toms_material[32]);
                        SS_NuRndrRect2di(6064, 3184, 512, 256, 0x8080807F, toms_material[32]);
                        SS_NuRndrRect2di(6576, 3184, 512, 256, 0x8080807F, toms_material[32]);
                        SS_NuRndrRect2di(7088, 3184, 512, 256, 0x8080807F, toms_material[33]);
                        FONT_WriteStringFlash("Press START to play", 13, 4496, 3232, 0x8080807F, LEFT_JUSTIFY);
                    }
                }
            } else if (password_entered == 0) {
                SS_NuRndrRect2di(3216, 3184, 512, 256, 0x8080807F, toms_material[31]);
                SS_NuRndrRect2di(3728, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(4240, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(4752, 3184, 512, 256, 0x8080807F, toms_material[33]);

                FONT_WriteStringFlash("Accept", 13, 3904, 3232, 0x8080807F, LEFT_JUSTIFY);

                SS_NuRndrRectUV2di(3488, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F,
                        toms_material[34]);

                SS_NuRndrRect2di(6400, 3184, 512, 256, 0x8080807F, toms_material[31]);
                SS_NuRndrRect2di(6912, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(7424, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(7936, 3184, 512, 256, 0x8080807F, toms_material[33]);
                FONT_WriteStringFlash("Cancel", 13, 7088, 3232, 0x8080807F, LEFT_JUSTIFY);

                SS_NuRndrRectUV2di(6672, 3224, 288, 144, 0.75f, 0.0f, 1.0f, 1.0f, 0x8080807F,
                        toms_material[34]);
            }
            if (password_mode != 1
                    && (SS_game_state == FE_MULTI_SELECT || SS_game_state == FE_HUMAN_OR_AI
                    || game_mode == TOURNAMENT)) {
                if (SS_game_state == FE_MULTI_SELECT && show_x == 1) {
                    SS_NuRndrRect2di(1600, 3184, 512, 256, 0x8080807F, toms_material[31]);
                    SS_NuRndrRect2di(2112, 3184, 512, 256, 0x8080807F, toms_material[32]);
                    SS_NuRndrRect2di(2624, 3184, 512, 256, 0x8080807F, toms_material[32]);
                    SS_NuRndrRect2di(3136, 3184, 512, 256, 0x8080807F, toms_material[33]);
                    FONT_WriteStringFlash("Accept", 13, 2288, 3232, 0x8080807F, LEFT_JUSTIFY);

                    SS_NuRndrRectUV2di(1872, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F, toms_material[34]);
                } else if (SS_game_state == FE_HUMAN_OR_AI || game_mode == TOURNAMENT) {
                    SS_NuRndrRect2di(1600, 3184, 512, 256, 0x8080807F, toms_material[31]);
                    SS_NuRndrRect2di(2112, 3184, 512, 256, 0x8080807F, toms_material[32]);
                    SS_NuRndrRect2di(2624, 3184, 512, 256, 0x8080807F, toms_material[32]);
                    SS_NuRndrRect2di(3136, 3184, 512, 256, 0x8080807F, toms_material[33]);
                    FONT_WriteStringFlash("Accept", 13, 2288, 3232, 0x8080807F, LEFT_JUSTIFY);

                    SS_NuRndrRectUV2di(1872, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F,
                            toms_material[34]);
                }
                SS_NuRndrRect2di(8000, 3184, 512, 256, 0x8080807F, toms_material[31]);
                SS_NuRndrRect2di(8512, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(9024, 3184, 512, 256, 0x8080807F, toms_material[32]);
                SS_NuRndrRect2di(9536, 3184, 512, 256, 0x8080807F, toms_material[33]);
                FONT_WriteStringFlash("Cancel", 13, 8688, 3232, 0x8080807F, LEFT_JUSTIFY);

                SS_NuRndrRectUV2di(8272, 3224, 288, 144, 0.75f, 0.0f, 1.0f, 1.0f, 0x8080807F, toms_material[34]);
            }
        }
    }

    if (SS_game_state == FE_MAIN_MENU) {
        SS_NuRndrRect2di(4816, 3184, 512, 256, 0x8080807F, toms_material[31]);
        SS_NuRndrRect2di(5328, 3184, 512, 256, 0x8080807F, toms_material[32]);
        SS_NuRndrRect2di(5840, 3184, 512, 256, 0x8080807F, toms_material[32]);
        SS_NuRndrRect2di(6352, 3184, 512, 256, 0x8080807F, toms_material[33]);

        FONT_WriteStringFlash("Accept", 13, 5504, 3232, 0x8080807F, LEFT_JUSTIFY);

        SS_NuRndrRectUV2di(5088, 3224, 288, 144, 0.0f, 0.0f, 0.25f, 1.0f, 0x8080807F, toms_material[34]);

        SS_NuRndrRectUV2di(0, 0, 3968, 3584, 0.0f, 0.0f, 0.96875f, 0.9375f, 0x8080807F, toms_material[13]);
    }

    if (CONTROL_No_Pad == 1) {
        pad_flash++;

        if (pad_flash >= 17) {
            FONT_WriteStringFlash("'Please insert controller into controller port 1'", 16, 5184, 2784, 0x7F000000,
                    CENTRE);
            FONT_WriteStringFlash("'Please insert controller into controller port 1'", 16, 5184, 2816, 0x7F000000,
                    CENTRE);
            FONT_WriteStringFlash("'Please insert controller into controller port 1'", 16, 5248, 2784, 0x7F000000,
                    CENTRE);
            FONT_WriteStringFlash("'Please insert controller into controller port 1'", 16, 5248, 2816, 0x7F000000,
                    CENTRE);
            FONT_WriteStringFlash("'Please insert controller into controller port 1'", 16, 5216, 2800, 0x80808080,
                    CENTRE);
        }
        if (pad_flash >= 33) {
            pad_flash = 0;
        }
    }

    if (flashing == 0) {
        flashing = 30;
    }
    flashing--;

    fade_status = SS_Fade();

    SS_NuRndrRect2di(0, 0, 10240, 4000, ((alpha_white & 0xFF) << 24) | 0x808080, toms_material[1]);
}
