/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7be0.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_5829020; /* derived name: the AI's type (leaf_00aaef50.cpp) */
extern Type00503fb0 *D_57caf68; /* derived name: Object016a7be0's type */

/* derived name: slot 9: nothing when the surface has its other surface;
 * else one made, given this one's asset name, and the eight arrays emptied
 * and put on the heap of the node's AI */
void Object016a7be0::slot9()
{
    if (Ai2SurfaceAbstractExt.get())
        return;
    Object016b2930 *const ai = static_cast<Object016b2930 *>(node->component(D_5829020));
    Ai2SurfaceAbstractExt.set(
        static_cast<Object016a7be0 *>(FUN_00cbc5a0(D_5945a38, D_57caf68, Name(), 0)));
    Ai2SurfaceAbstractExt.get()->assetName = assetName;
    basePath.clear();
    floorHeights.clear();
    validFloorHeights.clear();
    ceilHeights.clear();
    rightMargins.clear();
    leftMargins.clear();
    widths.clear();
    gearLimits.clear();
    basePath.setHeap(ai->heap.get());
    floorHeights.setHeap(ai->heap.get());
    validFloorHeights.setHeap(ai->heap.get());
    ceilHeights.setHeap(ai->heap.get());
    rightMargins.setHeap(ai->heap.get());
    leftMargins.setHeap(ai->heap.get());
    widths.setHeap(ai->heap.get());
    gearLimits.setHeap(ai->heap.get());
}
