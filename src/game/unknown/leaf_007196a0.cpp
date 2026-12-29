/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_vector.h"

extern const Type00503fb0 *D_5946918; /* derived name: the snooper's type */

/* the character's file's VECTOR_W and the constant behind it */
extern Vector4 D_5816ca0;
extern Vector4 D_5816cb0;

void FUN_00733470(CustomProxyExt *self); /* derived name */

/* derived name: the character put back: its node taken from what it hangs under to the world with the turn
 * and the place it has there, the node's snooper asked to suspend; then the moves of the step, both
 * collections and the animation followed emptied, and what FUN_00733470 puts back. Called where the step
 * is left (0x7249c5) and by two of the dynamics (FUN_007656f0, FUN_00778080) */
void FUN_007196a0(CustomProxyExt *self)
{
    if (Object016b85e0 *holder = self->node) {
        Object016b85e0 *world = D_5938c40->world.get();
        if (world && holder->parent && holder->parent != world) {
            const Float4Data &turnLanes = holder->unknown140.xyzw;
            const Float4A rotation(turnLanes);
            const Float4Data &placeLanes = holder->unknown120;
            const Float4A position(placeLanes);
            FUN_00c55dd0(holder, world, 0);
            FUN_00c57f00(holder, &rotation);
            FUN_00c57c10(holder, &position);
        }
        if (Object00cf14d0 *snooper = static_cast<Object00cf14d0 *>(holder->component(D_5946918)))
            snooper->requests4c |= 1;
    }
    self->rotDeltaOs.xyzw = Float4A(D_5816ca0);
    self->posDeltaOs = Float4A(D_5816ca0);
    self->rotDelta.xyzw = Float4A(D_5816ca0);
    self->posDelta = Float4A(D_5816ca0);
    self->preProcessRotDelta.xyzw = Float4A(D_5816ca0);
    self->preProcessPosDelta = Float4A(D_5816ca0);
    self->lastRotDelta.xyzw = Float4A(D_5816ca0);
    self->lastPosDelta = Float4A(D_5816ca0);
    self->groundVelocity = Float4A(D_5816ca0);
    self->landNormal = Float4A(D_5816cb0);
    self->velocity = Float4A(D_5816ca0);
    FUN_00214e10(&self->unknown14d0);
    FUN_00214e10(&self->demoOffset);
    self->followed1a50.clear();
    self->previous1b90 = Float4A(D_5816ca0);
    FUN_00733470(self);
}
