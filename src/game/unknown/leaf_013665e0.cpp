/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record013665e0.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_007253f0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_5816ca0;

/* derived name: the record emptied, its vectors the w axis: each from both
 * 64-bit halves of the axis, read again for every vector, as four words
 * (0x1366610 on) */
void Record013665e0::reset()
{
    state = 0;
    bodyMessages.clear();
    objectMessages.clear();
    shapePosition = Float4(D_5816ca0);
    shapeRotation = Float4(D_5816ca0);
    unknown60 = Float4A(D_5816ca0);
    unknown70 = Float4A(D_5816ca0);
    unknown80 = Float4A(D_5816ca0);
    unknown90 = Float4A(D_5816ca0);
    unknowna0 = Float4A(D_5816ca0);
    unknownb0 = Float4A(D_5816ca0);
    unknownc0 = Float4A(D_5816ca0);
    fallFrom = Float4A(D_5816ca0);
    fallTo = Float4A(D_5816ca0);
    unknownf0 = Float4A(D_5816ca0);
    unknown100 = Float4A(D_5816ca0);
    unknown110 = Float4A(D_5816ca0);
    unknown120 = 0;
    unknown130 = Float4A(D_5816ca0);
    unknown140 = Float4A(D_5816ca0);
    unknown150 = 0;
}
