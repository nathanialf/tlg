/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0075f0b0.h"

/* derived name: what differs from the other object by more than the
 * tolerance (a vector by it or more in any of x, y, z, the colour in any of
 * its four lanes, then copied whole) copied over, each copy marked: the
 * values of the object's own kind, then the two vectors and the value at
 * +0x60. Called by FUN_00b02470 (three objects from one, 0xb02dec) and the
 * function at 0x704230. */
// NONMATCHING: 13/141, 794 bytes for 729 (run c30 of round 2626F, the first measure over main's PhysicsShape classes: type 1's member is the box's registered FieldVector). With a Float4A at +0xd0 the note before read 109/141 and 732 bytes: the base forms the other's address once (`lea rax, [rsi+0xd0]` before the first compare) and reads y and the copy's source through it (`[rax+4]`, `vmovaps xmm0, [rax]` before the destination's lea). What this text's build makes there was not read in round 2626F.
void FUN_00a061f0(PhysicsShape *self, const PhysicsShape *other)
{
    switch (self->shapeType) {
    case 0:
        static_cast<PhysicsShapeSphere *>(self)->setRadius(
            static_cast<const PhysicsShapeSphere *>(other)->radius);
        break;
    case 1: {
        const FieldVector &halfSize = static_cast<const PhysicsShapeBox *>(other)->halfSize;
        if (difference(static_cast<PhysicsShapeBox *>(self)->halfSize.v[0], halfSize.v[0]) >=
                kTolerance ||
            difference(static_cast<PhysicsShapeBox *>(self)->halfSize.v[1], halfSize.v[1]) >=
                kTolerance ||
            difference(static_cast<PhysicsShapeBox *>(self)->halfSize.v[2], halfSize.v[2]) >=
                kTolerance) {
            static_cast<PhysicsShapeBox *>(self)->halfSize = halfSize;
            self->flags |= 1;
        }
        break;
    }
    case 2:
        static_cast<PhysicsShapeCapsule *>(self)->setHalfHeight(
            static_cast<const PhysicsShapeCapsule *>(other)->halfHeight);
        static_cast<PhysicsShapeCapsule *>(self)->setRadius(
            static_cast<const PhysicsShapeCapsule *>(other)->radius);
        break;
    case 3:
        if (fabsf(static_cast<PhysicsShapeCylinder *>(self)->halfHeight -
                  static_cast<const PhysicsShapeCylinder *>(other)->halfHeight) > kTolerance) {
            static_cast<PhysicsShapeCylinder *>(self)->halfHeight =
                static_cast<const PhysicsShapeCylinder *>(other)->halfHeight;
            self->flags |= 1;
        }
        if (fabsf(static_cast<PhysicsShapeCylinder *>(self)->radius -
                  static_cast<const PhysicsShapeCylinder *>(other)->radius) > kTolerance) {
            static_cast<PhysicsShapeCylinder *>(self)->radius =
                static_cast<const PhysicsShapeCylinder *>(other)->radius;
            self->flags |= 1;
        }
        break;
    }
    const Float4A &translation = other->translation;
    if (difference(self->translation.x, translation.x) >= kTolerance ||
        difference(self->translation.y, translation.y) >= kTolerance ||
        difference(self->translation.z, translation.z) >= kTolerance) {
        self->translation = translation;
        self->flags |= 1;
    }
    const Float4A &rotation = other->rotation;
    if (difference(self->rotation.x, rotation.x) >= kTolerance ||
        difference(self->rotation.y, rotation.y) >= kTolerance ||
        difference(self->rotation.z, rotation.z) >= kTolerance ||
        difference(self->rotation.w, rotation.w) >= kTolerance) {
        self->rotation = rotation;
        self->flags |= 1;
    }
    if (fabsf(self->scale - other->scale) > kTolerance) {
        self->scale = other->scale;
        self->flags |= 1;
    }
}
