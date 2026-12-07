/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_libc.h"
#include "tlg_game_object0136a700.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived name: the w axis of func_00751590.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_58171b0;

/* derived name: the records reset, the block at +0x2e0 cleared (one memset:
 * the base's overlapping 32-byte stores at +0x2e0, +0x300 and +0x318), the
 * reference emptied, the points the w axis and the arrays emptied */
void Object0136a700::reset()
{
    record0.reset();
    recordC0.reset();
    memset(cleared2e0, 0, sizeof(cleared2e0));
    unknown338 = -1;
    unknown33c = -1;
    unknown340 = 0;
    unknown344 = 0;
    unknown348 = 0;
    held350.clear();
    point370.set(D_58171b0);
    point380.set(D_58171b0);
    point390.set(D_58171b0);
    record3a0.reset();
    record3a0.unknown6c = 0;
    record410.reset();
    record480.reset();
    record480.unknown6c = 0;
    unknown4f0 = 0;
    unknown4f4 = 0;
    unknown4f8 = 0;
    unknown500 = 0;
    point510.set(D_58171b0);
    unknown520 = 0;
    unknown530 = 0.0f;
    distance534 = FLT_MAX;
    held538.clear(0);
    names550.clear(0);
}
