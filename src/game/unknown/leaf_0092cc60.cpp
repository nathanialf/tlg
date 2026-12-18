/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00952820.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

extern const Type00503fb0
    *D_581fa40; /* derived name: the water target's class (leaf_008f3510.cpp) */

/* derived name: the point on a water target's surface over a point, as the
 * function the pointer at 0x57adf68 holds answers it (0x136b000 when the
 * base is loaded: the target's +0x38 and its +0x28 read, a Float4A
 * returned through the hidden pointer). Called through the pointer at three
 * sites (0x759b8a, 0x92cd01, 0x950241). */
extern Float4A (*D_57adf68)(Object016b8db8 *target, const Float4A &point);

/* derived names: the object at +0x338 of the object FUN_0096ead0 and
 * FUN_01376650 pass (an int at +0x330 tested by the first before the call) */
struct Object0092cc60 { /* derived name */
    u8 unknown0[0x330];
    int unknown330; /* +0x330 */
    u8 unknown334[4];
    Object016b9108 *object338; /* +0x338: tested for the water target's class */
};

/* derived name: the height of the water's surface over a point of a target,
 * the target held while it is read; 0 when the target has no surface (its
 * +0x38 or that one's +0x28 null) */
static float surfaceHeight(Ref00503fb0<Object016b8db8> target,
                           const Float4A &point) /* derived name */
{
    float height = 0.0f;
    Target016b8db8 *owner = target.get()->unknown38;
    if (owner) {
        Object016b85e0 *node = owner->node;
        if (node) {
            Float4A position = D_57adf68(target.get(), point);
            /* the node's +0x124: the water's level over the surface */
            height = node->unknown120.y + position.w - point.y;
        }
    }
    return height;
}

/* FUN_0092cc60: when the object at +0x338 is a water target, the height of
 * its water over the point (surfaceHeight), else 0 */
float FUN_0092cc60(Object0092cc60 *self, Float4A point) /* derived name */
{
    float height = 0.0f;
    Object016b9108 *object = self->object338;
    if (object && object->isKindOf(D_581fa40)) {
        Ref00503fb0<Object016b8db8> target(static_cast<Object016b8db8 *>(object));
        height = surfaceHeight(target, point);
    }
    return height;
}
