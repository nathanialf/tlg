/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_animationcamera.h"

/* FUN_00afaa90: AnimationCamera's slot 6 (tlg_game_animationcamera.h; its
 * pointer at 0x16b4708 of the vtable at 0x16b46c8): empties the counted
 * reference at +0x1b8, by compare-and-swap. */
void AnimationCamera::slot6()
{
    held1b8.clear();
}
