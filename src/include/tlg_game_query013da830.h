/* src/include/tlg_game_query013da830.h: the query FUN_013da830 makes, FUN_00f91500
 * runs and a Placer013da610 holds at +0x1b0, and the frame it is placed by (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUERY013DA830_H
#define TLG_GAME_QUERY013DA830_H

#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: a turn toward a direction, then about it toward `up`
 * (func_00315310.cpp): the direction's floats are taken before `up`'s copy
 * is made at every call that reads both from memory (0x13da698, 0xf91581) */
Float4A FUN_00315840(float x, float y, float z, Float4A up);

struct Range013da830 { /* derived name: 8-aligned (copied with vmovups) */

    Range013da830() : unknown0(0), unknown8(0), unknownc(-1) {}

    u64 unknown0; /* +0x0 */
    int unknown8; /* +0x8 */
    int unknownc; /* +0xc */
};

/* derived name: FUN_00f91500's input */
struct Query013da830 {
    Query013da830()
        : valid(0), kind(0), component(0), node(0), unknown60(-1), unknown64(0), unknown68(0)
    {
    }

    /* derived name: the turn's up, read whole */
    Float4A up() const
    {
        Float4A axis;
        _mm_store_ps(&axis.x, unknown40.vector());
        return axis;
    }

    int valid;                 /* +0x0 */
    int kind;                  /* +0x4 */
    Object01343880 *component; /* +0x8 */
    Object016b85e0 *node;      /* +0x10 */
    Range013da830 range;       /* +0x18 */
    Float4A unknown30;         /* +0x30: the placed position (kind 2) */
    Float4A unknown40;         /* +0x40: the up its turn is made toward */
    Float4A unknown50;         /* +0x50: the direction it is turned toward */
    int unknown60;             /* +0x60 */
    int unknown64;             /* +0x64 */
    int unknown68;             /* +0x68 */
};

/* derived name: the frame a query is placed by: its own position with the turn toward its
 * direction (mode 2), its component's node's (mode 1), else the including unit's VECTOR_W for
 * both. The same body inlined in FUN_013da610 (0x13da658) and FUN_00f91500 (0xf91541). */
static inline JointFrame013eb0a0 queryFrame(const Query013da830 &query, int mode)
{
    JointFrame013eb0a0 frame(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                             reinterpret_cast<const Float4A &>(VECTOR_W));
    switch (mode) {
    case 1: {
        const Object016b85e0 *node = query.component->node;
        frame.position = node->unknown120;
        frame.rotation = node->unknown140;
        break;
    }
    case 2: {
        frame.position = query.unknown30;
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
