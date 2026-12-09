/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_words00c90d90.h"

/* derived name: a script argument (a number or a string) read as a matrix of
 * sixteen numbers in one line, row by row; anything else, or a line of
 * another count of words, leaves the matrix as it is (FUN_013ca090) */
// NONMATCHING: 70/229, 854 bytes for 934 in a mini with words_00c90d90.cpp (round 1693E, 1 compile): the
// line's split is the base's now, instruction for instruction (Words00c90d90::split, 62 lines in a row to
// 0xc90e8b). Left, not opened this round: the unreadable index's path shares the cleared words with the
// null string's here (the base clears them in each), and from 0xc90e8b on the registers (the state in rax
// and the index in rcx in the base, rcx and rdx here).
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
    words.split(text);
    if (words.count != 16)
        return;
    for (int row = 0; row < 4; ++row) {
        matrix[row * 4 + 0] = atof(words.items[row * 4 + 0]);
        matrix[row * 4 + 1] = atof(words.items[row * 4 + 1]);
        matrix[row * 4 + 2] = atof(words.items[row * 4 + 2]);
        matrix[row * 4 + 3] = atof(words.items[row * 4 + 3]);
    }
}
