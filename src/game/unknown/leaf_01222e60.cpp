/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013e7030.h"

/* derived names: a level from the object at +0x2b0 of the owner at +0x8,
 * chosen by the mode at +0x78 (0 the value at +0x298, 1 seven tenths of the
 * value at +0x260 and three of +0x298, 2 the value at +0x260, otherwise 0; 1
 * whenever the flag at +0x176c is set), weighted by the sine ease in and out
 * of the timer's progress (its two floats at +0x18 and +0x1c multiplied).
 * Called twice by FUN_012231b0. The types beyond the widths are not traced. */
struct Levels01222e60 { /* derived name */
    u8 unknown0[0x260];
    float unknown260; /* +0x260 */
    u8 unknown264[0x34];
    float unknown298; /* +0x298 */
    u8 unknown29c[0x14d0];
    int full; /* +0x176c: the level 1 when set */
};

struct Owner01222e60 { /* derived name */
    u8 unknown0[0x2b0];
    Levels01222e60 *levels; /* +0x2b0 */
};

struct Timer01222e60 { /* derived name */
    u8 unknown0[0x18];
    float unknown18; /* +0x18 */
    float unknown1c; /* +0x1c */
};

struct Object01222e60 { /* derived name */
    u8 unknown0[0x8];
    Owner01222e60 *owner; /* +0x8 */
    u8 unknown10[0x68];
    int mode; /* +0x78 */
    u8 unknown7c[0x4];
    Timer01222e60 *timer; /* +0x80 */
};

/* derived name: the sine ease in over the first half and out over the second */
static inline float easeInOutSine(float x)
{
    if (x < 0.5f)
        return fade013e7030::easeInSine(x * 2.0f) * 0.5f;
    return fade013e7030::easeOutSine((x - 0.5f) * 2.0f) * 0.5f + 0.5f;
}

// NONMATCHING: 330 against 324 bytes (3 compiles). The +0x260 read before the switch gives the base's entry and
// compare order (2, then 1, then 0); the base also reads +0x298 once, after the test of 2 and before the test of 1,
// for both case 1 and case 0 (`vmovaps xmm3, xmm0` in case 0), where this build reads it in each case. Both values
// read before the switch (compile 2) lower the switch differently (0 tested first, +0x298 read first). The ease
// itself and the timer's product are the base's.
float FUN_01222e60(const Object01222e60 *self) /* derived name */
{
    const Levels01222e60 *levels = self->owner->levels;
    const float first = levels->unknown260;
    float level;
    switch (self->mode) {
    case 0:
        level = levels->unknown298;
        break;
    case 1:
        level = first * 0.7f + levels->unknown298 * 0.3f;
        break;
    case 2:
        level = first;
        break;
    default:
        level = 0.0f;
        break;
    }
    if (levels->full)
        level = 1.0f;
    const Timer01222e60 *timer = self->timer;
    return easeInOutSine(timer->unknown18 * timer->unknown1c) * level;
}
