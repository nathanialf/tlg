/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016adf60.h"

// NONMATCHING: _ZN14Object016adf60C1ERK4Name (0x7b2850), 24/110 in a mini with leaf_0139e0d0,
// leaf_00cb65f0, leaf_00c5a000 and float4_points (round 1882C): its +0x80 to +0xab are VolumeExt's
// (tlg_game_rigidbodyext.h: centerOfMass, invInertiaTensor and the three flags, registered), the
// residual the creators FUN_00cd7490, FUN_00ccafe0 and FUN_00e8ed90 share (their notes): the base's
// (1, 0, 0, 0) at +0x8c and +0x9c built as integers, +0x80 alone and +0x84/+0x88 one 8-byte store.
/* derived names: the constructor (FUN_007b2850): the bases' constructors
 * inlined, the members set, the reference at +0xe8 set to a new object of
 * room 0x80, +0xf0 and +0x120 set again and the two ints at +0x5c and +0x60
 * cleared through their setters */
Object016adf60::Object016adf60(const Name &name)
    : VolumeExt(name, 2), rotationb0(0.0f, 0.0f, 0.0f, 1.0f), rotationc0(0.0f, 0.0f, 0.0f, 1.0f),
      unknownd0(1.0f), unknownd4(0), unknowndc(0), unknowne0(0), unknownf0(0), unknown120(-1.0f),
      unknown124(0)
{
    unknowne8.set(FUN_00c63220(0x80));
    unknownf0 = 0;
    unknown120 = 0.1f;
    setSelfFilter(0);
    setTargetFilter(0);
}

/* derived names: the complete destructor: FUN_007b2c00 first, then the
 * reference at +0xe8 released and the base's destructor run as a tail call;
 * FUN_007b2b40, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016adf60::~Object016adf60()
{
    FUN_007b2c00(this);
}
