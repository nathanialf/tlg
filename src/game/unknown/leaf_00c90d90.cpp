/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_words00c90d90.h"

/* derived name: a script argument (a number or a string) read as a matrix of
 * sixteen numbers in one line, row by row; anything else, or a line of
 * another count of words, leaves the matrix as it is (FUN_013ca090) */
void FUN_00c90d90(ArgumentReader00c8c290 *reader, float *matrix)
{
    HksObject *value;
    if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
        return;
    const int type = value->type & 0xf;
    if (type != 3 && type != 4)
        return;
    Words00c90d90 words(stringAtUnchecked(reader->state, reader->index));
    if (words.count != 16)
        return;
    for (int row = 0; row < 4; ++row) {
        matrix[row * 4 + 0] = atof(words.items[row * 4 + 0]);
        matrix[row * 4 + 1] = atof(words.items[row * 4 + 1]);
        matrix[row * 4 + 2] = atof(words.items[row * 4 + 2]);
        matrix[row * 4 + 3] = atof(words.items[row * 4 + 3]);
    }
}
