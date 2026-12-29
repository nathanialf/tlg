/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016b06b0.h"

/* derived name: the smallest power of two that holds the count less one
 * (1 for 1): `cmp esi, 1; je; add esi, -2`, the bits smeared down, `inc`
 * (0x8efbc3 to 0x8efbed, four times in FUN_008efa50) */
static inline unsigned roundedSize(unsigned count)
{
    unsigned size = 1;
    if (count != 1) {
        count -= 2;
        count |= count >> 1;
        count |= count >> 2;
        count |= count >> 4;
        count |= count >> 8;
        count |= count >> 16;
        size = count + 1;
    }
    return size;
}

/* derived names: the scale of the node that holds the render target passed (ones
 * without one) kept at +0x50; then, for each of the two held objects, an
 * offset and a scale from its size in cells (the grid's own once it has
 * one, else the size asked for, at least 4, rounded to a power of two)
 * times the size of a cell (at least 0.001), which the object is given
 * too. Without the first held object the first pair comes from the passed
 * object's corners, or is zeros and ones; without the second, the second
 * pair is zeros and the vector at 0x1539890. */
// NONMATCHING: 199/238 single-unit at the base's size (1064 bytes; round 1775E, four compiles):
// both held objects' blocks are the base's. Left: (1) the scale's x is in xmm2 (the register the
// 1.0f is loaded in, 0x8efa50) and z in xmm3 in the base, exchanged here, and with them the two
// origins' xmm8 / xmm9; (2) the corners' block (0x8efaf5 to 0x8efb55): the base loads low.x,
// high.x, low.z, high.z, then `high - low`, `low * scale` for x, the same for z, the extents'
// products, the two sums, the two differences from 0.75; here the two differences come first and
// the products after (the same instructions in another order: three source orders tried, the
// order of the locals does not move it); (3) one `vcvtsi2ss` three instructions later in the
// second block (0x8efddb).
void Object016b06b0::FUN_008efa50(const Target016b8db8 *target)
{
    float x = 1.0f;
    float y = 1.0f;
    float z = 1.0f;
    if (target && target->unknown30) {
        const Object016b85e0 *node = target->node;
        x = node->worldScale.x;
        y = node->worldScale.y;
        z = node->worldScale.z;
    }
    scale50 = Float4A(x, y, z, 1.0f);
    const float originX_ = x * areaOffset[0];
    const float originZ_ = z * areaOffset[1];
    if (Object016b54b8 *first = held40.get()) {
        const float cell = std::max(0.001f, first->gridSpace);
        unsigned width;
        unsigned height;
        if (first->unknown50 && first->unknown30) {
            width = first->unknown54;
            height = first->unknown58;
        } else {
            const float askedWidth = std::max(first->tessellation.x, 4.0f);
            const float askedHeight = std::max(first->tessellation.y, 4.0f);
            width = roundedSize(unsigned(askedWidth));
            height = roundedSize(unsigned(askedHeight));
        }
        const float extentX_ = float(width) * cell;
        const float extentZ_ = float(height) * cell;
        const float offsetX_ = extentX_ * 0.5f - originX_;
        const float offsetZ_ = extentZ_ * 0.5f - originZ_;
        offset60 = Float4A(offsetX_, 0.0f, offsetZ_, 1.0f);
        scale70 = Float4A(1.0f / extentX_, 1.0f, 1.0f / extentZ_, 1.0f / cell);
        areaSize[0] = extentX_;
        areaSize[1] = extentZ_;
        first->widtha8 = extentX_;
        first->heightac = extentZ_;
        first->centreXb0 = offsetX_;
        first->centreZb4 = offsetZ_;
        first->columnb8 = 0;
        first->rowbc = 0;
    } else if (target) {
        const float lowX = target->bboxMin.x;
        const float highX = target->bboxMax.x;
        const float lowZ = target->bboxMin.z;
        const float highZ = target->bboxMax.z;
        const float sizeX = highX - lowX;
        const float positionX = lowX * x;
        const float sizeZ = highZ - lowZ;
        const float positionZ = lowZ * z;
        const float extentX_ = sizeX * x + 1.5f;
        const float extentZ_ = sizeZ * z + 1.5f;
        const float offsetX_ = 0.75f - positionX;
        const float offsetZ_ = 0.75f - positionZ;
        offset60 = Float4A(offsetX_, 0.0f, offsetZ_, 1.0f);
        scale70 = Float4A(1.0f / extentX_, 1.0f, 1.0f / extentZ_, 1.0f);
        areaSize[0] = extentX_;
        areaSize[1] = extentZ_;
    } else {
        offset60 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        scale70 = Float4A(1.0f, 1.0f, 1.0f, 1.0f);
        areaSize[0] = 1.0f;
        areaSize[1] = 1.0f;
    }
    if (Object016b54b8 *second = held48.get()) {
        const float cell = std::max(0.001f, second->gridSpace);
        unsigned width;
        unsigned height;
        if (second->unknown50 && second->unknown30) {
            width = second->unknown54;
            height = second->unknown58;
        } else {
            const float askedWidth = std::max(second->tessellation.x, 4.0f);
            const float askedHeight = std::max(second->tessellation.y, 4.0f);
            width = roundedSize(unsigned(askedWidth));
            height = roundedSize(unsigned(askedHeight));
        }
        const float extentX_ = float(width) * cell;
        const float extentZ_ = float(height) * cell;
        const float offsetX_ = extentX_ * 0.5f - originX_;
        const float offsetZ_ = extentZ_ * 0.5f - originZ_;
        offset80 = Float4A(offsetX_, 0.0f, offsetZ_, 1.0f);
        scale90 = Float4A(1.0f / extentX_, 1.0f, 1.0f / extentZ_, 1.0f / cell);
        second->widtha8 = extentX_;
        second->heightac = extentZ_;
        second->centreXb0 = offsetX_;
        second->centreZb4 = offsetZ_;
        second->columnb8 = 0;
        second->rowbc = 0;
    } else {
        offset80 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        scale90 = Float4A(0.125f, 1.0f, 0.125f, 1.0f);
    }
}
