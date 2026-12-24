/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cf7fb0.h"
#include "tlg_game_physicsshape.h"

/* derived name: the constructor: the identity's translation and rotation, a
 * scale and a density of 1, the centre of mass at the origin, the kind, and
 * the bounds of a point: the centre of mass's own copy */
Object016b9ba0::Object016b9ba0(const Name &name, int kind)
    : Object016b9108(name), unknown28(0), unknown2c(0), unknown30(0), unknown34(0),
      translation(FLOAT4_POINT_ORIGIN), rotation(FLOAT4_POINT_ORIGIN), scale(1.0f), density(1.0f),
      inertiaFactor(1.5f), centerOfMassOffset(0.0f, 0.0f, 0.0f, 1.0f), attribValue(0), type(kind),
      linkb8(0)
{
    boxMin = FieldVector(-centerOfMassOffset.x, -centerOfMassOffset.y, -centerOfMassOffset.z,
                         centerOfMassOffset.w);
    boxMax = FieldVector(centerOfMassOffset.x, centerOfMassOffset.y, centerOfMassOffset.z,
                         centerOfMassOffset.w);
}

/* the link at +0xb8 undone from both sides (the object its back pointer
 * names loses its own link, then the back pointer is cleared); the
 * reference at +0xc0 and the base's names go after */
Object016b9ba0::~Object016b9ba0()
{
    if (Link00cf7fb0 *link = linkb8) {
        if (Object016b9ba0 *owner = link->owner20) {
            owner->linkb8 = 0;
            link->owner20 = 0;
        }
    }
}

/* the constructor of the registered class (tlg_game_physicsshape.h), whose
 * other view Object016b9ba0 is (the vtable 0x16b9ba0, the type D_5946c48):
 * the same values as above, for the shapes that derive from PhysicsShape */
PhysicsShape::PhysicsShape(const Name &name, int shapeType_)
    : Object016b9108(name), translation(FLOAT4_POINT_ORIGIN), rotation(FLOAT4_POINT_ORIGIN),
      scale(1.0f), density(1.0f), inertiaFactor(1.5f), centerOfMassOffset(0.0f, 0.0f, 0.0f, 1.0f),
      attribValue(0), shapeType(shapeType_), body(0)
{
    boxMin = FieldVector(-centerOfMassOffset.x, -centerOfMassOffset.y, -centerOfMassOffset.z,
                         centerOfMassOffset.w);
    boxMax = FieldVector(centerOfMassOffset.x, centerOfMassOffset.y, centerOfMassOffset.z,
                         centerOfMassOffset.w);
}
