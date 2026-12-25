/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object01367690.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: what FUN_007a5aa0 is asked: the edge to start from, which
 * way along it, the walker's id and reach, the point sought; it answers at
 * +0x38 and keeps the indices it passed in its array of 64 at +0x58. The
 * constructor's values are 0, 1, 0, 0 (0x1535880), 2.0 at +0x10, the point
 * 0, 0, 0, 1 (0x1535890) and 0 at +0x30. */
struct Request00759270 { /* derived name */

    /* the array is made before the plain fields are set (its heap's index is
     * read at 0x7592c7, the fields are stored from 0x7592f4 on; the second
     * request the same, 0x75943d and 0x75946a): they are assigned here. The
     * point is a literal vector copied whole: each function that makes a
     * request has the value in a constant of its own (0x1535320, 0x1535660,
     * 0x1535730, 0x1535890), and the point's own address, made here, is the
     * one its later copy stores through (0x75671f and 0x7567dd in
     * FUN_007563b0; made again at 0x7593b7 and 0x75952c). The vector's type
     * is inferred from that address */
    Request00759270()
    {
        index = 0;
        upward = 1;
        unknown8 = 0;
        id = 0;
        reach = 2.0f;
        point = Vector4(0.0f, 0.0f, 0.0f, 1.0f).floats();
        unknown30 = 0;
        visited.reset();
    }

    int index;    /* +0x0 */
    int upward;   /* +0x4 */
    int unknown8; /* +0x8 */
    int id;       /* +0xc */
    float reach;  /* +0x10 */
    u8 unknown14[0xc];
    Float4A point; /* +0x20 */
    int unknown30; /* +0x30 */
    u8 unknown34[0x4];
    float found; /* +0x38: stored as a float (0x7a5d4b) */
    u8 unknown3c[0x1c];
    Array002e2940<int, 64> visited; /* +0x58 */
    int unknown70;                  /* +0x70: set by FUN_007a5aa0 (0x7a5d63) */
};

void FUN_007a5aa0(const PathPoint00b0bbf0 *edges, Request00759270 *request); /* derived name */

/* derived names: FUN_00758e20 with the same arguments, then the edge at
 * `index` walked from twice, once up and once down (the way from the edge's
 * own rise), each answer stored in the target. The first request ends before
 * the second is made: its array is freed at 0x7593ef to 0x759428, and the
 * second stands in the same place of the frame (0x75947e) */
void Object01367690::FUN_00759270(Member01367690 *target, int index, const PathPoint00b0bbf0 *ends,
                                  const Float4A &a, const Float4A &b, const Float4A &c,
                                  const Float4A &d)
{
    FUN_00758e20(target, index, ends, a, b, c, d);
    const PathPoint00b0bbf0 &edge = edges[index];
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y >= edge.position.y;
        request.point = target->unknown0;
        request.id = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->unknown64[4] = request.found;
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y < edge.position.y;
        request.point = target->unknown0;
        request.id = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->unknown64[5] = request.found;
    }
}
