/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_rotation.h"

/* derived names: an element of the list below: an entity's world position,
 * scale and rotation at +0x120, +0x130 and +0x140 (the rotation read as one
 * unaligned vector, 0xd1084b), and a flag of its own at +0x238 */
struct Joint00d10760 { /* derived name */
    u8 unknown0[0x120];
    Float4 position; /* +0x120 */
    Float4 scale;    /* +0x130 */
    Float4 rotation; /* +0x140 */
    u8 unknown150[0x238 - 0x150];
    int enabled; /* +0x238 */
};

/* derived names: the object FUN_0059fa50 passes (what FUN_00ca30a0 returns
 * there): a flag at +0x238, a list of joints at +0x240 and a pointer at
 * +0x258 tested before them. The rest is not traced. */
struct Object00d10760 { /* derived name */
    u8 unknown0[0x238];
    int unknown238;                        /* +0x238 */
    Array05943280<Joint00d10760 *> joints; /* +0x240 */
    void *unknown258;                      /* +0x258 */
};

/* derived name: a point turned by a rotation (leaf_01343bb0.cpp; as
 * tlg_game_object00774560.h declares it) */
Float4A FUN_01343bb0(const Float4A &point, const Float4A &rotation);

/* derived name: each enabled joint's world transform taken into the frame
 * of a root transform: the position less the root's, turned by the root's
 * inverse rotation; the rotation the inverse times the joint's, made unit
 * length (or the identity when shorter than the epsilon); the scale divided
 * by the root's lane by lane (the joint's w kept); 7 after them. Nothing is
 * written when the object's flag or its pointer at +0x258 is clear. */
// NONMATCHING: 41/141 single-file, 709 bytes for 700 (2 compiles, round 1602D): the joint's rotation is
// copied to the frame as one unaligned vector in the base (`vmovups xmm3, [rcx+0x140]` ... `vmovaps
// [rbp-0x50], xmm3`: a 16-byte memcpy from a 4-aligned source), here as four 32-bit lanes (Float4's
// copy constructor); the frame slots and registers follow. Lead: a trivially copied 4-aligned type
// for the joint's rotation (Float4Data) whose copy is passed where FUN_013439c0 takes a Float4 (its
// row's symbol), not a Float4A. The arithmetic, its order and the call temporaries are the base's.
void FUN_00d10760(const Object00d10760 *self, Entry00c14000 *entries,
                  const Transform00c14000 *root) /* derived name */
{
    if (self->unknown238 == 0 || self->unknown258 == 0)
        return;
    const Float4A inverse(-root->rotation.x, -root->rotation.y, -root->rotation.z,
                          root->rotation.w);
    const float scaleX = 1.0f / root->scale.x;
    const float scaleY = 1.0f / root->scale.y;
    const float scaleZ = 1.0f / root->scale.z;
    for (unsigned i = 0; i < self->joints.size(); i++) {
        const Joint00d10760 *joint = self->joints.at(i);
        if (joint->enabled == 0)
            continue;
        const Float4A rotation(joint->rotation);
        const Float4 scale(joint->scale);
        Entry00c14000 &entry = entries[i];
        entry.transform.position = FUN_01343bb0(
            Float4A(joint->position.x - root->position.x, joint->position.y - root->position.y,
                    joint->position.z - root->position.z, joint->position.w),
            inverse);
        Float4A product;
        FUN_013439c0(&product, &inverse, &rotation);
        const float lengthSquared = product.x * product.x + product.y * product.y +
                                    product.z * product.z + product.w * product.w;
        if (lengthSquared > 1e-5f * 1e-5f) {
            const float scaleBy = 1.0f / sqrtf(lengthSquared);
            entry.transform.rotation = Float4A(product.x * scaleBy, product.y * scaleBy,
                                               product.z * scaleBy, product.w * scaleBy);
        } else {
            entry.transform.rotation = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        }
        entry.transform.scale =
            Float4A(scale.x * scaleX, scale.y * scaleY, scale.z * scaleZ, scale.w);
        entry.unknown30 = 7;
    }
}
