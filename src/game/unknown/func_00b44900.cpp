/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_pair0061a970.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b44900 is this file's static initializer, func_0083c230.cpp's
 * twin with func_0061a970.cpp's pair. It builds the vector constants of
 * tlg_game_vector.h into the file's own copies (config/header_statics.base.txt),
 * the file's own pair (word 0xffffff00, float 1: one 8-byte store among the
 * vector stores, before the first call), then 2 names from strings, in this
 * order, each registered with Name's destructor (0x1331800). */

extern const char D_15ad51f[14];
extern const char D_15ad52d[17];

static const Pair0061a970 D_5833804(0xffffff00, 1.0f);
Name D_58337fc(D_15ad51f);
Name D_5833800(D_15ad52d);
