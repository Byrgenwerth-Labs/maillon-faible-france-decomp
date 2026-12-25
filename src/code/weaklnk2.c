// weaklnk2.c -- the questions: reads the question bank and the tables, chooses 256 questions for a game and
// hands them out one by one

#include "common.h"

int question_num;
question_struct question[256];
unsigned short *qdiffs;
unsigned char question_text[1024];
unsigned char *question_answers[5];
int correct_answer;
int question_category;
int question_letters;
int num_answers;
unsigned char dest_question_mem[131072];
int text_mem_used;
int ordered_questions;
_tabled_questions *tq_ptrs;
_tables *table_ptrs;
int table_num;
int table_question_num;
_temp_question_struct thisq;
unsigned char common_chars[60];
int textsavings;
int textsize;

/*
================
MyLoadFile2

Loads a file into memory and returns its size. Nothing is loaded when it is 0 or less.
================
*/
int MyLoadFile2(unsigned char *name, unsigned char *mem)
{
    int fsize;

    fsize = NuFileSize(name);

    printf("fsize = %d\n", fsize);

    if (fsize > 0) {
        NuFileLoadBuffer(name, mem, fsize);
    }

    return fsize;
}

int qgame_setting = 2;

/*
================
getstrlen

The length of a string
================
*/
int getstrlen(unsigned char *ptr)
{
    int lp = 0;

    while (ptr[lp]) {
        lp++;
    }
    return lp;
}

/*
================
getminchars

How many letters are needed to tell the answers of thisq apart, 255 at most. Capital and small letters count
as the same.
================
*/
int getminchars(void)
{
    int lp;
    int lp2;
    int lp3;
    int ln1;
    int ln2;
    int ln3;
    int longest;
    int answers;
    int minchars;
    int skip;
    unsigned char c1;
    unsigned char c2;

    answers = thisq.answers;
    longest = 0;

    for (lp = 0; lp < answers - 1; lp++) {
        ln1 = getstrlen(thisq.answer[lp]);
        for (lp2 = lp + 1; lp2 < answers; lp2++) {
            ln2 = getstrlen(thisq.answer[lp2]);

            ln3 = ln1;
            if (ln3 > ln2) {
                ln3 = ln2;
            }
            lp3 = 0;

            skip = 1;

            do {
                c1 = thisq.answer[lp][lp3];
                c2 = thisq.answer[lp2][lp3];
                if (c1 >= 'a' && c1 <= 'z') {
                    c1 -= 'a' - 'A';
                }
                if (c2 >= 'a' && c2 <= 'z') {
                    c2 -= 'a' - 'A';
                }
                if (c1 != c2) {
                    skip = 0;
                } else {
                    lp3++;
                    if (lp3 == ln3) {
                        skip = 0;
                    }
                }
            } while (skip);
            if (lp3 > longest) {
                longest = lp3;
            }
        }
    }
    minchars = longest + 1;
    if (minchars > 255) {
        minchars = 255;
    }
    return minchars;
}

// The words that compress_text writes as one code
unsigned char *words[] = {
    "which ", "what ", "who ", "the ", "when ", "is ", "in ", "and ", "of ", "or ", "it ", "with ", "as ", "on ",
    "an ", "by ", "for ", "was ", "has ", "does ", "did ", "used ", "that ", "have ", "her ", "his ", "how ",
    "many ", "had "
};

int NUMWORDS = 29;

int qbank = 0;

/*
================
qgetrand

A random number from 0 to 255
================
*/
int qgetrand(void)
{
    int v;

    v = (int) (NuRandFloat() * 256.0f);

    return v;
}

/*
================
compress_text

Packs a string into codes of 6 bits and returns the end of what it wrote. dst2 may be the string itself.
textsize and textsavings count the size and what was saved.
================
*/
unsigned char *compress_text(unsigned char *src, unsigned char *dst2)
{
    unsigned char temp_mem[2048];
    unsigned char *dst;
    unsigned char c;
    unsigned char d;
    int lp;
    int nw;
    int pt;
    int wc;
    int outdata;
    int bitdata;
    int bitcount;
    int start;
    int slen;
    int slen2;

    start = (int) src;
    dst = temp_mem;

    bitdata = 0;
    bitcount = 0;

    c = *src++;

    while (c) {
        wc = -1;
        for (nw = 0; nw < NUMWORDS; nw++) {
            d = c;

            if (c == *words[nw] || d == *words[nw]) {
                pt = 1;
                while (words[nw][pt] && src[pt - 1] == words[nw][pt]) {
                    pt++;
                }
                if (words[nw][pt] == 0) {
                    wc = nw;
                    nw = 9999;
                }
            }
        }

        // 6 bits for one of the 60 common characters, 12 bits for any other. The 12 bits of a common character
        // stand for a word
        if (wc != -1) {
            src = &src[pt - 1];
            outdata = common_chars[wc];
            bitdata = (bitdata << 6) + ((outdata >> 6) + 60);
            bitdata = (bitdata << 6) + (outdata & 0x3F);
            bitcount += 12;
        } else {
            lp = 0;
            while (lp < 60 && common_chars[lp] != c) {
                lp++;
            }
            if (lp < 60) {
                bitdata = (bitdata << 6) + lp;
                bitcount += 6;
            } else {
                bitdata = (bitdata << 6) + ((c >> 6) + 60);
                bitdata = (bitdata << 6) + (c & 0x3F);
                bitcount += 12;
            }
        }

        while (bitcount >= 8) {
            outdata = bitdata >> (bitcount - 8);
            bitdata -= outdata << (bitcount - 8);
            bitcount -= 8;
            *dst++ = outdata;
        }
        c = *src++;
    }
    bitdata = (bitdata << 6) + 60;
    bitdata <<= 6;
    bitcount += 12;
    while (bitcount >= 8) {
        outdata = bitdata >> (bitcount - 8);
        bitdata -= outdata << (bitcount - 8);
        bitcount -= 8;
        *dst++ = outdata;
    }

    if (bitcount) {
        bitdata <<= 8 - bitcount;
        *dst++ = bitdata;
    }

    slen = (int) src - start;
    slen2 = dst - temp_mem;

    textsize += slen;
    textsavings += slen - slen2;

    for (lp = 0; lp < slen2; lp++) {
        *dst2++ = temp_mem[lp];
    }

    return dst2;
}

/*
================
decompress_text

Unpacks a string that compress_text packed and makes its first letter a capital one. Returns the end of the
string, behind its zero.
================
*/
unsigned char *decompress_text(unsigned char *src, unsigned char *dst)
{
    unsigned char c;
    unsigned char d;
    unsigned char *d1;
    int v;
    int lp;
    int nw;
    int code1;
    int code2;
    int bitcount;
    int fin;

    d1 = dst;

    bitcount = 0;
    code1 = -1;
    code2 = 0;
    v = 0;

    fin = 0;

    while (fin == 0) {
        v <<= 8;
        c = *src++;
        v |= c;
        bitcount += 8;

        while (bitcount >= 6) {
            code2 = v >> (bitcount - 6);
            v -= code2 << (bitcount - 6);
            bitcount -= 6;

            if (code1 == -1) {
                if (code2 < 60) {
                    d = common_chars[code2];

                    *dst++ = d;
                } else {
                    code1 = code2 - 60;
                }
            } else {
                // the long form of a common character stands for a word
                code2 += code1 << 6;
                for (nw = 0; nw < 60 && nw < NUMWORDS; nw++) {
                    if (common_chars[nw] == code2) {
                        lp = 0;
                        while (words[nw][lp]) {
                            d = words[nw][lp];

                            *dst++ = d;
                            lp++;
                        }
                        nw = 999;
                        code2 = 256;
                    }
                }

                if (code2 < 256) {
                    d = code2;

                    *dst++ = d;
                    if (code2 == 0) {
                        fin = 1;
                    }
                }
                code1 = -1;
            }
        }
    }

    // begins with a capital letter
    c = *d1;
    if (c >= 'a' && c <= 'z') {
        *d1 = c - 'a' + 'A';
    }
    return dst;
}

// For each round: the number of its questions, the least and the greatest difficulty, and the number of its first
// question, which wl_load_questions_all fills in
short qdiffs7[] = {
    38, 0, 11, 0,
    36, 8, 20, 0,
    34, 16, 28, 0,
    30, 23, 35, 0,
    28, 29, 43, 0,
    26, 35, 75, 0,
    64, 100, 255, 0,
    9999, 0, 255, 0
};

/*
================
wl_load_questions_all

Loads a question bank and the tables, chooses the 256 questions of a game by category and difficulty, and
packs them into dest_question_mem. ptr is memory to work in, btr has a weight for each of the 11 categories.
Returns the size of the packed questions.
================
*/
int wl_load_questions_all(unsigned char *ptr, int *btr)
{
    unsigned char *src_ptr;
    unsigned char *dest_ptr;
    unsigned char *qptr;
    unsigned char *lqmem;
    unsigned char *qmem;
    unsigned char *tablemem;
    unsigned char c;
    int *tt;
    int data;
    int qn;
    int ttqn;
    int lp;
    int lp2;
    int lp3;
    int lp4;
    int minchars;
    int category;
    int num_answers;
    int num_questions;
    int numq2;
    int fsize;
    int fsizet;
    int num_q[11];
    int ts;
    int err;
    int qty;
    int val;
    int quote_mode;
    int tabmode;
    int oq;
    int difficulty;
    int qstart;
    int min_diff;
    int max_diff;
    int tbl_pos;
    int next_change;
    int tqn;
    int realq;
    int tableq;
    char qname[] = "fr_q\\bank01.qst";
    question_struct q;
    _qldata_struct cats[11];
    _qbank_info *question_ptrs;

    ordered_questions = 0;
    question_num = -1;
    textsavings = 0;
    textsize = 0;

    qdiffs = (unsigned short *) qdiffs7;

    next_change = qdiffs[0];
    min_diff = qdiffs[1];
    max_diff = qdiffs[2];
    qdiffs[3] = 0;
    tqn = 0;
    tbl_pos = 0;

    lqmem = ptr;

    qmem = dest_question_mem;

    // one of the five banks: a random one at first, and the next one each time after that
    if (qbank == 0) {
        qbank = qgetrand() % 5 + 1;
    } else {
        qbank++;
        while (qbank > 5) {
            qbank -= 5;
        }
    }
    qname[10] = qbank + '0';

    fsize = MyLoadFile2(qname, lqmem);

    // each word of the file is XORed with the decoded word before it, the first one with the file's size
    tt = (int *) lqmem;
    err = (fsize + 3) & 0xFFFFFFFC;
    lp = 0;
    while (lp < fsize) {
        lp += 4;
        qty = *tt;
        val = qty ^ err;
        err = val;
        *tt++ = val;
    }

    for (lp = 0; lp < 60; lp++) {
        common_chars[lp] = lqmem[lp];
    }
    qstart = 60;

    tablemem = &lqmem[(fsize + 7) & 0xFFFFFFF8];

    fsizet = MyLoadFile2("fr_q\\table01.qst", tablemem);

    tt = (int *) tablemem;
    err = (fsizet + 3) & 0xFFFFFFFC;
    lp = 0;
    while (lp < fsizet) {
        lp += 4;
        qty = *tt;
        val = qty ^ err;
        err = val;
        *tt++ = val;
    }

    // the lists of questions, table questions and tables lie behind the files
    question_ptrs = (_qbank_info *) &tablemem[(fsizet + 7) & 0xFFFFFFF8];
    tq_ptrs = (_tabled_questions *) &question_ptrs[2560];
    table_ptrs = (_tables *) &tq_ptrs[1024];

    category = 0;
    table_num = 0;
    table_question_num = 0;
    tabmode = 0;

    // The file of tables. A line with a colon and a letter says what follows: T a table, Q questions, A to Y
    // questions of a category, Z the end. tabmode is 0 for questions, 1 for the first line of a table and 2 for
    // its other lines. A question belongs to the table that comes after it: table_num counts the tables that are
    // complete
    src_ptr = tablemem;
    data = fsizet;
    c = *src_ptr++;
    data--;
    while (data > 0) {
        if (c == '\n' || c == '\r') {
            c = *src_ptr++;
            data--;
        } else if (c == ':') {
            if (tabmode == 2) {
                tabmode = 0;
                table_num++;
            }
            c = *src_ptr++;
            data--;
            if (c >= 'A' && c <= 'Z') {
                lp = c - 'A';
                if (lp == 'T' - 'A') {
                    tabmode = 1;
                } else if (lp == 'Q' - 'A') {
                    tabmode = 0;
                    category = 99;
                } else if (lp < 'Z' - 'A') {
                    category = lp;
                } else {
                    data = 0;
                }
            }
            c = *src_ptr++;
            data--;
        } else {
            if (tabmode == 0) {
                minchars = 0;
                difficulty = 0;
                while (c == '>' || (c >= '0' && c <= '9')) {
                    if (c == '>') {
                        minchars = 255;
                    }
                    if (c >= '0' && c <= '9') {
                        difficulty *= 10;
                        difficulty += c - '0';
                    }

                    c = *src_ptr++;
                    data--;
                }
                if (difficulty > 255) {
                    difficulty = 255;
                }
                tq_ptrs[table_question_num].ptr = &src_ptr[-1];
                tq_ptrs[table_question_num].category = category;
                tq_ptrs[table_question_num].tableno = table_num;
                tq_ptrs[table_question_num].difficulty = difficulty;
                tq_ptrs[table_question_num].minchars = minchars;
                tq_ptrs[table_question_num].used = qgetrand() & 7;
                table_question_num++;
            } else if (tabmode == 1) {
                table_ptrs[table_num].ptr = &src_ptr[-1];
                table_ptrs[table_num].entries = 1;
                tabmode = 2;
            } else {
                table_ptrs[table_num].entries++;
            }
            while (c != '\r' && c != '\n' && data) {
                c = *src_ptr++;
                data--;
            }
        }
    }

    // The question bank. A question is a number for its difficulty, a letter for its category, a colon, and two
    // lines: the text and the answers. question_ptrs gets them in the order of their difficulty
    src_ptr = &lqmem[qstart];
    dest_ptr = qmem;

    num_questions = 0;

    category = 0;
    num_answers = 5;
    data = fsize - qstart;

    for (lp = 0; lp < 11; lp++) {
        num_q[lp] = 0;
    }

    difficulty = 0;
    while (data >= 4) {
        c = *src_ptr++;
        data--;
        if (c >= '0' && c <= '9') {
            difficulty *= 10;
            difficulty += c - '0';
            continue;
        }

        if (c == '\r' || c == '\n') {
            continue;
        } else if (c >= 'A' && c <= 'Z') {
            lp = c - 'A';
            if (lp < 'Z' - 'A') {
                category = lp;
            } else {
                data = 0;
            }
            c = *src_ptr++;
            data--;
            switch (c) {
            case ':':
                if (difficulty > 255) {
                    difficulty = 255;
                }
                for (lp3 = 0; lp3 < num_questions; lp3++) {
                    if (question_ptrs[lp3].difficulty > difficulty) {
                        for (lp4 = num_questions; lp4 >= lp3; lp4--) {
                            question_ptrs[lp4 + 1] = question_ptrs[lp4];
                        }
                        break;
                    }
                }
                question_ptrs[lp3].ptr = src_ptr;
                question_ptrs[lp3].category = category;
                question_ptrs[lp3].difficulty = difficulty;
                question_ptrs[lp3].pad = 0;
                num_questions++;

                num_q[category]++;
                difficulty = 0;

                if (num_questions == 2560) {
                    data = 0;
                } else {
                    lp = 2;
                    while (lp) {
                        c = *src_ptr++;
                        data--;
                        while (c != '\r') {
                            c = *src_ptr++;
                            data--;
                        }
                        lp--;
                    }
                }
            }
        } else {
            // nothing in this arm in the release
        }
    }

    // shares the 256 questions out among the categories, by the weights in btr and by how many there are of each
    ts = cats[0].num = num_q[0] * btr[0];
    ts += cats[1].num = num_q[1] * btr[1];
    ts += cats[2].num = num_q[2] * btr[2];
    ts += cats[3].num = num_q[3] * btr[3];
    ts += cats[4].num = num_q[4] * btr[4];
    ts += cats[5].num = num_q[5] * btr[5];
    ts += cats[6].num = num_q[6] * btr[6];
    ts += cats[7].num = num_q[7] * btr[7];
    ts += cats[8].num = num_q[8] * btr[8];
    ts += cats[9].num = num_q[9] * btr[9];
    ts += cats[10].num = num_q[10] * btr[10];

    err = 0;

    for (lp = 0; lp < 11; lp++) {
        qty = cats[lp].num * 256 + err;
        val = qty / ts;
        err = qty - val * ts;
        cats[lp].maxreal = num_q[lp];

        if (val > num_q[lp]) {
            err += (val - num_q[lp]) * ts;
            val = num_q[lp];
        }
        cats[lp].num = val;
    }
    if (err) {
        for (lp = 0; lp < 11; lp++) {
            qty = err;
            val = qty / ts;
            err = qty - val * ts;
            val += cats[lp].num;
            if (val > num_q[lp]) {
                err += (val - num_q[lp]) * ts;
                val = num_q[lp];
            }
            cats[lp].num = val;
        }
    }

    cats[0].start = 0;
    cats[0].done = 0;
    for (lp = 1; lp < 11; lp++) {
        cats[lp].start = cats[lp - 1].start + cats[lp - 1].num;
        cats[lp].done = 0;
    }

    // Chooses the 256 questions. err counts the tries for one question down from 0, and the longer it takes, the
    // wider the limits of the difficulty get. val is 9999 for a table question
    lp = 0;

    oq = ordered_questions;
    numq2 = num_questions;
    err = 0;
    realq = tableq = 0;
    while (lp < 256) {
        err--;
        minchars = 0;

        qty = qgetrand() * 256 + qgetrand();
        qty = qty * 11 / 65536;

        qn = qgetrand() * 256 + qgetrand();
        qn = qn * num_questions / 65536;

        if (oq) {
            if (numq2 <= oq + lp) {
                lp = 256;
                continue;
            } else {
                qn = 0;
            }
        }

        switch (err) {
        default:
            break;
        case -6:
            if (min_diff > qdiffs[tbl_pos * 4 + 1] - 8) {
                min_diff = qdiffs[tbl_pos * 4 + 1] - 8;
            }
            break;
        case -10:
            if (qdiffs[tbl_pos * 4 + 1] + 8 > max_diff) {
                max_diff = qdiffs[tbl_pos * 4 + 1] + 8;
            }
            break;
        case -12:
            if (min_diff > qdiffs[tbl_pos * 4 + 1] - 16) {
                min_diff = qdiffs[tbl_pos * 4 + 1] - 16;
            }
            break;
        case -14:
            if (qdiffs[tbl_pos * 4 + 1] + 16 > max_diff) {
                max_diff = qdiffs[tbl_pos * 4 + 1] + 16;
            }
            break;
        case -16:
            min_diff = 0;
            break;
        case -18:
            max_diff = 255;
            break;
        }

        if (min_diff < 0) {
            min_diff = 0;
        }
        if (max_diff > 255) {
            max_diff = 255;
        }

        if (cats[qty].maxreal == 0 && cats[qty].num - cats[qty].done > 0) {
            val = 9999;
            err = 0;
        } else if (oq) {
            val = 0;
            err = 0;
        } else if ((realq > tableq * 100 || num_questions == 0) && cats[qty].num - cats[qty].done > 0) {
            val = 9999;
            err = 0;
        } else if (num_questions && (cats[question_ptrs[qn].category].num - cats[question_ptrs[qn].category].done > 0
                || err < -40)) {
            if (question_ptrs[qn].difficulty >= min_diff && question_ptrs[qn].difficulty <= max_diff) {
                qty = question_ptrs[qn].category;
                val = 0;
                err = 0;
            }

            // looks through all the others
            if (err == -4 || (err < -6 && (err & 1))) {
                ttqn = qn;
                qn++;
                qn %= num_questions;
                while (qn != ttqn && err) {
                    if (cats[question_ptrs[qn].category].num - cats[question_ptrs[qn].category].done > 0
                            && question_ptrs[qn].difficulty >= min_diff
                            && question_ptrs[qn].difficulty <= max_diff) {
                        qty = question_ptrs[qn].category;
                        val = 0;
                        err = 0;
                    } else {
                        qn++;
                        qn %= num_questions;
                    }
                }
            }
        }

        if (err == 0) {
            if (val == 9999) {
                cats[10].done++;

                dest_ptr = insert_tabled_question(lp, dest_ptr, qty, table_question_num, min_diff, max_diff);
                tableq++;
            } else {
                cats[qty].done++;
                realq++;
                cats[question_ptrs[qn].category].maxreal--;
                src_ptr = question_ptrs[qn].ptr;

                // the text of the question, without control characters, quotes around it and spaces at its end. Two
                // quotes inside it stand for one
                thisq.category = question_ptrs[qn].category;
                thisq.answers = question_ptrs[qn].num_answers;

                thisq.text = dest_ptr;

                while (*src_ptr != '\r') {
                    c = *src_ptr++;
                    if (c == '"' && *src_ptr == '"') {
                        src_ptr++;
                    }
                    if (c >= ' ') {
                        *dest_ptr++ = c;
                    }
                }
                *dest_ptr++ = '\0';
                while (*src_ptr == '\r' || *src_ptr == '\n') {
                    src_ptr++;
                }
                if (*thisq.text == '"' && dest_ptr[-2] == '"') {
                    thisq.text++;
                    dest_ptr -= 2;
                    while (dest_ptr[-1] == ' ') {
                        dest_ptr--;
                    }
                }
                *dest_ptr++ = '\0';

                // The answers, with commas between them. quote_mode is 1 inside quotes, 2 at the end of an
                // answer and 3 at the end of the line. A > in front means that all letters of the answers count
                lp2 = 0;
                quote_mode = 0;

                while (quote_mode != 3) {
                    thisq.answer[lp2] = dest_ptr;
                    quote_mode = 0;
                    if (*src_ptr == '>') {
                        src_ptr++;
                        minchars = 255;
                    }
                    if (*src_ptr == ' ') {
                        while (*src_ptr == ' ') {
                            src_ptr++;
                        }
                    }
                    while (quote_mode < 2) {
                        c = *src_ptr++;
                        if (c == '"') {
                            if (quote_mode == 0) {
                                quote_mode = 1;
                                continue;
                            }

                            if (*src_ptr == '"') {
                                src_ptr++;
                                *dest_ptr++ = '"';
                            } else {
                                quote_mode = 0;
                            }
                            continue;
                        }
                        if (c == ',') {
                            if (quote_mode == 0) {
                                quote_mode = 2;
                                *dest_ptr++ = '\0';
                            } else {
                                *dest_ptr++ = ',';
                            }
                            continue;
                        }
                        if (c == '\r' || c == '\n') {
                            *dest_ptr++ = '\0';

                            quote_mode = 3;
                            continue;
                        }

                        if (c < ' ') {
                            continue;
                        }
                        *dest_ptr++ = c;
                    }
                    lp2++;
                }

                thisq.answers = lp2;

                if (minchars == 0) {
                    minchars = getminchars();
                }

                thisq.minchars = minchars;

                dest_ptr = compress_text(thisq.text, thisq.text);
                for (lp3 = 0; lp3 < thisq.answers; lp3++) {
                    qptr = thisq.answer[lp3];
                    thisq.answer[lp3] = dest_ptr;
                    dest_ptr = compress_text(qptr, dest_ptr);
                }

                question[lp].text = thisq.text;
                question[lp].answer[0] = thisq.answer[0] - thisq.text;
                question[lp].answer[1] = thisq.answer[1] - thisq.answer[0];
                question[lp].answer[2] = thisq.answer[2] - thisq.answer[1];
                question[lp].answer[3] = thisq.answer[3] - thisq.answer[2];
                question[lp].answer[4] = thisq.answer[4] - thisq.answer[3];
                question[lp].answers = thisq.answers;
                question[lp].category = thisq.category;
                question[lp].minchars = thisq.minchars;

                // no question comes twice
                for (lp3 = qn; lp3 < num_questions; lp3++) {
                    question_ptrs[lp3] = question_ptrs[lp3 + 1];
                }
                num_questions--;
            }

            lp++;
            // the next round
            tqn++;
            if (tqn == next_change) {
                tbl_pos++;
                tqn = 0;
                next_change = qdiffs[tbl_pos * 4];
                if (qgame_setting != 2) {
                    min_diff = qdiffs[tbl_pos * 4 + 1];
                    max_diff = qdiffs[tbl_pos * 4 + 2];
                }
                qdiffs[tbl_pos * 4 + 3] = lp;
            }
        }
    }

    // Shuffles the questions of each round
    if (ordered_questions == 0) {
        lp = lp3 = 0;
        tbl_pos = 0;
        next_change = qdiffs[0];
        max_diff = next_change;
        while (lp < 256) {
            lp2 = qgetrand() % next_change + lp3;
            if (lp2 != lp && lp2 < 256) {
                q = question[lp];
                question[lp] = question[lp2];
                question[lp2] = q;
            }
            lp++;
            max_diff--;
            if (max_diff == 0) {
                // BUG: tbl_pos still counts the round before, so each round is shuffled with the size of the
                // last one
                next_change = qdiffs[tbl_pos * 4];
                tbl_pos++;
                lp3 = lp;
                max_diff = next_change;
            }
        }
    }

    data = dest_ptr - qmem;
    return data;
}

/*
================
tabled_question_error

Stops the game: there is a mistake in a question of the tables
================
*/
void tabled_question_error(void)
{
    while (1) {
    }
}

/*
================
get_table_answer

Returns the line of a table with the given number
================
*/
unsigned char *get_table_answer(unsigned char *tptr, int choice)
{
    unsigned char c;

    if (choice == 0) {
        return tptr;
    }
    while (choice) {
        c = *tptr++;
        if (c == '\r' || c == '\n') {
            while (c == '\r' || c == '\n') {
                c = *tptr++;
            }
            choice--;
        }
    }
    return &tptr[-1];
}

/*
================
insert_table_answer

Copies a string of a table's line to dptr, without its quotes, and returns the end of it, behind the zero.
tptr is the line, str_no the number of the string, between commas.
================
*/
unsigned char *insert_table_answer(unsigned char *dptr, unsigned char *tptr, int str_no)
{
    int quote_mode;
    unsigned char c;
    unsigned char notcomma;
    unsigned char *p;

    p = dptr;    // not used

    // skips the strings in front of it
    quote_mode = 0;
    while (str_no) {
        notcomma = 1;
        while (notcomma) {
            c = *tptr++;
            if (c == '"') {
                if (quote_mode == 0) {
                    quote_mode = 1;
                    continue;
                }

                if (*tptr == '"') {
                    tptr++;
                } else {
                    quote_mode = 0;
                }
                continue;
            }
            if (c == ',') {
                if (quote_mode == 0) {
                    notcomma = 0;
                }
                continue;
            }
        }

        str_no--;
    }

    quote_mode = 0;
    notcomma = 1;

    while (notcomma) {
        c = *tptr++;
        if (c == '"') {
            if (quote_mode == 0) {
                quote_mode = 1;
                continue;
            }

            if (*tptr == '"') {
                tptr++;
                *dptr++ = '"';
            } else {
                quote_mode = 0;
            }
            continue;
        }
        if (c == ',') {
            if (quote_mode) {
                *dptr++ = c;
            } else {
                notcomma = 0;
                *dptr++ = '\0';
            }
            continue;
        }
        if (c == '\r' || c == '\n') {
            notcomma = 0;
            *dptr++ = '\0';
            continue;
        }

        if (c < ' ') {
            continue;
        }
        *dptr++ = c;
    }

    return dptr;
}

/*
================
get_eval_value

Returns the value of a string of a table's line: of all its digits together
================
*/
int get_eval_value(unsigned char *tptr, int str_no)
{
    int quote_mode;
    unsigned char c;
    unsigned char notcomma;
    int value;

    // skips the strings in front of it
    quote_mode = 0;
    value = 0;
    while (str_no) {
        notcomma = 1;
        while (notcomma) {
            c = *tptr++;
            if (c == '"') {
                if (quote_mode == 0) {
                    quote_mode = 1;
                    continue;
                }

                if (*tptr == '"') {
                    tptr++;
                } else {
                    quote_mode = 0;
                }
                continue;
            }
            if (c == ',') {
                if (quote_mode == 0) {
                    notcomma = 0;
                }
                continue;
            }
        }

        str_no--;
    }

    quote_mode = 0;
    notcomma = 1;

    while (notcomma) {
        c = *tptr++;
        if (c == '"') {
            if (quote_mode == 0) {
                quote_mode = 1;
                continue;
            }

            if (*tptr == '"') {
                tptr++;
            } else {
                quote_mode = 0;
            }
            continue;
        }
        if (c == ',') {
            switch (quote_mode) {
            case 0:
                notcomma = 0;
            }
            continue;
        }
        if (c == '\r' || c == '\n') {
            notcomma = 0;
            continue;
        }

        if (c >= '0' && c <= '9') {
            value *= 10;
            value += c - '0';
            continue;
        }
    }

    return value;
}

/*
================
determine_question_validation

Sets valid[n] for each string of a table's line that the text of the question uses. The text is what follows
the first comma of qptr, and $ with a digit stands for a string.
================
*/
void determine_question_validation(unsigned char *qptr, unsigned int *valid)
{
    unsigned char quote_mode;
    unsigned char notcomma;
    unsigned char c;

    while (*qptr != ',') {
        qptr++;
    }
    qptr++;

    quote_mode = 0;
    notcomma = 1;

    while (notcomma) {
        c = *qptr++;

        if (c == '"') {
            if (quote_mode == 0) {
                quote_mode = 1;
                continue;
            }

            if (*qptr == '"') {
                qptr++;
            } else {
                quote_mode = 0;
            }
            continue;
        }
        if (c == '\r' || c == '\n') {
            notcomma = 0;
        }
        if (c == ',') {
            if (quote_mode == 0) {
                notcomma = 0;
            } else {
                // nothing under this test in the release
            }

            continue;
        }
        if (c == '$') {
            c = *qptr++;
            valid[c - '1'] = 1;
            continue;
        }
    }
}

/*
================
determine_answer_validation

Writes the lengths of the strings of a table's line to valid, and 0 for those up to the eighth that the line
doesn't have
================
*/
void determine_answer_validation(unsigned char *qptr, unsigned int *valid)
{
    int cur_num;
    int cur_len;
    unsigned char quote_mode;
    unsigned char notcomma;
    unsigned char notlf;
    unsigned char c;

    quote_mode = 0;
    cur_num = 0;
    notlf = 1;

    while (notlf) {
        notcomma = 1;
        cur_len = 0;
        while (notcomma) {
            c = *qptr++;

            if (c == '"') {
                if (quote_mode == 0) {
                    quote_mode = 1;
                    continue;
                }

                if (*qptr == '"') {
                    cur_len++;
                    qptr++;
                } else {
                    quote_mode = 0;
                }
                continue;
            }
            if (c == '\r' || c == '\n') {
                notcomma = 0;
                notlf = 0;
                continue;
            }

            if (c == ',') {
                if (quote_mode == 0) {
                    notcomma = 0;
                } else {
                    // nothing under this test in the release
                }

                continue;
            }

            cur_len++;
        }
        valid[cur_num++] = cur_len;
    }
    while (cur_num < 8) {
        valid[cur_num++] = 0;
    }
}

/*
================
table_choose_answers

Chooses lines of a table for the answers: every rstep-th from rstart on, rsize at most, with as many of them
shuffled to the front as there are answers. Returns the number of lines in choices, and 0 when the table has
no more lines than answers.
================
*/
int table_choose_answers(unsigned char *choices, int rstart, int rsize, int rstep, int entries, int answers)
{
    int lp;
    int val;
    int ent;
    int num;

    ent = 0;
    lp = 0;

    val = 0;
    while (ent == 0) {
        choices[lp++] = rstart + val;
        val += rstep;
        if (entries <= val + rstart || val > rsize) {
            ent = lp;
            continue;
        }
    }

    if (answers >= entries) {
        return 0;
    }
    for (lp = 0; lp < answers; lp++) {
        val = choices[lp];
        num = qgetrand() % ent;
        choices[lp] = choices[num];
        choices[num] = val;
    }
    return ent;
}

/*
================
insert_number

Writes a number to dptr and returns the end, without a zero. With a currency in cmode, $, the pound sign or
the euro sign, num is in cents or pence. Amounts below 100 get a c, a p or " cents" behind them. From 100 on, dollars
and pounds have the sign in front, euros have it behind, and a comma in front of the cents.
================
*/
unsigned char *insert_number(unsigned char *dptr, int num, int cmode)
{
    int i;
    int j;
    int k;
    int l;

    k = 0;
    l = 100;
    i = num;
    while (i >= l) {
        l *= 100;
    }
    switch (cmode) {
    default:
        break;
    case '$':
        if (i >= 100) {
            *dptr++ = '$';
        }
        break;
    case 163:    // the pound sign
        if (i >= 100) {
            *dptr++ = 163;
        }
        break;
    case 128:    // the euro sign, which stands behind the number
        break;
    }
    while (l) {
        if (i >= l || k) {
            j = i / l;
            *dptr++ = j + '0';
            i -= j * l;
            k = 1;
        }
        l /= 10;
        if (l == 1) {
            k = 1;
        }
        if (l == 10 && cmode) {
            switch (cmode) {
            default:
                break;
            case '$':
                *dptr++ = '.';
                break;
            case 163:    // the pound sign
                *dptr++ = '.';
                break;
            case 128:    // the euro sign
                if (num >= 100) {
                    *dptr++ = ',';
                }
                break;
            }
        }
    }
    switch (cmode) {
    default:
        break;
    case '$':
        if (num < 100) {
            *dptr++ = 'c';
        }
        break;
    case 163:    // the pound sign
        if (num < 100) {
            *dptr++ = 'p';
        }
        break;
    case 128:    // the euro sign
        if (num < 100) {
            *dptr++ = ' ';
            *dptr++ = 'c';
            *dptr++ = 'e';
            *dptr++ = 'n';
            *dptr++ = 't';
            *dptr++ = 's';
        } else {
            *dptr++ = 128;
        }
        break;
    }
    return dptr;
}

/*
================
insert_tabled_question

Makes a question out of the tables, chosen at random, with its answers, and packs it as number qn. Returns the
end of the packed text. category and the two limits of the difficulty aren't used.

What stands in front of the question's text says how it is made: the comments below have the letters.
================
*/
unsigned char *insert_tabled_question(int qn, unsigned char *dptr, int category, int num_questions, int min_diff,
        int max_diff)
{
    int usedmax;
    int minchars;
    unsigned char *qptr;
    unsigned char *tptr;
    unsigned char *a_ptrs[5];
    unsigned char *tmp;
    int evals[5];
    int qtys[5];
    int cmode;
    int lp;
    int lp2;
    int val;
    int num;
    int entries;
    int answers;
    unsigned char choices[256];
    unsigned char c;
    unsigned char d;
    unsigned char quote_mode;
    unsigned char notcomma;
    unsigned char achoices[8];
    unsigned char cur_choice;
    unsigned int validation_data[9];
    unsigned int answer_data[9];
    unsigned char invalid;
    int ans_string;
    int eval_string;
    int eval_entry;
    int eval_mode;
    int ans_mode;
    int cqn;
    int num1;
    int num2;
    int num3;
    int num_calcs;
    int currency_mode;
    int base_calc;
    int rstart;
    int rsize;
    int rstep;

    minchars = 0;
    cur_choice = 0;
    usedmax = 0;

    cqn = (qgetrand() * num_questions) >> 8;

    cmode = 0;

    invalid = 1;
    num_calcs = 0;
    currency_mode = 0;
    base_calc = 0;
    while (invalid) {
        qptr = tq_ptrs[cqn].ptr;

        // every question is good enough. The rest of the loop, which tries the next one, is never reached
        invalid = 0;
        continue;

        cqn++;
        if (cqn == num_questions) {
            cqn = 0;
            usedmax++;
        }
    }

    tq_ptrs[cqn].used++;

    if (tq_ptrs[cqn].minchars) {
        minchars = tq_ptrs[cqn].minchars;
    }

    qptr = tq_ptrs[cqn].ptr;
    tptr = table_ptrs[tq_ptrs[cqn].tableno].ptr;
    entries = table_ptrs[tq_ptrs[cqn].tableno].entries;

    rstart = 0;
    rsize = entries;
    rstep = 1;

    thisq.text = dptr;

    for (lp = 0; lp < 8; lp++) {
        achoices[lp] = 0;
    }

    // C: a question to calculate. Then the signs, a currency and the number of terms
    c = *qptr++;
    if (c == 'C') {
        c = *qptr++;
        while (c < '0' || c > '9') {
            if (c == '-' || c == '+') {
                cmode *= 2;
                if (c == '-') {
                    cmode++;
                }
            } else {
                currency_mode = c;
            }
            c = *qptr++;
        }
        num_calcs = c - '0';
        c = *qptr++;
    }
    // {}: which of the chosen lines the text uses, in its order
    if (c == '{') {
        lp = 0;
        while (c != '}' && lp < 8) {
            c = *qptr++;
            if (c >= '0' && c <= '9') {
                achoices[lp] = c - '0';
                lp++;
            }
        }
        c = *qptr++;
    }
    // R: the lines of the table to choose from: the first one, how many, and the step
    if (c == 'R') {
        c = *qptr++;
        while (c != '-' && c != ':') {
            rstart *= 10;
            rstart += c - '0';
            c = *qptr++;
        }
        if (c != ':') {
            rsize = 0;
            c = *qptr++;
            while (c != '-' && c != ':') {
                rsize *= 10;
                rsize += c - '0';
                c = *qptr++;
            }
            if (entries <= rsize + rstart) {
                rsize = entries - (rstart + 1);
            }
            if (c != ':') {
                rstep = 0;
                c = *qptr++;
                while (c != '-' && c != ':') {
                    rstep *= 10;
                    rstep += c - '0';
                    c = *qptr++;
                }
            }
        }

        c = *qptr++;
    }

    // L and H: the right answer is the one with the lowest or highest value, or the second and so on. M: any
    // line. TF and YN: true or false, yes or no. The number of answers and the string with the answer follow
    if (c == 'L' || c == 'H') {
        eval_mode = 0;
        if (c == 'H') {
            eval_mode = 1;
        }
        c = *qptr++;
        eval_entry = c - '1';
        qptr++;
        c = *qptr++;
        eval_string = c - '1';
        qptr++;
        c = *qptr++;
        answers = c - '0';
        c = *qptr++;
        if (c == '$') {
            c = *qptr++;
            ans_string = c - '1';
        } else {
            tabled_question_error();
        }

        entries = table_choose_answers(choices, rstart, rsize, rstep, entries, answers);

        for (lp = 0; lp < 9; lp++) {
            validation_data[lp] = 0;
        }
        determine_question_validation(qptr, validation_data);
        validation_data[ans_string] = 1;
        validation_data[eval_string] = 1;
        invalid = 1;

        for (lp = 0; lp < answers; lp++) {
            a_ptrs[lp] = get_table_answer(tptr, choices[lp]);
            determine_answer_validation(a_ptrs[lp], answer_data);
            invalid = 0;    // so the check for empty strings below is never made

            while (invalid) {
                for (lp2 = 0; lp2 < 9; lp2++) {
                    if (validation_data[lp2] && answer_data[lp2] == 0) {
                        invalid = 1;
                    }
                }
                if (invalid) {
                    val = choices[lp];
                    num = answers + qgetrand() % (entries - answers);
                    choices[lp] = choices[num];
                    choices[num] = val;
                    a_ptrs[lp] = get_table_answer(tptr, choices[lp]);
                    determine_answer_validation(a_ptrs[lp], answer_data);
                }
            }
            evals[lp] = get_eval_value(a_ptrs[lp], eval_string);
        }

        // sorts the answers by value and puts the right one to the front
        for (lp = 0; lp < answers - 1; lp++) {
            for (lp2 = lp + 1; lp2 < answers; lp2++) {
                if ((evals[lp2] < evals[lp] && eval_mode == 0) || (evals[lp2] > evals[lp] && eval_mode)) {
                    val = evals[lp2];
                    evals[lp2] = evals[lp];
                    evals[lp] = val;
                    val = choices[lp2];
                    choices[lp2] = choices[lp];
                    choices[lp] = val;
                    tmp = a_ptrs[lp2];
                    a_ptrs[lp2] = a_ptrs[lp];
                    a_ptrs[lp] = tmp;
                }
            }
        }

        if (eval_entry) {
            val = evals[eval_entry];
            evals[eval_entry] = evals[0];
            evals[0] = val;
            val = choices[eval_entry];
            choices[eval_entry] = choices[0];
            choices[0] = val;
            tmp = a_ptrs[eval_entry];
            a_ptrs[eval_entry] = a_ptrs[0];
            a_ptrs[0] = tmp;
        }

        ans_mode = 0;
    } else if (c == 'M') {
        c = *qptr++;
        answers = c - '0';
        c = *qptr++;
        if (c == '$') {
            c = *qptr++;
            eval_string = ans_string = c - '1';
        } else {
            tabled_question_error();
        }

        entries = table_choose_answers(choices, rstart, rsize, rstep, entries, answers);

        for (lp = 0; lp < 9; lp++) {
            validation_data[lp] = 0;
        }
        determine_question_validation(qptr, validation_data);
        validation_data[ans_string] = 1;
        invalid = 1;
        while (invalid) {
            a_ptrs[0] = get_table_answer(tptr, choices[0]);
            determine_answer_validation(a_ptrs[0], answer_data);

            invalid = 0;
            for (lp = 0; lp < 9; lp++) {
                if (validation_data[lp] && answer_data[lp] == 0) {
                    invalid = 1;
                }
            }
            if (invalid) {
                val = choices[0];
                num = answers + qgetrand() % (entries - answers);
                choices[0] = choices[num];
                choices[num] = val;
            }
        }

        evals[0] = get_eval_value(a_ptrs[0], eval_string);

        for (lp = 1; lp < answers; lp++) {
            a_ptrs[lp] = get_table_answer(tptr, choices[lp]);
            determine_answer_validation(a_ptrs[lp], answer_data);
            while (answer_data[ans_string] == 0) {
                val = choices[lp];
                num = answers + qgetrand() % (entries - answers);
                choices[lp] = choices[num];
                choices[num] = val;
                a_ptrs[lp] = get_table_answer(tptr, choices[lp]);
                determine_answer_validation(a_ptrs[lp], answer_data);
            }
            evals[lp] = get_eval_value(a_ptrs[lp], eval_string);
        }

        ans_mode = 0;
    } else if (c == 'T' || c == 'Y') {
        d = *qptr++;
        if ((c == 'T' && d == 'F') || (c == 'Y' && d == 'N')) {
            ans_mode = 1;
            if (c == 'Y') {
                ans_mode = 2;
            }
            answers = 2;

            entries = table_choose_answers(choices, rstart, rsize, rstep, entries, answers);

            if (qgetrand() & 0x80) {
                achoices[1] = 1;
            }
            for (lp = 0; lp < 9; lp++) {
                validation_data[lp] = 0;
            }
            determine_question_validation(qptr, validation_data);

            for (lp = 0; lp < answers; lp++) {
                a_ptrs[lp] = get_table_answer(tptr, choices[lp]);
                determine_answer_validation(a_ptrs[lp], answer_data);
                invalid = 0;    // so the check for empty strings below is never made

                while (invalid) {
                    for (lp2 = 0; lp2 < 9; lp2++) {
                        if (validation_data[lp2] && answer_data[lp2] == 0) {
                            invalid = 1;
                        }
                    }
                    if (invalid) {
                        val = choices[lp];
                        num = answers + qgetrand() % (entries - answers);
                        choices[lp] = choices[num];
                        choices[num] = val;
                        a_ptrs[lp] = get_table_answer(tptr, choices[lp]);
                        determine_answer_validation(a_ptrs[lp], answer_data);
                    }
                }
            }
        } else {
            // nothing in this arm in the release
        }
    }

    // The text of the question. In it, $ and a digit stand for a string of the line that is asked for, ~ and a
    // digit for that of a random line, ^ and a number for the first term of the sum, and %a:b:c% for a random
    // number: a plus less than b times c
    while (*qptr != ',') {
        qptr++;
    }
    qptr++;

    quote_mode = 0;
    notcomma = 1;

    while (notcomma) {
        c = *qptr++;

        if (c == '"') {
            if (quote_mode == 0) {
                quote_mode = 1;
                continue;
            }

            if (*qptr == '"') {
                qptr++;
                *dptr++ = '"';
            } else {
                quote_mode = 0;
            }
            continue;
        }
        if (c == '\r' || c == '\n') {
            *dptr++ = '\0';
            notcomma = 0;
        }
        if (c == ',') {
            if (quote_mode == 0) {
                *dptr++ = '\0';
                notcomma = 0;
            } else {
                *dptr++ = c;
            }
            continue;
        }
        if (c == '$') {
            c = *qptr++;
            dptr = insert_table_answer(dptr, a_ptrs[achoices[cur_choice++]], c - '1');
            dptr--;
            continue;
        }

        if (c == '~') {
            c = *qptr++;
            num1 = qgetrand() % answers;
            dptr = insert_table_answer(dptr, a_ptrs[num1], c - '1');
            dptr--;
            evals[achoices[cur_choice++]] = get_eval_value(a_ptrs[num1], eval_string);
            continue;
        }

        if (c == '^') {
            base_calc = 0;
            c = *qptr++;
            while (c != ':') {
                base_calc *= 10;
                base_calc += c - '0';
                c = *qptr++;
            }
            continue;
        }
        if (c == '%') {
            num1 = 0;
            num2 = 0;
            num3 = 0;
            c = *qptr++;
            while (c != ':') {
                num1 *= 10;
                num1 += c - '0';
                c = *qptr++;
            }
            c = *qptr++;
            while (c != ':') {
                num2 *= 10;
                num2 += c - '0';
                c = *qptr++;
            }
            c = *qptr++;
            while (c != '%') {
                num3 *= 10;
                num3 += c - '0';
                c = *qptr++;
            }

            qtys[achoices[cur_choice]] = num1 + qgetrand() % num2 * num3;

            dptr = insert_number(dptr, qtys[achoices[cur_choice]], 0);
            continue;
        }

        if (c < ' ') {
            continue;
        }
        *dptr++ = c;
    }

    thisq.minchars = 0;
    thisq.answers = answers;

    thisq.category = 10;

    // The answers. For a sum these are the result, with two terms the result of mixing them up, and random
    // numbers near the result
    if (num_calcs) {
        num1 = base_calc;
        for (lp = 0; lp < num_calcs; lp++) {
            if (cmode & 1) {
                num1 -= evals[lp] * qtys[lp];
            } else {
                num1 += evals[lp] * qtys[lp];
            }
            cmode /= 2;
        }
        lp = 1;
        if (num_calcs >= 2 && base_calc == 0) {
            num2 = evals[0] * qtys[1] + evals[1] * qtys[0];
            if (num2 != num1) {
                qtys[1] = num2;
                lp = 2;
            }
        }
        qtys[0] = num1;

        if (num1 % 10 == 0) {
            if (num1 % 50 == 0) {
                if (num1 % 100 == 0) {
                    num3 = 50;
                } else {
                    num3 = 25;
                }
            } else {
                num3 = 5;
            }
        } else {
            num3 = 1;
        }

        num2 = num1 / num3;
        while (num2 < 10 && num3 >= 2) {
            num3 /= 5;
            if (num3 == 0) {
                num3 = 1;
            }
            num2 = num1 / num3;
        }

        num1 /= 2;
        if (num2 < 3) {
            num2 = 3;
        }
        while (lp < answers) {
            qtys[lp] = num1 + qgetrand() % num2 * num3;
            for (lp2 = 0; lp2 < lp; lp2++) {
                if (qtys[lp2] == qtys[lp]) {
                    lp2 = 999;    // there already: tries again
                }
            }
            if (lp2 < 100) {
                lp++;
            }
        }
        for (lp = 0; lp < answers; lp++) {
            thisq.answer[lp] = dptr;
            dptr = insert_number(dptr, qtys[lp], currency_mode);
            *dptr++ = '\0';
        }
    } else {
        switch (ans_mode) {
        default:
            break;
        case 0:
            for (lp = 0; lp < answers; lp++) {
                thisq.answer[lp] = dptr;
                dptr = insert_table_answer(dptr, a_ptrs[lp], ans_string);
            }
            break;
        case 1:
        case 2:
            minchars = 255;
            tptr = table_ptrs[0].ptr;    // the first table has the words for true, false, yes and no

            a_ptrs[0] = get_table_answer(tptr, ans_mode - 1);
            thisq.answer[achoices[1]] = dptr;
            dptr = insert_table_answer(dptr, a_ptrs[0], 0);
            thisq.answer[1 - achoices[1]] = dptr;
            dptr = insert_table_answer(dptr, a_ptrs[0], 1);
            break;
        }
    }

    if (minchars == 0) {
        minchars = getminchars();
    }

    thisq.minchars = minchars;

    // the same as at the end of wl_load_questions_all
    dptr = compress_text(thisq.text, thisq.text);
    for (lp = 0; lp < answers; lp++) {
        qptr = thisq.answer[lp];
        thisq.answer[lp] = dptr;
        dptr = compress_text(qptr, dptr);
    }

    lp = qn;

    question[lp].text = thisq.text;
    question[lp].answer[0] = thisq.answer[0] - thisq.text;
    question[lp].answer[1] = thisq.answer[1] - thisq.answer[0];
    question[lp].answer[2] = thisq.answer[2] - thisq.answer[1];
    question[lp].answer[3] = thisq.answer[3] - thisq.answer[2];
    question[lp].answer[4] = thisq.answer[4] - thisq.answer[3];
    question[lp].answers = thisq.answers;
    question[lp].category = thisq.category;
    question[lp].minchars = thisq.minchars;

    return dptr;
}

/*
================
Load_Question_Bank

Loads the questions for a game. The numbers are the weights of the categories, and none counts less than 1.
================
*/
void Load_Question_Bank(char *ptr, int leisure, int science, int arts, int nature, int literature, int history,
        int places, int sport, int people, int entertainment)
{
    int cats[12];
    int k;

    if (leisure <= 0) {
        leisure = 1;
    }
    if (science <= 0) {
        science = 1;
    }
    if (arts <= 0) {
        arts = 1;
    }
    if (nature <= 0) {
        nature = 1;
    }
    if (literature <= 0) {
        literature = 1;
    }
    if (history <= 0) {
        history = 1;
    }
    if (places <= 0) {
        places = 1;
    }
    if (sport <= 0) {
        sport = 1;
    }
    if (people <= 0) {
        people = 1;
    }
    if (entertainment <= 0) {
        entertainment = 1;
    }
    // the questions from the tables, category 10, get the average
    k = cats[0] = leisure;
    k += cats[1] = science;
    k += cats[2] = arts;
    k += cats[3] = nature;
    k += cats[4] = literature;
    k += cats[5] = history;
    k += cats[6] = places;
    k += cats[7] = sport;
    k += cats[8] = people;
    k += cats[9] = entertainment;
    cats[10] = k / 10;
    wl_load_questions_all(ptr, cats);
}

/*
================
wl_load_questions

Does nothing
================
*/
int wl_load_questions(unsigned char *ptr)
{
    return 0;
}

/*
================
get_question

Unpacks the next question of a round into question_text and question_answers, with the answers shuffled, and
returns its number. correct_answer, question_category and question_letters belong to it. In mode 2 there are
only two answers.
================
*/
int get_question(int round)
{
    int lp;
    int lp2;
    int lp3;
    int order[5];
    unsigned char *sptr;

    if (round < 0) {
        round = 0;
    }
    question_num++;
    question_num %= 256;
    if (qdiffs[round * 4 + 3] > question_num) {
        question_num = qdiffs[round * 4 + 3];
    }
    decompress_text(question[question_num].text, question_text);

    num_answers = question[question_num].answers;
    if (qgame_setting == 2) {
        num_answers = 2;
        question[question_num].answers = 2;
        question[question_num].minchars = 255;
    }

    // shuffles the answers. The right one is number 0 in the question
    for (lp = 0; lp < num_answers; lp++) {
        order[lp] = lp;
    }

    for (lp = 0; lp < num_answers; lp++) {
        lp3 = qgetrand() % num_answers;
        if (lp3 != lp) {
            lp2 = order[lp];
            order[lp] = order[lp3];
            order[lp3] = lp2;
        }
    }

    correct_answer = 0;

    sptr = question[question_num].text;
    for (lp = 0, lp2 = 0; lp2 < num_answers; lp2++) {
        sptr = &sptr[question[question_num].answer[lp2]];
        while (question_text[lp]) {
            lp++;
        }
        lp++;
        question_answers[order[lp2]] = &question_text[lp];
        decompress_text(sptr, &question_text[lp]);
    }

    correct_answer = order[0];
    question_category = question[question_num].category;
    question_letters = question[question_num].minchars;
    if (question_letters == 0) {
        question_letters++;
    }
    if (question_letters == 255) {
        question_letters = 9999;
    }
    return question_num;
}

/*
================
set_question_mode

Sets the difficulty, 0 to 2. In mode 2 a question has two answers.
================
*/
void set_question_mode(int mode)
{
    qgame_setting = mode;
    if (qgame_setting < 0) {
        qgame_setting = 0;
    }
    if (qgame_setting > 2) {
        qgame_setting = 2;
    }
}
