/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include <float.h>

#include "tlg_game_object016b5608.h"
#include "tlg_game_navvector.h"

/* derived names: the lesser and the greater of two values, a value held
 * between two bounds, and whether two boxes meet (in the box tree's units
 * or in the world's) */
static inline float lesser(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

static inline float greater(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

static inline float clampTo(float v, float low, float high) /* derived name */
{
    return v < low ? low : (v > high ? high : v);
}

static inline bool unitBoxesMeet(const u16 *aLow, const u16 *aHigh, const u16 *bLow,
                                 const u16 *bHigh) /* derived name */
{
    bool meet = true;
    meet = (aLow[0] > bHigh[0] || aHigh[0] < bLow[0]) ? false : meet;
    meet = (aLow[1] > bHigh[1] || aHigh[1] < bLow[1]) ? false : meet;
    meet = (aLow[2] > bHigh[2] || aHigh[2] < bLow[2]) ? false : meet;
    return meet;
}

static inline bool boxesMeet(const float *aLow, const float *aHigh, const float *bLow,
                             const float *bHigh) /* derived name */
{
    bool meet = true;
    meet = (aLow[0] > bHigh[0] || aHigh[0] < bLow[0]) ? false : meet;
    meet = (aLow[1] > bHigh[1] || aHigh[1] < bLow[1]) ? false : meet;
    meet = (aLow[2] > bHigh[2] || aHigh[2] < bLow[2]) ? false : meet;
    return meet;
}

/* With a box tree the box is clamped to the tile, taken to the tree's units
 * (the low corner rounded down to even, the high one up to odd) and the
 * tree walked: a leaf that meets it is kept, a node that does not meet it
 * and is not a leaf skips its subtree. Without one every face but the
 * shortcuts' is bounded from its points and kept where it meets the box.
 * Defined inline with its one caller (the module's link keeps an external
 * definition out of line; the base inlined it). Inlined into FUN_00b26140. */
inline int Table016b5608::collectFacesInBox(const Entry016b5608 *tile, const float *low,
                                            const float *high, u32 *references, int capacity) const
{
    if (tile->boxes) {
        const BoxNode016b5608 *node = &tile->boxes[0];
        const BoxNode016b5608 *end = &tile->boxes[tile->info->boxCount];
        const float *tileLow = tile->info->low;
        const float *tileHigh = tile->info->high;
        const float scale = tile->info->boxScale;

        const float lowX = clampTo(low[0], tileLow[0], tileHigh[0]) - tileLow[0];
        const float lowY = clampTo(low[1], tileLow[1], tileHigh[1]) - tileLow[1];
        const float lowZ = clampTo(low[2], tileLow[2], tileHigh[2]) - tileLow[2];
        const float highX = clampTo(high[0], tileLow[0], tileHigh[0]) - tileLow[0];
        const float highY = clampTo(high[1], tileLow[1], tileHigh[1]) - tileLow[1];
        const float highZ = clampTo(high[2], tileLow[2], tileHigh[2]) - tileLow[2];
        u16 unitLow[3], unitHigh[3];
        unitLow[0] = static_cast<u16>(scale * lowX) & 0xfffe;
        unitLow[1] = static_cast<u16>(scale * lowY) & 0xfffe;
        unitLow[2] = static_cast<u16>(scale * lowZ) & 0xfffe;
        unitHigh[0] = static_cast<u16>(scale * highX + 1) | 1;
        unitHigh[1] = static_cast<u16>(scale * highY + 1) | 1;
        unitHigh[2] = static_cast<u16>(scale * highZ + 1) | 1;

        const u32 base = referenceOf(tile);
        int n = 0;
        while (node < end) {
            const bool meet = unitBoxesMeet(unitLow, unitHigh, node->low, node->high);
            const bool leaf = node->face >= 0;
            if (leaf && meet) {
                if (n < capacity)
                    references[n++] = base | static_cast<u32>(node->face);
            }
            if (meet || leaf)
                node++;
            else
                node += -node->face;
        }
        return n;
    }

    float faceLow[3], faceHigh[3];
    int n = 0;
    const u32 base = referenceOf(tile);
    for (int i = 0; i < tile->info->faceCount; ++i) {
        const Face016b5608 *face = &tile->faces[i];
        if ((face->kindBits >> 6) == 1)
            continue;
        const float *point = &tile->points[face->vertices[0] * 3];
        faceLow[0] = faceHigh[0] = point[0];
        faceLow[1] = faceHigh[1] = point[1];
        faceLow[2] = faceHigh[2] = point[2];
        for (int j = 1; j < face->cornerCount; ++j) {
            point = &tile->points[face->vertices[j] * 3];
            faceLow[0] = lesser(faceLow[0], point[0]);
            faceLow[1] = lesser(faceLow[1], point[1]);
            faceLow[2] = lesser(faceLow[2], point[2]);
            faceHigh[0] = greater(faceHigh[0], point[0]);
            faceHigh[1] = greater(faceHigh[1], point[1]);
            faceHigh[2] = greater(faceHigh[2], point[2]);
        }
        if (boxesMeet(low, high, faceLow, faceHigh)) {
            if (n < capacity)
                references[n++] = base | static_cast<u32>(i);
        }
    }
    return n;
}

/* derived names: the faces of the tile within the box of the given half
 * sizes round the centre (at most 128), and of them the one whose nearest
 * point is closest to the centre; that point is stored when asked for and
 * the face's reference returned, 0 when none. Called by FUN_00b25eb0 and
 * FUN_00b27350. */
// NONMATCHING: equal in the module, refused by the layout (land817): its two calls to nearestPointOnFace (0x570, 0x66e) have no
// target in the base; the callee is not a function of its own there at the place the build puts it.
u32 Table016b5608::findNearestFace(const Entry016b5608 *tile, const float *centre, float halfX,
                                   float halfY, float halfZ, float *nearest) const
{
    float low[3], high[3];
    low[0] = centre[0] - halfX;
    low[1] = centre[1] - halfY;
    low[2] = centre[2] - halfZ;
    high[0] = centre[0] + halfX;
    high[1] = centre[1] + halfY;
    high[2] = centre[2] + halfZ;

    u32 faces[128];
    const int count = collectFacesInBox(tile, low, high, faces, 128);

    u32 found = 0;
    float foundDistance = FLT_MAX;
    for (int i = 0; i < count; ++i) {
        const u32 ref = faces[i];
        float point[3];
        nearestPointOnFace(tile, faceIndexOf(ref), centre, point);
        const float distance = navSquaredDistance(centre, point);
        if (distance < foundDistance) {
            if (nearest)
                navCopyPoint(nearest, point);
            foundDistance = distance;
            found = ref;
        }
    }
    return found;
}
