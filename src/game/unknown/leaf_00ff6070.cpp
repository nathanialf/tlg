/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5814e08; /* derived name: the character's type */

/* derived names: the point turned in place by the rotation (leaf_0134b990.cpp)
 * and the nearest point of a segment (the copy of FUN_00f51880's body this
 * family calls out of line) */
Float4A *FUN_0134b990(const Float4 *rotation, Float4A *point);
float FUN_01002940(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez); /* derived name */

/* derived names: the ground a character stands on: a count at +0x57e0 (none
 * when 0) and a point of the ground at +0x5860 */
struct Ground00ff6070 { /* derived name */
    int count;
    u8 unknown4[0x7c];
    Float4A point; /* +0x80 */
};

/* derived name: the component of the character's type */
struct Character00ff6070 : Component00503fb0 { /* derived name */
    u8 unknownbody[0x57e0 - sizeof(Component00503fb0)];
    Ground00ff6070 ground; /* +0x57e0 */
};

/* derived names: the chain from the object to the node whose character it
 * tests (+0x18, +0x10, +0x258) */
struct Owner00ff6070 { /* derived name */
    u8 unknown0[0x258];
    Object016b85e0 *node; /* +0x258 */
};

struct Holder00ff6070 { /* derived name */
    u8 unknown0[0x10];
    Owner00ff6070 *owner; /* +0x10 */
};

struct Object016c08b8 { /* derived name */
    u8 unknown0[0x18];
    Holder00ff6070 *holder; /* +0x18 */
};

/* derived names: a segment from a to b, and the frame it is placed by */
struct Segment00ff6070 { /* derived name */
    u8 unknown0[0x10];
    Float4Data a; /* +0x10 */
    Float4Data b; /* +0x20 */
};

struct Frame00ff6070 { /* derived name */
    Float4 position;   /* +0x0 */
    Float4 rotation;   /* +0x10 */
};

/* derived name: whether the point of the segment, placed by the frame,
 * nearest the character's ground point lies at or above it; false without
 * a node, a character or ground */
// NONMATCHING: draft, 2 compiles (round 1493D). Single unit the component search calls isKindOf
// (the link inlines it from func_00503fb0.cpp). In a mini with func_00503fb0.cpp and
// leaf_0134b990.cpp the type walk is inlined as in the base, but the
// link inlines FUN_0134b990 into this body (calls FUN_00315a10), where the base calls it: the OPEN
// in leaf_0134b990.cpp; the row waits on it. 13/118 in that mini, 445 bytes against 488.
bool FUN_00ff6070(Object016c08b8 *self, const Segment00ff6070 *segment, void *unused,
                  const Frame00ff6070 *frame) /* derived name */
{
    Object016b85e0 *node = self->holder->owner->node;
    if (!node)
        return false;
    Character00ff6070 *character = static_cast<Character00ff6070 *>(node->component(D_5814e08));
    if (!character || !character->ground.count)
        return false;
    Ground00ff6070 &ground = character->ground;
    Float4A nearest;
    nearest = ground.point;
    Float4A v;
    v = segment->a;
    FUN_0134b990(&frame->rotation, &v);
    v.x += frame->position.x;
    v.y += frame->position.y;
    v.z += frame->position.z;
    const Float4A start(v);
    v.set(segment->b.x - segment->a.x, segment->b.y - segment->a.y, segment->b.z - segment->a.z,
          segment->b.w);
    const Float4A *along = FUN_0134b990(&frame->rotation, &v);
    FUN_01002940(nearest, start, start.x + along->x, start.y + along->y, start.z + along->z);
    return nearest.y - ground.point.y >= 0.0f;
}
