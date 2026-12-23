/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ground00ff6070.h"

/* derived name: the nearest point of a segment (the copy of FUN_00f51880's
 * body this file calls out of line): the point moved there, how far it
 * moved returned */
float FUN_0126de60(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez); /* derived name */

/* derived name: how far a point lies from a segment given by its start and
 * the vector along it: the point copied, the copy moved (0x1262ec2) */
static inline float distance(const Float4A &point, const Float4A &start,
                             const Float4A &along) /* derived name */
{
    Float4A nearest;
    nearest = point;
    return FUN_0126de60(nearest, start, start.x + along.x, start.y + along.y, start.z + along.z);
}

/* derived names: slot 2 of two classes, the vtables at 0x16c29f0 and
 * 0x16c2a40: their slots 0 and 1 are the shared empty function 0x1af750 and the
 * shared deleting destructor 0x21a00 */

/* whether the point of the segment, placed by the frame, nearest the
 * character's ground point lies at or above it; 0 without a node, a
 * character or ground */
int FUN_01262740(Object00ff6070 *self, const Segment00ff6070 *segment, void *,
                 const Frame016c1128 *frame) /* derived name */
{
    Object016b85e0 *node = self->holder->owner->node;
    if (!node)
        return 0;
    Character00ff6070 *character = static_cast<Character00ff6070 *>(node->component(D_5814e08));
    if (!character || !character->ground.count)
        return 0;
    const Ground00ff6070 &ground = character->ground;
    Float4A nearest;
    nearest = ground.point;
    const Float4A start = placed(*frame, segment->a);
    const Float4A along = turned(frame->unknown10.xyzw, segment->along());
    FUN_0126de60(nearest, start, start.x + along.x, start.y + along.y, start.z + along.z);
    return nearest.y - ground.point.y >= 0.0f;
}

/* whether the segment, placed by the node the character's ground is of,
 * comes nearer the ground's point than the object's reach; 0 without a
 * node, a character or ground */
// NONMATCHING: 117/137, 584 bytes for 584 (round 2186E, 3 compiles): everything but the segment's
// lanes before the first turn: the base reads a.x, b.x, a.y, a.z, b.w (0x1262da5), then makes and spills x,
// reads b.y, makes and spills y, reads b.z; the build reads b.x first and sinks y past z. The same with
// Segment00ff6070::along() read b.x, a.x, a.y, a.z, b.w with every later instruction the base's kind and
// order (a copy of the start in a Float4A makes its lanes one integer vector). Lead: the start's three
// lanes read as floats before the end's.
int FUN_01262cb0(Object00ff6070 *self, const Segment00ff6070 *segment) /* derived name */
{
    Object016b85e0 *node = self->holder->owner->node;
    if (!node)
        return 0;
    Character00ff6070 *character = static_cast<Character00ff6070 *>(node->component(D_5814e08));
    if (!character)
        return 0;
    const Ground00ff6070 &ground = character->ground;
    const Object016b85e0 *floor = ground.node;
    const int count = ground.count;
    if (!floor || !count)
        return 0;
    const Frame016c1128 frame(floor->unknown120, floor->unknown140.xyzw);
    const float fromX = segment->a.x;
    const float x = segment->b.x - fromX;
    const float fromY = segment->a.y;
    const float y = segment->b.y - fromY;
    const float fromZ = segment->a.z;
    const float z = segment->b.z - fromZ;
    const Float4 vector(x, y, z, segment->b.w);
    const Float4A start = placed(frame, segment->a);
    const Float4A along = turned(frame.unknown10.xyzw, vector);
    return distance(ground.point, start, along) < self->reach;
}
