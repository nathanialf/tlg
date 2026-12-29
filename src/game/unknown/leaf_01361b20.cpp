/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_record01361b20.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_5814c80;

/* derived name: the record emptied, its points the w axis and its
 * distances the largest float */
void Record01361b20::reset()
{
    state0 = 0;
    held8.clear();
    held10.clear();
    point20 = Float4A(D_5814c80);
    distance30 = FLT_MAX;
    point40 = Float4A(D_5814c80);
    point50 = Float4A(D_5814c80);
    distance60 = FLT_MAX;
    range64 = Range01361b20(FLT_MAX, FLT_MAX);
    name6c.release();
    name70.release();
}
