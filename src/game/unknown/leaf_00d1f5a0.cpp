/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba0e8.h"

/* derived names: slot 10 of the RagdollPenetrationSolver's vtable (0x16ba0e8; its pointer at
 * 0x16ba148), stored by FUN_00d1dfa0 and FUN_00d1e230: where the ragdoll is active (+0x238)
 * and the solver marked (+0x34), the ragdoll's snooper (+0x4b0) is none or has bit 0 of its
 * requests (+0x4c) clear, and the solver's immediateMode (+0xac) is 0, the solver and the
 * ragdoll are passed to FUN_00d1e440, a tail call. The callee's return type is not traced. */
void FUN_00d1e440(Object016ba0e8 *object, Object016d2178 *ragdoll); /* derived name */

void FUN_00d1f5a0(Object016ba0e8 *self, Object016d2178 *ragdoll) /* derived name */
{
    if (ragdoll->active == 0 || self->unknown34 == 0)
        return;
    Object00cf14d0 *snooper = ragdoll->held4b0.get();
    if (snooper && (snooper->requests4c & 1))
        return;
    if (self->immediateMode == 0)
        FUN_00d1e440(self, ragdoll);
}
