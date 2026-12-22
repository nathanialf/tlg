/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_physicsshape.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5946d70;
extern Type00503fb0 *D_5946cc8;

void FUN_00cf8120(Object016b9108 *object); /* derived name */

/* derived name: the magnitude of a difference */
static inline float distance00a05f50(float a, float b) /* derived name */
{
    const float d = a - b;
    return d > 0.0f ? d : -d;
}

/* derived name: a shape put at another's place, the flags' bit 0 set for each
 * part that changes by 1e-4 or more: the rotation, every lane compared, then
 * the translation, x, y and z compared and the whole vector copied: both read
 * from the other shape itself (its lanes at their offsets from the object,
 * 0xa060a3; the copy's two addresses formed at the copy, 0xa0611a) */
static inline void setPlace(PhysicsShape *made, const PhysicsShape *shape) /* derived name */
{
    if (!(distance00a05f50(made->rotation.x, shape->rotation.x) < 1e-4f &&
          distance00a05f50(made->rotation.y, shape->rotation.y) < 1e-4f &&
          distance00a05f50(made->rotation.z, shape->rotation.z) < 1e-4f &&
          distance00a05f50(made->rotation.w, shape->rotation.w) < 1e-4f)) {
        made->rotation = shape->rotation;
        made->flags |= 1;
    }
    if (!(distance00a05f50(made->translation.x, shape->translation.x) < 1e-4f &&
          distance00a05f50(made->translation.y, shape->translation.y) < 1e-4f &&
          distance00a05f50(made->translation.z, shape->translation.z) < 1e-4f)) {
        made->translation = shape->translation;
        made->flags |= 1;
    }
}

/* derived names: the object of the other kind for a mode (called by FUN_00a05380 for each of its
 * three references): with mode 0 and an object of kind 2, a new object of kind 0 with +0xc8 from
 * the object's +0xcc; with mode 2 and an object of kind 0, a new object of kind 2 with +0xc8 set to
 * 0.001 and +0xcc from the object's +0xc8; both then take the object's vectors at +0x50 and +0x40
 * and are handed to FUN_00cf8120. Null otherwise. */
// NONMATCHING: 664 bytes for 667 in a mini with leaf_00a05e80.cpp, leaf_00cbc5a0.cpp and
// leaf_00cf8120.cpp, 117/142 (round 2166F, 1 compile: the other shape's vectors read as its members;
// through a `const Float4A &` the build formed their address before the compares, 59/142). Left: the
// two copies' destinations. The base holds the first copy's source in rax and its destination in rcx
// (here the other way round) and makes the second's with `mov rax, rbx; add rax, 0x40` (0xa061b2)
// where the build has one `lea rax, [rbx + 0x40]`: the destination comes from a copy of the pointer.
Object016b9108 *FUN_00a05f50(Object016b9108 *object, int mode) /* derived name */
{
    PhysicsShape *shape = static_cast<PhysicsShape *>(object);
    const int type = shape->shapeType;
    PhysicsShape *made;
    if (mode == 0 && type == 2) {
        PhysicsShapeSphere *sphere =
            static_cast<PhysicsShapeSphere *>(FUN_00cbc5a0(D_5945a38, D_5946d70, Name(), 0));
        sphere->setRadius(static_cast<PhysicsShapeCapsule *>(shape)->radius);
        made = sphere;
    } else if (mode == 2 && type == 0) {
        PhysicsShapeCapsule *capsule =
            static_cast<PhysicsShapeCapsule *>(FUN_00cbc5a0(D_5945a38, D_5946cc8, Name(), 0));
        capsule->setHalfHeight(0.001f);
        capsule->setRadius(static_cast<PhysicsShapeSphere *>(shape)->radius);
        made = capsule;
    } else {
        return nullptr;
    }
    setPlace(made, shape);
    FUN_00cf8120(made);
    return made;
}
