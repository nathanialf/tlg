/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived name: whether the segment from corner i to corner j is a
 * diagonal of the polygon (its points 4 bytes each, x at +0 and z at +2) */
bool FUN_00b2dd10(int i, int j, int count, const u8 *points, u16 *corners); /* derived name */

/* derived names: a polygon's corners (indices into the points) cut into
 * triangles by ears: bit 15 of a corner marks it as the tip of an ear (the
 * segment from its previous to its next corner a diagonal); while more than
 * three corners remain, the ear with the shortest base (squared, in x and
 * z) is cut off, its triangle written, its tip removed and the two corners
 * beside it marked again; the last three are the last triangle. Returns the
 * triangle count, or minus the count so far when no ear is found. Called
 * from FUN_00b27350 (the tile cache's polygon mesh build). All names
 * derived. */
static const u16 kEar = 0x8000;       /* derived name */
static const u16 kIndexMask = 0x7fff; /* derived name */

static inline int following(int i, int count) /* derived name */
{
    return i + 1 < count ? i + 1 : 0;
}

static inline int preceding(int i, int count) /* derived name */
{
    return i - 1 >= 0 ? i - 1 : count - 1;
}

int FUN_00b2d500(int count, const u8 *points, u16 *corners, u16 *triangles) /* derived name */
{
    int written = 0;
    u16 *out = triangles;

    for (int i = 0; i < count; i++) {
        const int i1 = following(i, count);
        const int i2 = following(i1, count);
        if (FUN_00b2dd10(i, i2, count, points, corners))
            corners[i1] |= kEar;
    }

    while (count > 3) {
        int shortest = -1;
        int best = -1;
        for (int i = 0; i < count; i++) {
            const int i1 = following(i, count);
            if (corners[i1] & kEar) {
                const u8 *p0 = &points[(corners[i] & kIndexMask) * 4];
                const u8 *p2 = &points[(corners[following(i1, count)] & kIndexMask) * 4];
                const int dx = (int)p2[0] - (int)p0[0];
                const int dz = (int)p2[2] - (int)p0[2];
                const int length = dx * dx + dz * dz;
                if (shortest < 0 || length < shortest) {
                    shortest = length;
                    best = i;
                }
            }
        }

        if (best == -1)
            return -written;

        int i = best;
        int i1 = following(i, count);
        const int i2 = following(i1, count);

        *out++ = corners[i] & kIndexMask;
        *out++ = corners[i1] & kIndexMask;
        *out++ = corners[i2] & kIndexMask;
        written++;

        count--;
        for (int k = i1; k < count; k++)
            corners[k] = corners[k + 1];

        if (i1 >= count)
            i1 = 0;
        i = preceding(i1, count);
        if (FUN_00b2dd10(preceding(i, count), i1, count, points, corners))
            corners[i] |= kEar;
        else
            corners[i] &= kIndexMask;

        if (FUN_00b2dd10(i, following(i1, count), count, points, corners))
            corners[i1] |= kEar;
        else
            corners[i1] &= kIndexMask;
    }

    *out++ = corners[0] & kIndexMask;
    *out++ = corners[1] & kIndexMask;
    *out++ = corners[2] & kIndexMask;
    written++;

    return written;
}
