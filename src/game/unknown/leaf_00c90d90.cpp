/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a line of text kept and split at its spaces into at most
 * 32 words, the spaces written over with the end of a string; the words and
 * their count cleared when it is made (0x504 bytes) */
struct Words00c90d90 { /* derived name */

    Words00c90d90() : items(), count(0) {}

    char line[0x400];
    char *items[32];
    int count;
};

/* derived name: a script argument (a number or a string) read as a matrix of
 * sixteen numbers in one line, row by row; anything else, or a line of
 * another count of words, leaves the matrix as it is (FUN_013ca090) */
// NONMATCHING: 218 instructions against 229: the word's scan tests its end and its space
// as one (`or cl, 0x20`) where the base keeps two exits (al 0 and 0x20 known after each), and the
// unreadable index's path shares the cleared words with the null string's here (the base clears
// them in each)
void FUN_00c90d90(ArgumentReader00c8c290 *reader, float *matrix)
{
    HksObject *value;
    if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
        return;
    const int type = value->type & 0xf;
    if (type != 3 && type != 4)
        return;
    const char *text = stringAtUnchecked(reader->state, reader->index);
    Words00c90d90 words;
    if (!text)
        return;
    strcpy(words.line, text);
    char *p = words.line;
    char c = *p;
    while (c) {
        if (c == ' ') {
            *p = '\0';
            c = *++p;
            continue;
        }
        words.items[words.count++] = p;
        while ((c = *p) != '\0') {
            if (c == ' ')
                break;
            ++p;
        }
        if (words.count == 32)
            break;
    }
    *p = '\0';
    if (words.count != 16)
        return;
    for (int row = 0; row < 4; ++row) {
        matrix[row * 4 + 0] = atof(words.items[row * 4 + 0]);
        matrix[row * 4 + 1] = atof(words.items[row * 4 + 1]);
        matrix[row * 4 + 2] = atof(words.items[row * 4 + 2]);
        matrix[row * 4 + 3] = atof(words.items[row * 4 + 3]);
    }
}
