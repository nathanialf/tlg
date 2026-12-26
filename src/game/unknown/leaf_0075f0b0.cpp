/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_object0075f0b0.h"

/* derived name: what differs from the other shape by the tolerance or more
 * copied over, each copy marked; nothing when the types differ or are other
 * than 0 and 2. Type 0 has the one value at +0xc8 and type 2 the two at
 * +0xc8 and +0xcc: the sphere's and the capsule's by elimination (inferred:
 * main's constructors give the box 1 and the cylinder 3; FUN_002d7a90 reads
 * +0xc8 of a shape of the sphere's registered type) */
void FUN_0075f0b0(PhysicsShape *self, const PhysicsShape *other)
{
    if (self->shapeType == 2) {
        if (other->shapeType != 2)
            return;
        static_cast<PhysicsShapeCapsule *>(self)->setHalfHeight(
            static_cast<const PhysicsShapeCapsule *>(other)->halfHeight);
        static_cast<PhysicsShapeCapsule *>(self)->setRadius(
            static_cast<const PhysicsShapeCapsule *>(other)->radius);
    } else if (self->shapeType == 0) {
        if (other->shapeType != 0)
            return;
        static_cast<PhysicsShapeSphere *>(self)->setRadius(
            static_cast<const PhysicsShapeSphere *>(other)->radius);
    } else {
        return;
    }
    const Float4A &rotation = other->rotation;
    if (difference(self->rotation.x, rotation.x) >= kTolerance ||
        difference(self->rotation.y, rotation.y) >= kTolerance ||
        difference(self->rotation.z, rotation.z) >= kTolerance ||
        difference(self->rotation.w, rotation.w) >= kTolerance) {
        self->rotation = rotation;
        self->flags |= 1;
    }
    if (difference(self->translation.x, other->translation.x) >= kTolerance ||
        difference(self->translation.y, other->translation.y) >= kTolerance ||
        difference(self->translation.z, other->translation.z) >= kTolerance) {
        self->translation = other->translation;
        self->flags |= 1;
    }
}

/* the rotation into +0x50 and the translation into +0x40 when a lane is off
 * by the tolerance or more */
inline void PhysicsShape::takeVectors(const Float4A &rotation_, const Float4A &translation_)
{
    if (difference(rotation.x, rotation_.x) >= kTolerance ||
        difference(rotation.y, rotation_.y) >= kTolerance ||
        difference(rotation.z, rotation_.z) >= kTolerance ||
        difference(rotation.w, rotation_.w) >= kTolerance) {
        rotation = rotation_;
        flags |= 1;
    }
    if (difference(translation.x, translation_.x) >= kTolerance ||
        difference(translation.y, translation_.y) >= kTolerance ||
        difference(translation.z, translation_.z) >= kTolerance) {
        translation = translation_;
        flags |= 1;
    }
}

/* derived name: the shape set from the source as FUN_0075f0b0 sets it from
 * another shape: type 2 takes the half height times the third factor and the
 * radius times the second, type 0 the radius times the second; the rotation
 * as it is, the translation scaled by the first (its w as it is). The source
 * is tlg_game_bhvnode.h's: an association's registered FrontSensor fields */
void FUN_0075ee90(const Source0075ee90 *source, PhysicsShape *self, float scale, float second,
                  float third)
{
    if (self->shapeType == 2)
        static_cast<PhysicsShapeCapsule *>(self)->set(
            source->halfHeight * third, source->Radius * second, Float4A(source->Rotation),
            Float4A(source->Translation.x * scale, source->Translation.y * scale,
                    source->Translation.z * scale, source->Translation.w));
    else if (self->shapeType == 0)
        static_cast<PhysicsShapeSphere *>(self)->set(
            source->Radius * second, Float4A(source->Rotation),
            Float4A(source->Translation.x * scale, source->Translation.y * scale,
                    source->Translation.z * scale, source->Translation.w));
}
