/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: a line of points (FUN_00ab2fb0's local at -0x78, and
 * FUN_00317cb0's and others'), extended past its end: when the index is the
 * last point's and there are two or more, two points are appended along the
 * last segment, half its length and its whole length beyond the last point,
 * each with the last point's w */
// NONMATCHING: 605 bytes for 604, 142/147 in a mini (round 2730C). Left: the two tests alone. The base
// tests the index first (0xab4ec9), then the count in 32 bits (0xab4ed1); here the count is tested
// first, in 64. With the last point's address taken between the two tests they come as the base's,
// but the append's test of the block for null (0xab4f9f) is then gone
void FUN_00ab4eb0(Array05943280<Float4A> *points, int index) /* derived name */
{
    if (index == int(points->size() - 1) && points->size() >= 2) {
        const Float4A &last = points->at(index);
        const Float4A &before = points->at(points->size() - 2);
        const float dx = last.x - before.x;
        const float dy = last.y - before.y;
        const float dz = last.z - before.z;
        const float halfX = dx * 0.5f;
        const float halfY = dy * 0.5f;
        const float halfZ = dz * 0.5f;
        const Float4A middle(last.x + halfX, last.y + halfY, last.z + halfZ, last.w);
        new (points->append()) Float4A(middle);
        const Float4A &end = points->at(index);
        const Float4A whole(end.x + dx, end.y + dy, end.z + dz, end.w);
        new (points->append()) Float4A(whole);
    }
}
