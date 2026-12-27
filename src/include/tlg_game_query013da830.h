/* src/include/tlg_game_query013da830.h: what FUN_013da830 makes a query from, the
 * results it is run into, and the frame a query is placed by (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUERY013DA830_H
#define TLG_GAME_QUERY013DA830_H

#include "tlg_game_collection00214e10.h"
#include "tlg_game_frame.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_result013685a0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: a turn toward a direction, then about it toward `up`
 * (func_00315310.cpp): the direction's floats are taken before `up`'s copy
 * is made at every call that reads both from memory (0x13da698, 0xf91581) */
Float4A FUN_00315840(float x, float y, float z, Float4A up);

/* derived names: the caller's description of the hit a query starts from:
 * a component, or a second one that comes with a range. At rest four points
 * at VECTOR_W and an index of -1, the range left alone (FUN_010532f0,
 * 0x1056081 to 0x1056118 and 0x1056292); FUN_0021d210 fills it from a
 * triangle */
struct QuerySource013da830 { /* derived name */

    QuerySource013da830()
        : component(0), component8(0), point(VECTOR_W), unknown30(VECTOR_W), unknown40(VECTOR_W),
          unknown50(-1), unknown54(0.0f), unknown58(0.0f), unknown60(VECTOR_W)
    {
    }

    /* +0x0: preferred. The two are of different classes, neither the root's: where a hand-over to
     * the root class joins them the pointer is tested again (0x1057ff2 behind 0x1056184 and
     * 0x1057fe4, 0x1058168 behind 0x105638d and 0x105815e; 0x13da942 in FUN_013da830). That this one
     * is a RigidBodyExt is inferred: FUN_0020c570 keeps those alone (0x20c659 to 0x20c6a9) of the
     * objects its triangles are of */
    RigidBodyExt *component;
    Object01343880 *component8; /* +0x8: used when there is no first */
    Hit00503860 range;          /* +0x10: taken with the second */
    Float4A point;              /* +0x20 */
    Float4A unknown30;          /* +0x30 */
    Float4A unknown40;          /* +0x40: taken with the first */
    int unknown50;              /* +0x50 */
    /* how much of the triangle's second corner the point is, and of its third (FUN_0021d210:
     * 0x21d33b, 0x21d340) */
    float unknown54;   /* +0x54 */
    float unknown58;   /* +0x58 */
    Float4A unknown60; /* +0x60: VECTOR_W from the constructor; not traced */
};

/* derived names: the results of a query and how they are placed: the mode of the
 * query, the set FUN_00214e10 empties, whose second record is the query
 * FUN_013da610 reads (+0x1b0), and the frames below: the first 0x330 bytes of a
 * Collection013dc4f0 (tlg_game_object016bfe58.h) */
struct Results013da830 { /* derived name */

    /* the frames at rest, the mode left to clear() (Object013f9340's constructor,
     * FUN_013f7910) */
    Results013da830() : set(0, 0) {}

    void clear()
    {
        mode = 0;
        FUN_00214e10(&set);
    }

    void run(const QuerySource013da830 &source, const Vector4 &from, const Vector4 &to);

    /* derived name: whether there is a frame to find: a query's set that holds one, or a
     * frame of its own (FUN_010532f0, four sites: 0x1055f43, 0x1056592, 0x105673d, 0x1058a7c) */
    bool holds() const
    {
        switch (mode) { /* `lea ecx, [rax - 1]; cmp ecx, 2; jae`, then `cmp eax, 3` */
        case 1:
        case 2:
            return set.unknown8 != 0;
        case 3:
            return true;
        default:
            return false;
        }
    }

    /* derived names: func_00f909f0.cpp */
    void FUN_013da610(Frame016c1128 &out) const;
    int FUN_013da3f0();

    /* +0x0: 1 placed by the query's node, 2 by a turn toward its direction, 3 its
     * own frame; FUN_00f91500 stores its last argument (0xf91532) */
    int mode;
    u8 unknown4[0xc];
    Object00214e10 set;     /* +0x10 */
    Frame016c1128 frame2d0; /* +0x2d0: the offset under that frame (its place in mode 3) */
    Frame016c1128 last2f0;  /* +0x2f0: the frame FUN_013da3f0 found last */
    Frame016c1128 moved310; /* +0x310: from the one before it to that one */
};

static_assert(sizeof(Results013da830) == 0x330, "Results013da830");

/* derived name: the frame a query is placed by: its own position with the turn toward its
 * direction (mode 2), its object's node's (mode 1), else the including unit's VECTOR_W for
 * both. The same body inlined in FUN_013da610 (0x13da658) and FUN_00f91500 (0xf91541). */
static inline JointFrame013eb0a0 queryFrame(const Results013da830 &results,
                                            const Result013685a0 &query)
{
    JointFrame013eb0a0 frame;
    /* one vector zero, stored before the rotation's address is formed (0x13da660, 0xf91549) */
    _mm_store_ps(&frame.position.x, _mm_setzero_ps());
    frame.rotation = VECTOR_W.floats();
    switch (results.mode) {
    case 1: {
        const Object016b85e0 *node = static_cast<const Object01343880 *>(query.object)->node;
        frame.position = node->unknown120;
        frame.rotation = node->unknown140.xyzw;
        break;
    }
    case 2: {
        frame.position = query.point;
        frame.rotation =
            FUN_00315840(query.unknown50.x, query.unknown50.y, query.unknown50.z, query.up());
        break;
    }
    default:
        frame.position = Float4A(VECTOR_W);
        frame.rotation = Float4A(VECTOR_W);
        break;
    }
    return frame;
}

#endif
