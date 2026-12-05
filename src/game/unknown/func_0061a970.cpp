/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0061a970 is this file's static initializer, func_008503c0.cpp's
 * twin. It builds the vector constants of tlg_game_vector.h into the file's own
 * copies (config/header_statics.base.txt), then 2 names from strings, in this
 * order, each registered with Name's destructor (0x1331800), then a pair of
 * the file's own: a word 0xffffff00 and a float 1 (one 8-byte store). What reads
 * it is not traced. */

/* derived name: a word and a float, set by its constructor */
struct Pair0061a970 { /* derived name */

    Pair0061a970(u32 word_, float value_) : word(word_), value(value_) {}

    u32 word;    /* +0x0 */
    float value; /* +0x4 */
};

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_580f2d0(D_15cb5dd, false);
Name D_580f2d4(D_15cb5e6, false);
static const Pair0061a970 D_580f18c(0xffffff00, 1.0f);
