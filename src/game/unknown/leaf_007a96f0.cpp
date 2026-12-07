/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00774560.h"

/* derived names: a joint's placement, 0x40 bytes: its position at +0x0 and
 * its rotation at +0x10 */
struct Joint007a96f0 { /* derived name */
    Float4A position;  /* +0x0, derived name */
    Float4A rotation;  /* +0x10, derived name */
    u8 unknown20[0x20];
};

/* derived names: the joints' owner: their placements at +0x40 and a byte of
 * flags for each at +0x48, bit 1 set while a placement is stale
 * (FUN_00c14490 brings it up to date) */
struct Joints007a96f0 { /* derived name */
    u8 unknown0[0x40];
    Joint007a96f0 *placements; /* +0x40, derived name */
    u8 *flags;                 /* +0x48, derived name */
};

struct Object007a96f0 { /* derived name */
    u8 unknown0[0x28];
    float unknown28; /* +0x28 */
    u8 unknown2c[4];
    int unknown30; /* +0x30 */
    u8 unknown34[0x84];
    Joints007a96f0 *joints; /* +0xb8, derived name */
    u8 unknownc0[0x8];
    unsigned joint; /* +0xc8, derived name */
};

void FUN_00c14490(Joints007a96f0 *joints, unsigned joint); /* derived name */
void FUN_007a7ef0(Object007a96f0 *self, const Float4A *rotation,
                  const Float4A *position); /* derived name */
void FUN_007a86a0(Object007a96f0 *self);    /* derived name */

/* derived names: a virtual slot (its address at 0x16add58): when the int at
 * +0x30 is set, the float argument is added to the float at +0x28 and the
 * object placed from its joint (brought up to date when stale): the joint's
 * position turned by `rotation` and moved by `offset`, the joint's rotation
 * after `rotation`, both handed to FUN_007a7ef0; then FUN_007a86a0 as
 * leaf_007aa080.cpp's. Class and method unknown. */
void FUN_007a96f0(Object007a96f0 *self, const Float4A &rotation, const Vector0077bac0 &offset,
                  float value) /* derived name */
{
    if (self->unknown30) {
        self->unknown28 += value;
        Joints007a96f0 *joints = self->joints;
        unsigned joint = self->joint;
        if (joints->flags[joint] & 2) {
            FUN_00c14490(joints, joint);
            joints->flags[joint] &= ~2;
        }
        const Joint007a96f0 &placement = joints->placements[joint];
        Float4A position = offset + FUN_01343bb0(placement.position, rotation);
        Float4A product;
        FUN_013439c0(&product, &rotation, &placement.rotation);
        FUN_007a7ef0(self, &product, &position);
        FUN_007a86a0(self);
    }
}
