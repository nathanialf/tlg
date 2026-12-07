/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sprite00b659c0.h"
#include "tlg_libc.h"

/* derived name: the matrices made again from what changed: the scaling
 * (bit 0) and the rotation by the angle, its cosine first (bit 1); their
 * product when either was made; the position in the third row, and
 * nothing left changed */
// NONMATCHING: 411 bytes for 688, 9/150 (round 1506E, 4 compiles): the base holds the product three times,
// threaded by what changed (scale only: the new scale and its zeros from registers into the product; both:
// the scaling read back after the sine; rotation only: its own copy), with the flags in eax throughout; here
// one product under one test. The flags read once and a `made` flag set in each branch give the same one
// product (the phi is kept, `test cl, cl`). Next: the product written in each branch (the shape that
// duplicates it), or what keeps JumpThreading from threading the `made` phi here
void Transform0139c660::FUN_0139c660()
{
    const unsigned flags = changed;
    if (!flags)
        return;
    bool made = false;
    if (flags & 1) {
        scaling = Matrix0139c660(scale, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 1.0f);
        made = true;
    }
    if (flags & 2) {
        const float c = cosf(angle);
        const float s = sinf(angle);
        matrix = Matrix0139c660(c, s, 0.0f, -s, c, 0.0f, 0.0f, 0.0f, 1.0f);
        made = true;
    }
    if (made)
        placement.setProduct(scaling, matrix);
    placement.m[2][0] = position.x;
    placement.m[2][1] = position.y;
    changed = 0;
}
