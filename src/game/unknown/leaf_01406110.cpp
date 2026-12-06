/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a box kept as its centre and half extent, set by its
 * first box and grown by each one after (FUN_01406110). Not traced
 * further. */
struct Bounds01406110 { /* derived name */
    u8 unknown0[0x38];
    int valid; /* +0x38: set once the first box is taken */
    u8 unknown3c[4];
    Float4 center; /* +0x40 */
    Float4 extent; /* +0x50: half the size on each axis */
};

/* derived name: the box from `min` to `max` taken in (the first one as it
 * is, each after it joined with the box held so far), its w the lowest
 * corner's */
// NONMATCHING: 303 bytes against 317 (round 1016C, two compiles): every operation is the
// base's, but the base reads max's three lanes before min's at the entry, loads the
// held box's six floats before the joins' arithmetic and keeps `valid = 1; ret` in
// each arm (tail duplicated) where this build jumps to one shared tail. Float4
// locals copied from min and max make their lanes integer loads (the copy
// constructor's loads only stored); the lanes are read as floats here.
void FUN_01406110(Bounds01406110 *self, const Float4 &min, const Float4 &max) /* derived name */
{
    const float minX = min.x;
    const float minY = min.y;
    const float minZ = min.z;
    const float minW = min.w;
    const float maxX = max.x;
    const float maxY = max.y;
    const float maxZ = max.z;
    if (self->valid) {
        const Float4 &center = self->center;
        const Float4 &extent = self->extent;
        const float loX = minX < center.x - extent.x ? minX : center.x - extent.x;
        const float hiX = maxX > center.x + extent.x ? maxX : center.x + extent.x;
        const float loY = minY < center.y - extent.y ? minY : center.y - extent.y;
        const float hiY = maxY > center.y + extent.y ? maxY : center.y + extent.y;
        const float loZ = minZ < center.z - extent.z ? minZ : center.z - extent.z;
        const float hiZ = maxZ > center.z + extent.z ? maxZ : center.z + extent.z;
        const float x = (loX + hiX) * 0.5f;
        const float y = (loY + hiY) * 0.5f;
        const float z = (loZ + hiZ) * 0.5f;
        self->center = Float4(x, y, z, minW);
        self->extent = Float4(hiX - x, hiY - y, hiZ - z, minW);
    } else {
        self->center =
            Float4((minX + maxX) * 0.5f, (minY + maxY) * 0.5f, (minZ + maxZ) * 0.5f, minW);
        self->extent =
            Float4((maxX - minX) * 0.5f, (maxY - minY) * 0.5f, (maxZ - minZ) * 0.5f, max.w);
    }
    self->valid = 1;
}
