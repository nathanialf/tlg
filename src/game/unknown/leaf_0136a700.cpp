/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_libc.h"
#include "tlg_game_object0136a700.h"

/* derived name: the w axis of func_00751590.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_58171b0;

/* derived name: the records reset, the block at +0x2e0 cleared (one memset:
 * the base's overlapping 32-byte stores at +0x2e0, +0x300 and +0x318), the
 * reference emptied, the points the w axis and the arrays emptied */
// NONMATCHING: the two records' resets now resolve (rows 0x1364660 and 0x1364830 renamed as those members,
// round 1023E), and every instruction to the w axis' stores is the base's; but held538.clear(0) is held in line
// here (882 bytes against 584, r12/r13 saved), where the base calls 0x138c8d0, the array of counted references'
// clear(unsigned) compiled once. Lead: an `extern template` of that clear beside the append's in
// tlg_game_object0134f620.h (117 users: a supervisor's header change, the calls of 0x138c8d0 counted first).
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
