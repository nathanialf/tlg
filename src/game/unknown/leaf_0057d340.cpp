/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"

/* FUN_0057d340: slot 7 of the vtable at 0x16ab758 (its pointer at 0x16ab7a0):
 * the base class's slot 7 (FUN_00be0150), then FUN_0057d360 */
void CustomAnimationClip::slot7()
{
    AnimationClip::slot7();
    FUN_0057d360(this);
}
