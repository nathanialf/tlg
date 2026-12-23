/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7880.h"

/* derived name: slot 6 of the vtable at 0x16ade08: a started constraint's time
 * goes on and its limits are kept; the same body as RagdollNodeConstraintParent's */
void RagdollNodeConstraintDirect::slot6(const Quaternion &, const Float4A &, float elapsed)
{
    if (isActive) {
        elapsedTime += elapsed;
        FUN_007a86a0();
    }
}
