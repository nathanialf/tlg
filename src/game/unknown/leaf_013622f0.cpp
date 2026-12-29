/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_record013622f0.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_5814c80;

/* derived name: the record emptied (called from 6 functions); the base's
 * one 8-byte store of the range is the build's merge of the two floats */
void Record013622f0::reset()
{
    state0 = 0;
    held8.clear();
    extent20[0] = FLT_MAX;
    extent20[1] = FLT_MAX;
    extent20[2] = FLT_MAX;
    extent20[3] = 0.0f;
    point10 = Float4A(D_5814c80);
    name30.release();
    near34 = 0.0f;
    far38 = FLT_MAX;
    point40 = Float4A(D_5814c80);
}
