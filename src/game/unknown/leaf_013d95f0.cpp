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
 * left as it is without a node (FUN_00f859b0 sets it to the identity first) */
// NONMATCHING: 311 bytes of 311, 67 of 82 (round 1808F, 2 compiles; 258 bytes, 18 of 82 before): the point
// declared first (its slot the first, -0x40, the placed pose's -0x60) and given the offset after the node's
// pose is copied in, the three sums before their three stores, out written lane by lane: all the base's. Left,
// one thing (0x13d96c3..0x13d9705): the base loads all four 64-bit halves of the placed pose before the first
// store to out (all eight lanes read first, as a copy through a temporary would: cookbook 18022's widening);
// here each Float4A's two halves are loaded right before its own four stores (set() reads one vector's lanes,
// then the next). Not tried: the source form that reads both vectors before writing either.
void FUN_013d95f0(const Attached013d95f0 *self, Pose010efa90 *out) /* derived name */
{
    const Node013eb0a0 *node = self->node;
    if (!node)
        return;
    Float4A point;
    const Pose010efa90 world = {node->position, node->rotation};
    Pose010efa90 placed = world;
    point = self->offset;
    FUN_0134b990(&placed.rotation, &point);
    const float x = world.position.x + point.x;
    const float y = world.position.y + point.y;
    const float z = world.position.z + point.z;
    placed.position.x = x;
    placed.position.y = y;
    placed.position.z = z;
    FUN_00616e70(&placed.rotation, &self->rotation);
    out->position.set(placed.position.x, placed.position.y, placed.position.z, placed.position.w);
    out->rotation.set(placed.rotation.x, placed.rotation.y, placed.rotation.z, placed.rotation.w);
}
