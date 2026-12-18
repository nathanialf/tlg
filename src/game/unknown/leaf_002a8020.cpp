/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a point of the set below, 0xd0 bytes (`imul rax, rax,
 * 0xd0` at 0x2a80a7): its position first, a flag at +0xc4 */
struct Point002a8020 {
    Float4A position; /* +0x0 */
    u8 unknown10[0xc4 - 0x10];
    int unknownc4; /* +0xc4: when clear, mode 1 gives the point lowered */
    u8 unknownc8[0x8];
};

/* derived names: the set FUN_002b7410 asks (its object at [rbp-0x210]):
 * searched only in mode 1 (+0x70), its points at +0x78, the height it
 * lowers a point by at +0x9c */
struct PointSet002a8020 {
    u8 unknown0[0x70];
    int mode70; /* +0x70 */
    u8 unknown74[0x4];
    Array05943280<Point002a8020> points; /* +0x78 */
    u8 unknown90[0x9c - 0x90];
    float height9c; /* +0x9c */
};

/* derived name: the positions of the set's points within a distance of a
 * point on the plane (x and z only), put in an array emptied first; with
 * `lowered` 1, a point whose flag at +0xc4 is clear is given lowered by the
 * set's height, with w 1.0. Nothing when the set is not in mode 1. */
// NONMATCHING: 697 bytes for 809 single-unit (7/186; round 2040C, 3 compiles): the base has
// both pushes in line (the growth's allocator calls at 0x2a8186/0x2a825d and 0x2a823a/0x2a82c4,
// the test of `lowered` inside the loop at 0x2a80ff). Here the push of the point's own position
// is a call: the unit's inliner prices it at 230 against 225 (-Rpass-analysis=inline), the
// constructed point's push at 210 (its argument a temporary: SROA's savings), and with one push
// left in the loop LoopUnswitch takes the test of `lowered` out of it. The base's rowed instance
// FUN_00a670a0 is this push kept out of line elsewhere, so a push of a referenced value costs
// over the threshold there too; the base's first push loads the record's position after the
// growth (`vmovaps xmm1, [r14]` at 0x2a8290), so its argument is the record's memory, not a copy.
// Lead: what makes this site 5 cheaper (or a different append over the same array).
void FUN_002a8020(PointSet002a8020 *self, const Float4A &point, Array05943280<Float4A> *out,
                  int lowered, float distance)
{
    if (self->mode70 != 1)
        return;
    out->removeAll();
    const unsigned count = self->points.size();
    const float x = point.x;
    const float z = point.z;
    for (unsigned i = 0; i < count; ++i) {
        const Point002a8020 &candidate = self->points.at(i);
        const float dx = x - candidate.position.x;
        const float dz = z - candidate.position.z;
        if (sqrtf(dx * dx + dz * dz) > distance)
            continue;
        if (lowered == 1 && candidate.unknownc4 == 0)
            out->push(Float4A(candidate.position.x, candidate.position.y - self->height9c,
                              candidate.position.z, 1.0f));
        else
            out->push(candidate.position);
    }
}
