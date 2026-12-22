/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7be0.h"

/* FUN_0029b9c0, the constructor: the root's flag 1 set, the asset's name the
 * object's own, the two meshes' names and the measures at their first
 * values, the entries emptied and the other surface dropped */
Object016a7be0::Object016a7be0(const Name &name) : Object01343880(name)
{
    flags16 |= 1;
    assetName = this->name;
    heightNavMeshName = Name("footstep_nm");
    widthNavMeshName = Name("condor_nm");
    maxDistance = 20.0f;
    maxWith = 8.0f;
    ceilDistance = 5.0f;
    ceilStartHeight = 2.0f;
    heightExtent.set(0.5f, 6.0f, 0.5f, 1.0f);
    widthExtent.set(0.5f, 3.0f, 0.5f, 1.0f);
    floorHeightInterval = 0.5f;
    ceilHeightInterval = 1.0f;
    widthInterval = 0.75f;
    gearStride = 5.0f;
    flags = 0;
    flags1fc = 0;
    currentMinWidth = 0.0f;
    currentMaxWidth = 0.0f;
    currentMinCeilHeight = 0.0f;
    currentMaxCeilHeight = 0.0f;
    isReady = 0;
    distance = 20.0f;
    unknown200 = 0;
    entries220 = Array01343a80<Entry016a7be0_220 *>();
    Ai2SurfaceAbstractExt.clear();
}

/* FUN_0029c360, the complete destructor (tlg_game_object016a7be0.h): the
 * reference at +0x238 emptied by compare-and-swap, the arrays at +0x118
 * and +0x148 to +0x1d8 emptied with their blocks given back, the entries
 * at +0x220 deleted from the front, each taken out of the array after it
 * (the rest moved down), then the members released, last first, and
 * Object016b9108's body. FUN_0029ce60, slot 1, is the deleting one. */
Object016a7be0::~Object016a7be0()
{
    Ai2SurfaceAbstractExt.clear();
    basePath.clear();
    floorHeights.clear();
    validFloorHeights.clear();
    ceilHeights.clear();
    rightMargins.clear();
    leftMargins.clear();
    widths.clear();
    gearLimits.clear();
    while (entries220.size()) {
        delete entries220[0];
        entries220.removeAt(0);
    }
}
