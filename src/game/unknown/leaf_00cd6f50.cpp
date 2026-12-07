/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016b9330.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a point of three floats */
struct Point00cd6f50 { /* derived name */
    float x;
    float y;
    float z;
};

/* derived name: a point as four lanes, the fourth 1 */
static Float4 positionOf(const Point00cd6f50 &p)
{
    return Float4(p.x, p.y, p.z, 1.0f);
}

/* derived names: a segment of a path, 0x28 bytes: its two ends */
struct Segment00cd6f50 { /* derived name */
    Point00cd6f50 start; /* +0x0 */
    Point00cd6f50 end;   /* +0xc */
    u8 unknown18[0x10];
};

/* derived names: how a segment's two ends (0 its start, 1 its end) are
 * joined: whether each is, the segment it meets (-1 for none) and whether
 * it meets that segment's start, 0x18 bytes */
struct Join00cd6f50 { /* derived name */
    u32 joined[2];    /* +0x0 */
    int neighbor[2];  /* +0x8 */
    u32 atStart[2];   /* +0x10 */

    Join00cd6f50()
    {
        joined[0] = 0;
        joined[1] = 0;
        neighbor[0] = -1;
        neighbor[1] = -1;
        atStart[0] = 1;
        atStart[1] = 1;
    }
};

/* derived names: the path slot 8 of Object016b9330 joins: its segments at
 * +0x28, one join for each at +0x40 */
struct Path00cd6f50 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<Segment00cd6f50> segments; /* +0x28 */
    Array05943280<Join00cd6f50> joins;       /* +0x40 */
};

static const float JOIN_DISTANCE = 0.005f; /* derived name */

/* derived name: slot 8 of Object016b9330: a join for each segment of the
 * path, every two segments whose ends lie within 0.005 of each other
 * joined at those ends */
// NONMATCHING: 1316 bytes against 1330, 3 compiles (round 1464D): the resize, the joins' constructor loop, the stack arrays (layout and offsets the base's), the first end's lanes hoisted to the outer loop, the distance and the six stores are the base's; left: registers: the base keeps the path in a spill slot and the address of the joins' count spilled (`lea rax, [rbx+0x48]; mov [rbp-0x1c8], rax`, the count re-read through it), stores the second segment's ends before the first's in the inner loop, and loads the first ends' y and z before the second's in the k loop. Written as a free function: slot 8 of Object016b9330 (this unused), the class's slots 5 to 9 not declared yet
void FUN_00cd6f50(Object016b9330 *self, Path00cd6f50 *path)
{
    path->joins.resizeOwned(path->segments.size());
    for (u32 i = 0; i < path->joins.size(); i++) {
        const Segment00cd6f50 &a = path->segments.at(i);
        Join00cd6f50 &ja = path->joins.at(i);
        const Float4 aStart = positionOf(a.start);
        const Float4 aEnd = positionOf(a.end);
        for (u32 j = 0; j < path->joins.size(); j++) {
            if (i == j)
                continue;
            const Segment00cd6f50 &b = path->segments.at(j);
            Join00cd6f50 &jb = path->joins.at(j);
            Float4 aEnds[4] = {aStart, aStart, aEnd, aEnd};
            Float4 bEnds[4] = {positionOf(b.start), positionOf(b.end), positionOf(b.start),
                               positionOf(b.end)};
            u32 *aJoined[4] = {&ja.joined[0], &ja.joined[0], &ja.joined[1], &ja.joined[1]};
            u32 *bJoined[4] = {&jb.joined[0], &jb.joined[1], &jb.joined[0], &jb.joined[1]};
            int *aNeighbor[4] = {&ja.neighbor[0], &ja.neighbor[0], &ja.neighbor[1],
                                 &ja.neighbor[1]};
            int *bNeighbor[4] = {&jb.neighbor[0], &jb.neighbor[1], &jb.neighbor[0],
                                 &jb.neighbor[1]};
            u32 *aAtStart[4] = {&ja.atStart[0], &ja.atStart[0], &ja.atStart[1], &ja.atStart[1]};
            u32 *bAtStart[4] = {&jb.atStart[0], &jb.atStart[1], &jb.atStart[0], &jb.atStart[1]};
            const u32 aMeetsStart[4] = {1, 0, 1, 0};
            const u32 bMeetsStart[4] = {1, 1, 0, 0};
            for (int k = 0; k < 4; k++) {
                const float dx = bEnds[k].x - aEnds[k].x;
                const float dy = bEnds[k].y - aEnds[k].y;
                const float dz = bEnds[k].z - aEnds[k].z;
                const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
                if (distance <= JOIN_DISTANCE && distance >= 0.0f) {
                    *aJoined[k] = 1;
                    *bJoined[k] = 1;
                    *aNeighbor[k] = j;
                    *bNeighbor[k] = i;
                    *aAtStart[k] = aMeetsStart[k];
                    *bAtStart[k] = bMeetsStart[k];
                }
            }
        }
    }
}
