/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b06b0.h"

/* FUN_008ef8a0: "CustomWaterTarget"'s constructor: ModifierTarget's
 * (0xca3e70, out of line), the vptr, the held references null, areaSize,
 * areaOffset, applyForce and the empty height range from one constant
 * (0x14e4e40), the depth 1, the heights 0, the base heights' array empty
 * on the calling thread's heap; then the render target's box widened
 * (fitHeights, which the link inlines) and the offsets and scales set (a
 * tail call of FUN_008efa50). */
Object016b06b0::Object016b06b0(const Name &name)
    : Object016b8db8(name), areaSize{1.0f, 1.0f}, areaOffset{0.0f, 0.0f}, applyForce{1.0f, 1.0f},
      heightRange{1.0f, -1.0f}, depth(1.0f), maxSimHeight(0.0f), maxBaseHeight(0.0f),
      baseHeightsWidth(0), baseHeightsHeight(0)
{
    fitHeights(unknown38);
    FUN_008efa50(unknown38);
}
