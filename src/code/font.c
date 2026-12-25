// font.c -- writes text on the screen with the letters of one picture: single letters, strings, numbers and
// the questions. Places and sizes are in sixteenths of a pixel

#include "common.h"

// how many of the 19 columns of its cell each letter leaves empty at the right, for the rows of the font's picture
int x_width[5][26] = {
    { 5, 6, 6, 6, 9, 9, 6, 6, 12, 11, 6, 10, 3, 7, 6, 7, 7, 7, 6, 7, 6, 5, 0, 6, 6, 8 },
    { 8, 7, 7, 7, 7, 11, 7, 7, 13, 12, 7, 13, 2, 7, 7, 7, 7, 10, 7, 10, 7, 7, 2, 7, 7, 9 },
    { 7, 10, 7, 7, 6, 7, 6, 9, 7, 7, 8, 8, 9, 8, 8, 8, 12, 13, 11, 8, 8, 8, 9, 8, 8, 10 },
    { 12, 9, 6, 7, 3, 7, 5, 11, 11, 11, 6, 7, 11, 7, 7, 8, 13, 14, 14, 13, 13, 0, 8, 3, 3, 11 },
    { 2, 8, 8, 9, 8, 13, 16, 0, 11, 11, 6, 7, 11, 7, 7, 8, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18 }
};
int stored_letters_counter;
STORE_LETTER_TYPE stored_letters[1024];

/*
================
FONT_init_stored_letters

Forgets all stored letters
================
*/
void FONT_init_stored_letters(void)
{
    stored_letters_counter = 0;
}

/*
================
FONT_store_letter

Keeps a letter for FONT_render_stored_letters. When 1024 are stored, they are all drawn at once.
================
*/
void FONT_store_letter(int x, int y, int w, int h, float u0, float v0, float u1, float v1, NUCOLOUR32 col, NUMTL *mtl)
{
    STORE_LETTER_TYPE *ptr_to_stored_letters;

    ptr_to_stored_letters = &stored_letters[stored_letters_counter];

    ptr_to_stored_letters->x = x;
    ptr_to_stored_letters->y = y;
    ptr_to_stored_letters->w = w;
    ptr_to_stored_letters->h = h;
    ptr_to_stored_letters->u0 = u0;
    ptr_to_stored_letters->v0 = v0;
    ptr_to_stored_letters->u1 = u1;
    ptr_to_stored_letters->v1 = v1;
    ptr_to_stored_letters->col = col;
    ptr_to_stored_letters->mtl = mtl;

    stored_letters_counter++;

    if (stored_letters_counter == 1024) {
        FONT_render_stored_letters();
        FONT_init_stored_letters();
    }
}

/*
================
FONT_render_stored_letters

Draws all stored letters. They stay stored
================
*/
void FONT_render_stored_letters(void)
{
    int i;
    STORE_LETTER_TYPE *ptr_to_stored_letters;

    for (i = 0; i < stored_letters_counter; i++) {
        ptr_to_stored_letters = &stored_letters[i];
        SS_NuRndrRectUV2di(ptr_to_stored_letters->x, ptr_to_stored_letters->y, ptr_to_stored_letters->w,
                ptr_to_stored_letters->h, ptr_to_stored_letters->u0, ptr_to_stored_letters->v0,
                ptr_to_stored_letters->u1, ptr_to_stored_letters->v1, ptr_to_stored_letters->col,
                ptr_to_stored_letters->mtl);
    }
}

/*
================
FONT_WriteLetter

Writes one letter and returns its width. A colour of 0 only measures it. Letters in three of the colours are
drawn at once, all others are stored. Capitals lose their accents. A character that the font doesn't have
looks like a minus sign.
================
*/
int FONT_WriteLetter(char letter, int scale, int pos_x, int pos_y, NUCOLOUR32 colour)
{
    int column_index = 12;
    int row_index = 3;
    int u0;
    int u1;
    int v0;
    int v1;
    int temp;

    // the font has no capitals with accents, and no small letters with these
    switch (letter) {
    case 'À':
    case 'Á':
    case 'Â':
    case 'Ã':
    case 'Ä':
    case 'Å':
        letter = 'A';
        break;
    case 'Ç':
        letter = 'C';
        break;
    case 'È':
    case 'É':
    case 'Ê':
    case 'Ë':
        letter = 'E';
        break;
    case 'Ì':
    case 'Í':
    case 'Î':
    case 'Ï':
        letter = 'I';
        break;
    case 'Ò':
    case 'Ó':
    case 'Ô':
    case 'Õ':
    case 'Ö':
        letter = 'O';
        break;
    case 'Ù':
    case 'Ú':
    case 'Û':
    case 'Ü':
        letter = 'U';
        break;
    case 'ã':
        letter = 'a';
        break;
    case 'ñ':
        letter = 'n';
        break;
    case 'õ':
        letter = 'o';
        break;
    case '<':
    case '[':
    case '{':
        letter = '(';
        break;
    case '>':
    case ']':
    case '}':
        letter = ')';
        break;
    }

    // the place in the font's picture
    temp = letter - 'A';
    if (temp > -1 && temp < 26) {
        row_index = 0;
        column_index = temp;
    } else {
        temp = letter - 'a';
        if (temp > -1 && temp < 26) {
            row_index = 1;
            column_index = temp;
        } else {
            temp = letter - '0';
            if (temp > -1 && temp < 10) {
                row_index = 2;
                column_index = temp;
            } else {
                if (letter == ' ') {
                    row_index = 4;
                    column_index = 5;
                }
                if (letter == '!') {
                    row_index = 3;
                    column_index = 0;
                }
                if (letter == '"') {
                    row_index = 3;
                    column_index = 1;
                }
                if (letter == '“') {
                    row_index = 3;
                    column_index = 1;
                }
                if (letter == '”') {
                    row_index = 3;
                    column_index = 1;
                }
                if (letter == '£') {
                    row_index = 3;
                    column_index = 2;
                }
                if (letter == '$') {
                    column_index = row_index = 3;
                }
                if (letter == '%') {
                    row_index = 3;
                    column_index = 4;
                }
                if (letter == '^') {
                    row_index = 3;
                    column_index = 5;
                }
                if (letter == '&') {
                    row_index = 3;
                    column_index = 6;
                }
                if (letter == '*') {
                    row_index = 3;
                    column_index = 7;
                }
                if (letter == '(') {
                    row_index = 3;
                    column_index = 8;
                }
                if (letter == ')') {
                    row_index = 3;
                    column_index = 9;
                }
                if (letter == '+') {
                    row_index = 3;
                    column_index = 10;
                }
                if (letter == '=') {
                    row_index = 3;
                    column_index = 11;
                }
                if (letter == '-') {
                    row_index = 3;
                    column_index = 12;
                }
                if (letter == '?') {
                    row_index = 3;
                    column_index = 13;
                }
                if (letter == '/') {
                    row_index = 3;
                    column_index = 14;
                }
                if (letter == '\\') {
                    row_index = 3;
                    column_index = 15;
                }
                if (letter == '.') {
                    row_index = 3;
                    column_index = 16;
                }
                if (letter == ',') {
                    row_index = 3;
                    column_index = 17;
                }
                if (letter == '\'') {
                    row_index = 3;
                    column_index = 18;
                }
                if (letter == '`') {
                    row_index = 3;
                    column_index = 18;
                }
                if (letter == '‘') {
                    row_index = 3;
                    column_index = 18;
                }
                if (letter == '’') {
                    row_index = 3;
                    column_index = 18;
                }
                if (letter == ':') {
                    row_index = 3;
                    column_index = 19;
                }
                if (letter == ';') {
                    row_index = 3;
                    column_index = 20;
                }
                if (letter == '…') {
                    row_index = 3;
                    column_index = 21;
                }

                if (letter == 'à') {
                    row_index = 2;
                    column_index = 10;
                }
                if (letter == 'á') {
                    row_index = 2;
                    column_index = 11;
                }
                if (letter == 'â') {
                    row_index = 2;
                    column_index = 12;
                }
                if (letter == 'é') {
                    row_index = 2;
                    column_index = 13;
                }
                if (letter == 'è') {
                    row_index = 2;
                    column_index = 14;
                }
                if (letter == 'ê') {
                    row_index = 2;
                    column_index = 15;
                }
                if (letter == 'ì') {
                    row_index = 2;
                    column_index = 16;
                }
                if (letter == 'í') {
                    row_index = 2;
                    column_index = 17;
                }
                if (letter == 'î') {
                    row_index = 2;
                    column_index = 18;
                }
                if (letter == 'ô') {
                    row_index = 2;
                    column_index = 19;
                }
                if (letter == 'ù') {
                    row_index = 2;
                    column_index = 20;
                }
                if (letter == 'ç') {
                    row_index = 2;
                    column_index = 21;
                }
                if (letter == 'ë') {
                    row_index = 2;
                    column_index = 22;
                }
                if (letter == 'ü') {
                    row_index = 2;
                    column_index = 23;
                }
                if (letter == 'ö') {
                    row_index = 2;
                    column_index = 24;
                }
                if (letter == 'ï') {
                    row_index = 2;
                    column_index = 25;
                }
                if (letter == 'ÿ') {
                    row_index = 3;
                    column_index = 22;
                }
                if (letter == 'œ') {
                    row_index = 3;
                    column_index = 23;
                }
                if (letter == 'æ') {
                    row_index = 3;
                    column_index = 24;
                }
                if (letter == '°') {
                    row_index = 3;
                    column_index = 25;
                }
                if (letter == '€') {
                    row_index = 4;
                    column_index = 0;
                }
                if (letter == 'ú') {
                    row_index = 4;
                    column_index = 1;
                }
                if (letter == 'ó') {
                    row_index = 4;
                    column_index = 2;
                }
                if (letter == 'ò') {
                    row_index = 4;
                    column_index = 3;
                }
                if (letter == 'û') {
                    column_index = row_index = 4;
                }
                if (letter == '¬') {
                    row_index = 4;
                    column_index = 6;
                }
            }
        }
    }

    u0 = column_index * 19;
    u1 = u0 + 19 - x_width[row_index][column_index];

    v0 = row_index * 22 + 2;
    v1 = v0 + 22;

    if (colour) {
        if (colour == 0x80494848 || colour == 0x8020C0BF || colour == 0x8080807F) {
            SS_NuRndrRectUV2di(pos_x, pos_y, (u1 - u0) * scale, (v1 - v0) * scale * 0.5f, u0 / 512.0f,
                    v0 / 128.0f, u1 / 512.0f, v1 / 128.0f, colour, toms_material[11]);
        } else {
            FONT_store_letter(pos_x, pos_y, (u1 - u0) * scale, (v1 - v0) * scale * 0.5f, u0 / 512.0f,
                    v0 / 128.0f, u1 / 512.0f, v1 / 128.0f, colour, toms_material[11]);
        }
    }

    return (u1 - u0) * scale;
}

/*
================
FONT_WriteStringCol

Writes a text and returns the width of its last line. A line break begins a new line below. A colour of 0 only
measures.
================
*/
int FONT_WriteStringCol(char *letters, int scale, int pos_x, int pos_y, NUCOLOUR32 colour)
{
    int new_pos_x;
    int i;
    int temp;

    new_pos_x = pos_x;
    i = 0;
    while (letters[i]) {
        if (letters[i] != '\n') {
            temp = FONT_WriteLetter(letters[i], scale, new_pos_x, pos_y, colour);
            new_pos_x += temp;
        } else {
            new_pos_x = pos_x;
            pos_y += scale * 18;
        }
        i++;
    }
    return new_pos_x - pos_x;
}

/*
================
FONT_WriteStringFlash

Writes a text and returns its width. pos_x is its left edge, its right edge or its middle, as justify says.
================
*/
int FONT_WriteStringFlash(char *letters, int scale, int pos_x, int pos_y, NUCOLOUR32 colour, int justify)
{
    int length_of_string;

    length_of_string = FONT_WriteStringCol(letters, scale, pos_x, pos_y, 0);

    if (justify == LEFT_JUSTIFY) {
        return FONT_WriteStringCol(letters, scale, pos_x, pos_y, colour);
    }
    if (justify == CENTRE) {
        return FONT_WriteStringCol(letters, scale, pos_x - length_of_string / 2, pos_y, colour);
    }
    if (justify == RIGHT_JUSTIFY) {
        return FONT_WriteStringCol(letters, scale, pos_x - length_of_string, pos_y, colour);
    }
    return 0;
}

/*
================
FONT_WriteQuestion

Writes a question that wraps at spaces, always from pos_x to 10080, and returns its number of lines. justify
isn't used.
================
*/
int FONT_WriteQuestion(char *letters, int scale, int pos_x, int pos_y, NUCOLOUR32 colour, int justify)
{
    int temp = 0;
    int i = 0;
    int new_pos_x = 0;
    int last_space = 0;
    int start_letter = 0;
    int k = 0;
    int end_of_question = 1;
    int last_line = 0;
    int quest_lines = 0;

    new_pos_x = pos_x;

    while (end_of_question == 1) {
        if (new_pos_x < 10080) {
            // measure until the line is full
            temp = FONT_WriteLetter(letters[i], scale, new_pos_x, pos_y, 0);
            new_pos_x += temp;

            if (letters[i] == ' ') {
                last_space = i;
            }

            if (letters[i] == '\0') {
                last_line = 1;
                last_space = i - 1;
                // BUG: this isn't past the edge, so letters behind the end of the text are measured, too
                new_pos_x = 9936;
            }

            i++;
        } else {
            // write the line up to its last space
            new_pos_x = pos_x;

            if (last_line == 0) {
                for (k = start_letter; k < last_space; k++) {
                    temp = FONT_WriteLetter(letters[k], scale, new_pos_x, pos_y, colour);
                    new_pos_x += temp;
                }
            }

            if (last_line == 1) {
                end_of_question = 0;

                for (k = start_letter; k <= last_space; k++) {
                    temp = FONT_WriteLetter(letters[k], scale, new_pos_x, pos_y, colour);
                    new_pos_x += temp;
                }
            }

            start_letter = last_space + 1;
            i = last_space + 1;
            new_pos_x = pos_x;
            pos_y += 192;
            quest_lines++;
        }
    }

    return quest_lines;
}

/*
================
FONT_WriteStringNumberFlash

Writes a text with a number directly behind it. pos_x is the left edge, the right edge or the middle of the
two together, as justify says.
================
*/
void FONT_WriteStringNumberFlash(char *letters, int number, int scale, int pos_x, int pos_y, NUCOLOUR32 colour,
        int justify)
{
    int length_of_string;
    int length_of_number;
    int total_length;

    length_of_string = FONT_WriteStringFlash(letters, scale, pos_x, pos_y, 0, justify);
    length_of_number = FONT_WriteNumberFlash(number, scale, pos_x, pos_y, 0, justify);
    total_length = length_of_string + length_of_number;

    if (justify == LEFT_JUSTIFY) {
        FONT_WriteStringFlash(letters, scale, pos_x, pos_y, colour, justify);

        FONT_WriteNumberFlash(number, scale, pos_x + length_of_string, pos_y, colour, justify);
    }

    if (justify == CENTRE) {
        FONT_WriteStringFlash(letters, scale, pos_x - total_length / 2, pos_y, colour, LEFT_JUSTIFY);

        FONT_WriteNumberFlash(number, scale, pos_x - total_length / 2 + length_of_string, pos_y, colour, LEFT_JUSTIFY);
    }

    if (justify == RIGHT_JUSTIFY) {
        FONT_WriteStringFlash(letters, scale, pos_x - total_length, pos_y, colour, LEFT_JUSTIFY);

        FONT_WriteNumberFlash(number, scale, pos_x - total_length + length_of_string, pos_y, colour, LEFT_JUSTIFY);
    }
}

/*
================
FONT_WriteNumberStringFlash

Writes a number with a text directly behind it. pos_x is the left edge, the right edge or the middle of the
two together, as justify says.
================
*/
void FONT_WriteNumberStringFlash(int number, char *letters, int scale, int pos_x, int pos_y, NUCOLOUR32 colour,
        int justify)
{
    int length_of_string;
    int length_of_number;
    int total_length;

    length_of_string = FONT_WriteStringFlash(letters, scale, pos_x, pos_y, 0, justify);
    length_of_number = FONT_WriteNumberFlash(number, scale, pos_x, pos_y, 0, justify);
    total_length = length_of_string + length_of_number;

    if (justify == LEFT_JUSTIFY) {
        FONT_WriteNumberFlash(number, scale, pos_x, pos_y, colour, justify);

        FONT_WriteStringFlash(letters, scale, pos_x + length_of_number, pos_y, colour, justify);
    }

    if (justify == CENTRE) {
        FONT_WriteNumberFlash(number, scale, pos_x - total_length / 2, pos_y, colour, LEFT_JUSTIFY);

        FONT_WriteStringFlash(letters, scale, pos_x - total_length / 2 + length_of_number, pos_y, colour, LEFT_JUSTIFY);
    }

    if (justify == RIGHT_JUSTIFY) {
        FONT_WriteNumberFlash(number, scale, pos_x - total_length, pos_y, colour, LEFT_JUSTIFY);

        FONT_WriteStringFlash(letters, scale, pos_x - total_length + length_of_number, pos_y, colour, LEFT_JUSTIFY);
    }
}

/*
================
FONT_WriteNumberFlash

Writes a number and returns its width. Behind the millions and the thousands stands the font's '¬', which is
only 3 columns wide (guess: a narrow gap, as French numbers have it). For numbers from 0 to 99999999.
================
*/
int FONT_WriteNumberFlash(int number, int scale, int pos_x, int pos_y, NUCOLOUR32 colour, int justify)
{
    char temp_string[20];
    int string_position = 0;

    if (number > 9999999 || string_position) {
        temp_string[string_position] = number / 10000000 + '0';
        number %= 10000000;
        string_position++;
    }
    if (number > 999999 || string_position) {
        temp_string[string_position] = number / 1000000 + '0';
        number %= 1000000;
        string_position++;
        temp_string[string_position] = '¬';
        string_position++;
    }

    if (number > 99999 || string_position) {
        temp_string[string_position] = number / 100000 + '0';
        number %= 100000;
        string_position++;
    }
    if (number >= 10000 || string_position) {
        temp_string[string_position] = number / 10000 + '0';
        number %= 10000;
        string_position++;
    }
    if (number >= 1000 || string_position) {
        temp_string[string_position] = number / 1000 + '0';
        number %= 1000;
        string_position++;
        temp_string[string_position] = '¬';
        string_position++;
    }
    if (number >= 100 || string_position) {
        temp_string[string_position] = number / 100 + '0';
        number %= 100;
        string_position++;
    }
    if (number >= 10 || string_position) {
        temp_string[string_position] = number / 10 + '0';
        number %= 10;
        string_position++;
    }
    temp_string[string_position] = number + '0';
    string_position++;
    temp_string[string_position] = '\0';

    return FONT_WriteStringFlash(temp_string, scale, pos_x, pos_y, colour, justify);
}
