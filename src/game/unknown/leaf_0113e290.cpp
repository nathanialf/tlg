/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector00fdab40.h"
#include "tlg_types.h"

/* derived names: a copy of FUN_00fdab40 (leaf_00fdab40.cpp, where the walk
 * is described) over its own unit's constants: moves a vector toward a
 * target at 60 frames a second by a rate read from the eleven-entry table
 * D_15251c0 at a speed clamped to 0..10.
 * NOINLINE (D106), as FUN_0113d640: the base calls it at all 14 sites (6 in FUN_01114f30, 1 in FUN_0112bcd0:
 * 0x112d78c, 4 in FUN_011331c0, 3 in FUN_0141f490) and jumps to it nowhere, with a constant speed at 0x112d78c, and
 * none of the four callers holds a copy of the body (none reads D_15251c0); without the mark this build takes it in
 * line in FUN_0112bcd0.
 * The vector is a Float4A: FUN_01114f30 hands it the place of a frame, and of the frame it is walked to, with no copy
 * between (0x1120a40, 0x1120a47); read and stepped through the subscript, as the loads of a float's alignment show. */
extern const float D_15251c0[11]; /* derived: the rates by speed */

/* derived name: the way from one place to another, lane by lane (0x113e290's head and its loop's) */
static inline Vector4Loop wayBetween(const Float4A &to, const Float4A &from)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r[i] = to[i] - from[i];
    return r;
}

/* derived name: a place moved along a way, lane by lane (a whole frame's step and the last part of one) */
static inline Vector4Loop movedBy(const Vector4Loop &way, const Float4A &from)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r[i] = way[i] + from[i];
    return r;
}

NOINLINE void FUN_0113e290(Float4A *value, const Float4A &target, float speed,
                           float step) /* derived name */
{
    Vector4Loop d = wayBetween(target, *value);
    if (dot(d, d) >= 1e-10f * 1e-10f) {
        speed = speed < 0.0f ? 0.0f : (speed < 10.0f ? speed : 10.0f);
        unsigned index = (unsigned)speed;
        if (index == 10)
            index = 9;
        float part = speed - (float)index;
        float rate = (1.0f - part) * D_15251c0[index] + part * D_15251c0[index + 1];
        float frames = step * 59.999996f;
        int whole = (int)frames;
        float fraction = frames - (float)whole;
        for (;;) {
            d = wayBetween(target, *value);
            if (!(whole-- > 0))
                break;
            *value = movedBy(rate * d, *value).floats();
        }
        *value = movedBy(fraction * rate * d, *value).floats();
    } else {
        *value = target;
    }
}
