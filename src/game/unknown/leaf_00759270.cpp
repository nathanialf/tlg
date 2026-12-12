/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"

/* derived names: an edge of the walker's list at +0x2b0, 0x90 bytes (the
 * index scaled by `lea r13, [r13+r13*8]; shl r13, 4`): where it starts and
 * where it ends (FUN_007a5aa0 reads both and the direction at +0x30); the
 * rest is not traced */
struct Edge00759270 { /* derived name */
    Float4 start;     /* +0x0 */
    Float4 end;       /* +0x10 */
    u8 unknown20[0x70];
};

/* derived names: what FUN_007a5aa0 is asked: the edge to start from, which
 * way along it, the walker's id and reach, the point sought; it answers at
 * +0x38 and keeps the indices it passed in its array of 64 at +0x58. The
 * constructor's values are the base's two vector constants (0x1535880:
 * 0, 1, 0, 0; 0x1535890: 0, 0, 0, 1), 2.0 at +0x10 and 0 at +0x30. */
struct Request00759270 { /* derived name */

    Request00759270()
        : index(0), upward(1), unknown8(0), id(0), reach(2.0f), point(0.0f, 0.0f, 0.0f, 1.0f),
          unknown30(0)
    {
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
    int found; /* +0x38 */
    u8 unknown3c[0x1c];
    Array002e2940<int, 64> visited; /* +0x58 */
};

/* derived names: where the walker's two answers go: the point sought and
 * the edges found going up (+0x74) and going down (+0x78) */
struct Target00759270 { /* derived name */
    Float4A point;      /* +0x0 */
    u8 unknown10[0x64];
    int up;   /* +0x74 */
    int down; /* +0x78 */
};

void FUN_007a5aa0(Edge00759270 *edges, Request00759270 *request); /* derived name */

/* derived names: the object at +0x53c0 of FUN_00790260's: an id at +0x8, a
 * reach at +0x28c and its edges at +0x2b0; the rest is not traced */
struct Walker00759270 { /* derived name */

    void FUN_00758e20(Target00759270 *target, int index, const Float4 *ends, const Float4A &a,
                      const Float4A &b, const Float4A &c, const Float4A &d); /* derived name */
    void FUN_00759270(Target00759270 *target, int index, const Float4 *ends, const Float4A &a,
                      const Float4A &b, const Float4A &c, const Float4A &d); /* derived name */

    u8 unknown0[0x8];
    int id; /* +0x8 */
    u8 unknownc[0x280];
    float reach; /* +0x28c */
    u8 unknown290[0x20];
    Edge00759270 *edges; /* +0x2b0 */
};

/* derived names: FUN_00758e20 with the same arguments, then the edge at
 * `index` walked from twice, once up and once down (the way from the edge's
 * own rise), each answer stored in the target */
// NONMATCHING: 53/197, 846 bytes for 858 since round 1786B made the array's lock a store of its
// own (log b1786/759270_m1.txt; the paragraph below is from before, to be re-read). Before: 746 bytes for 858 in a mini with leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (round
// 1417C, 1 compile): the request's capacity is known zero from its constructor here, so reset()'s
// `cmp dword [rbp-0x4c], 0x40` and the reallocation's branch fold to one allocation (already at
// the unit stage, over the memset of data, count and capacity); the base keeps the compare, the
// count's second store and both branches, as if the constructor ran where the request's address
// is unknown. The constructor compiled in a unit of its own and held in line at the link gives
// the same 746 (the link's GVN forwards the memset)
void Walker00759270::FUN_00759270(Target00759270 *target, int index, const Float4 *ends,
                                  const Float4A &a, const Float4A &b, const Float4A &c,
                                  const Float4A &d)
{
    FUN_00758e20(target, index, ends, a, b, c, d);
    const Edge00759270 &edge = edges[index];
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y >= edge.start.y;
        request.point = target->point;
        request.id = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->up = request.found;
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y < edge.start.y;
        request.point = target->point;
        request.id = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->down = request.found;
    }
}
