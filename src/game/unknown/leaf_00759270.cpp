/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object01367690.h"
#include "tlg_math.h"

/* derived names: what FUN_007a5aa0 is asked: the edge to start from, which
 * way along it, the walker's id and reach, the point sought; it answers at
 * +0x38 and keeps the indices it passed in its array of 64 at +0x58. The
 * constructor's values are the base's two vector constants (0x1535880:
 * 0, 1, 0, 0; 0x1535890: 0, 0, 0, 1), 2.0 at +0x10 and 0 at +0x30. */
struct Request00759270 { /* derived name */

    /* the array is made before the plain fields are set (its heap's index is
     * read at 0x7592c7, the fields are stored from 0x7592f4 on; the second
     * request the same, 0x75943d and 0x75946a): they are assigned here */
    Request00759270()
    {
        index = 0;
        upward = 1;
        unknown8 = 0;
        id = 0;
        reach = 2.0f;
        point = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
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
 * own rise), each answer stored in the target */
// NONMATCHING: 851 bytes for 858, 168 of 197 instructions alike (round 2544C, in a mini): the base makes
// the point's address in a register and stores through it (`lea rax, [rbp-0x90]` at 0x7593b7 and
// 0x75952c), as the function's other callers do (0x7381df, 0x7544f4, 0x7567dd); this build stores to
// the frame. The edges stand in r12 and the edge's offset in r13 there, the other way about here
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
