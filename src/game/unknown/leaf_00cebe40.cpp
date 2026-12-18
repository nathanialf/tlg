/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_object01388080.h"

void FUN_00ce2500(CommandQueue05938c40 *queue,
                  const Ref00503fb0<PhysicsExt> &component); /* derived name */

/* PhysicsExt's slot 7: passes a counted reference to the component, held
 * for the call, to FUN_00ce2500 with the queue at +0xb0 of the object the
 * pointer at 0x5938c40 holds (0xcebe61). RigidBodyExt's slot 7
 * (leaf_013b3380.cpp) and Object016ac7c8's (leaf_00719ab0.cpp) call it */
void PhysicsExt::FUN_001af750()
{
    FUN_00ce2500(D_5938c40->queue, Ref00503fb0<PhysicsExt>(this));
}
