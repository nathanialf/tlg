/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_record013628a0.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_5814c80;

/* derived name: the record emptied, its points the w axis, its distances
 * the largest float and its indices -1 */
void Record013628a0::reset()
{
    state0 = 0;
    held8.clear();
    distance10 = FLT_MAX;
    point20 = Float4A(D_5814c80);
    point30 = Float4A(D_5814c80);
    distance40 = FLT_MAX;
    point50 = Float4A(D_5814c80);
    point60 = Float4A(D_5814c80);
    held70.clear();
    held78.clear();
    index80 = -1;
    for (int i = 0; i < 8; ++i)
        unknown90[i] = 0.0f;
    unknownb0 = 0;
    indexb4 = -1;
    indexf0 = -1;
    unknownf4 = 0;
    unknownf8 = 0.0f;
}
