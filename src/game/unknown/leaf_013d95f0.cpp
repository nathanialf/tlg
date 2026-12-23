/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_simd.h"
#include "tlg_game_chain010efa90.h"
#include "tlg_game_joint013eb0a0.h"

/* derived name: a rotation multiplied on the right by another in place
 * (leaf_00616e70.cpp) */
void FUN_00616e70(Float4A *q, const Float4A *r); /* derived name */

/* derived names: a pose kept against a node, the member at +0x10 of its
 * owner (FUN_00f859b0 hands `lea rdi, [r14+0x10]` at 0xf85b14): the node at
 * +0x8, the offset from the node's position at +0x10 (copied with an
 * unaligned move, `vmovups` at 0x13d9677) and the rotation on the node's at
 * +0x20 */
struct Attached013d95f0 { /* derived name */
    u8 unknown0[0x8];
    const Node013eb0a0 *node; /* +0x8 */
    Float4 offset;            /* +0x10 */
    Float4A rotation;         /* +0x20 */
};

/* derived names: the pose placed on its node into out: the node's position
 * and rotation, the offset turned by the node's rotation (FUN_0134b990) and
 * added to the position, the rotation multiplied on (FUN_00616e70); out is
 * left as it is without a node (FUN_00f859b0 sets it to the identity first,
 * Frame016c1128's constructor at 0xf85b26). The node's pose is the joint's
 * frame (nodeFrame's form), copied lane by lane: the node's vectors read as
 * four quadwords and stored as eight dwords (0x13d9622..0x13d9674), no vector
 * move; out is rebuilt through the frame's Float4Data constructor, all four
 * quadwords read before its first store (0x13d96c3..0x13d9705) */
void FUN_013d95f0(const Attached013d95f0 *self, Frame016c1128 *out) /* derived name */
{
    const Node013eb0a0 *node = self->node;
    if (!node)
        return;
    Float4A point;
    const JointFrame013eb0a0 world(node->position, node->rotation.xyzw);
    JointFrame013eb0a0 placed = world;
    point = self->offset;
    FUN_0134b990(&placed.rotation, &point);
    const float x = world.position.x + point.x;
    const float y = world.position.y + point.y;
    const float z = world.position.z + point.z;
    placed.position.x = x;
    placed.position.y = y;
    placed.position.z = z;
    FUN_00616e70(&placed.rotation, &self->rotation);
    *out = Frame016c1128(static_cast<const Float4Data &>(placed.position),
                         static_cast<const Float4Data &>(placed.rotation));
}
