/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cdce0.h"

/* derived names: the class's constructor, out of line (its creator
 * FUN_009b5f30 calls it): the root built from the name, the arrays empty
 * with their owner's index, then the values. Defining it here emits the
 * vtable and the inline destructor with it. */
Object016cdce0::Object016cdce0(const Name &name)
    : Object016b9108(name), strokeHandEnableLimit(1),
      strokeHandQueryAabbSize(1.0f, 0.5f, 1.0f, 1.0f),
      strokeHandQueryAabbOffset(0.0f, 1.0f, 0.0f, 1.0f), crouchFittingRaycastRadius(0.03f),
      crouchFittingRaycastTop(0.23f), crouchFittingRaycastBottom(0.0f),
      crouchFittingPosInterpSpeed(20.0f), touchWallASVOffset(0.0f, 0.7f, 0.0f, 0.0f),
      touchWallASVScale(0.5f, 0.35f, 0.5f, 1.0f), debugDraw(0)
{
}
