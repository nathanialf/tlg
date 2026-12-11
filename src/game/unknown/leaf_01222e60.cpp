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

/* Both values are read before the mode's tests and the tests run 2, 1, then
 * the last arm a select: the row FUN_00f66cb0's form (leaf_00f66e00.cpp),
 * this function its twin over another model. */
float FUN_01222e60(const Object01222e60 *self) /* derived name */
{
    const Levels01222e60 *levels = self->owner->levels;
    const float first = levels->unknown260;
    const float second = levels->unknown298;
    float level;
    if (self->mode == 2)
        level = first;
    else if (self->mode == 1)
        level = first * 0.7f + second * 0.3f;
    else
        level = self->mode != 0 ? 0.0f : second;
    if (levels->full != 0)
        level = 1.0f;
    const Timer01222e60 *timer = self->timer;
    const float t = timer->unknown18 * timer->unknown1c;
    float eased;
    if (t < 0.5f)
        eased = fade013e7030::easeInSine(t * 2.0f) * 0.5f;
    else
        eased = fade013e7030::easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    return eased * level;
}
