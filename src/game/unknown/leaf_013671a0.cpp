/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rigidbodyext.h"

/* derived name: the complete destructor: the body is empty; the two
 * counted references are released, the one at +0x70 first, then
 * PhysicsExt's destructor runs as a tail call. The destructor is the
 * class's key function, so this file emits the vtable. */
VolumeExt::~VolumeExt() {}

/* derived names: the constructor (tlg_game_rigidbodyext.h), inlined by the
 * link wherever a derived class is built */
VolumeExt::VolumeExt(const Name &name, int physicsType)
    : PhysicsExt(name, physicsType), targetFilter(D_5946608 ? 0xc7001b : 0x5b), nonContactGroup(0),
      centerOfMass(VOLUME_ORIGIN), invInertiaTensor(VOLUME_ORIGIN), volumeFlags(0), impulseFlags(0),
      userFlags(0)
{
    selfFilter = 2;
}

/* derived name: the reference to the shape let go */
void VolumeExt::clearPhysicsShape()
{
    PhysicsShape.clear();
}
