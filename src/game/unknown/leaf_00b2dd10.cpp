/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: plane geometry on a polygon's points (4 bytes each, x at
 * +0 and z at +2, unsigned), all inlined into FUN_00b2dd10 */
static inline int twiceArea(const u8 *a, const u8 *b, const u8 *c) /* derived name */
{
    return ((int)b[0] - (int)a[0]) * ((int)c[2] - (int)a[2]) -
           ((int)c[0] - (int)a[0]) * ((int)b[2] - (int)a[2]);
}

static inline bool onlyOne(bool x, bool y) /* derived name */
{
    return !x ^ !y;
}

static inline bool turnsLeft(const u8 *a, const u8 *b, const u8 *c) /* derived name */
{
    return twiceArea(a, b, c) < 0;
}

static inline bool turnsLeftOrStraight(const u8 *a, const u8 *b, const u8 *c) /* derived name */
{
    return twiceArea(a, b, c) <= 0;
}

static inline bool inLine(const u8 *a, const u8 *b, const u8 *c) /* derived name */
{
    return twiceArea(a, b, c) == 0;
}

/* derived name: the segments ab and cd cross at a point inside both */
static bool crossProperly(const u8 *a, const u8 *b, const u8 *c, const u8 *d) /* derived name */
{
    if (inLine(a, b, c) || inLine(a, b, d) || inLine(c, d, a) || inLine(c, d, b))
        return false;
    return onlyOne(turnsLeft(a, b, c), turnsLeft(a, b, d)) &&
           onlyOne(turnsLeft(c, d, a), turnsLeft(c, d, b));
}

/* derived name: c lies on the segment ab */
static bool onSegment(const u8 *a, const u8 *b, const u8 *c) /* derived name */
{
    if (!inLine(a, b, c))
        return false;
    if (a[0] != b[0])
        return ((a[0] <= c[0]) && (c[0] <= b[0])) || ((a[0] >= c[0]) && (c[0] >= b[0]));
    return ((a[2] <= c[2]) && (c[2] <= b[2])) || ((a[2] >= c[2]) && (c[2] >= b[2]));
}

static bool segmentsMeet(const u8 *a, const u8 *b, const u8 *c, const u8 *d) /* derived name */
{
    if (crossProperly(a, b, c, d))
        return true;
    if (onSegment(a, b, c) || onSegment(a, b, d) || onSegment(c, d, a) || onSegment(c, d, b))
        return true;
    return false;
}

static bool samePlace(const u8 *a, const u8 *b) /* derived name */
{
    return a[0] == b[0] && a[2] == b[2];
}

static inline int following(int i, int count) /* derived name */
{
    return i + 1 < count ? i + 1 : 0;
}

static inline int preceding(int i, int count) /* derived name */
{
    return i - 1 >= 0 ? i - 1 : count - 1;
}

/* derived name: the segment from corner i to corner j meets no edge of the
 * polygon that does not touch either end */
static bool clearOfEdges(int i, int j, int count, const u8 *points,
                         const u16 *corners) /* derived name */
{
    const u8 *d0 = &points[(corners[i] & 0x7fff) * 4];
    const u8 *d1 = &points[(corners[j] & 0x7fff) * 4];
    for (int k = 0; k < count; k++) {
        const int k1 = following(k, count);
        if (!((k == i) || (k1 == i) || (k == j) || (k1 == j))) {
            const u8 *p0 = &points[(corners[k] & 0x7fff) * 4];
            const u8 *p1 = &points[(corners[k1] & 0x7fff) * 4];
            if (samePlace(d0, p0) || samePlace(d1, p0) || samePlace(d0, p1) || samePlace(d1, p1))
                continue;
            if (segmentsMeet(d0, d1, p0, p1))
                return false;
        }
    }
    return true;
}

/* derived name: corner j lies inside the angle of the polygon at corner i */
static bool insideAngle(int i, int j, int count, const u8 *points,
                        const u16 *corners) /* derived name */
{
    const u8 *pi = &points[(corners[i] & 0x7fff) * 4];
    const u8 *pj = &points[(corners[j] & 0x7fff) * 4];
    const u8 *after = &points[(corners[following(i, count)] & 0x7fff) * 4];
    const u8 *before = &points[(corners[preceding(i, count)] & 0x7fff) * 4];
    if (turnsLeftOrStraight(before, pi, after))
        return turnsLeft(pi, pj, before) && turnsLeft(pj, pi, after);
    return !(turnsLeftOrStraight(pi, pj, after) && turnsLeftOrStraight(pj, pi, before));
}

/* derived names: whether the segment from corner i to corner j is a
 * diagonal of the polygon: inside the angle at i and clear of the edges.
 * Called from FUN_00b2d500 (three sites). */
// NONMATCHING: 44/490 (1372 against 1648 bytes): equal through the angle test's first loads;
// the base keeps the points pointer on the stack (`mov [rsp - 8], rcx`) and tests the edge
// loop's touching cases and the on-segment cases with more blocks (a branch per compare of
// zero-extended bytes, `cmp; ja; movzx; cmp; jbe`) where the build folds them. Not worked:
// the helpers' forms are a first reading of the bytes.
bool FUN_00b2dd10(int i, int j, int count, const u8 *points, u16 *corners) /* derived name */
{
    return insideAngle(i, j, count, points, corners) && clearOfEdges(i, j, count, points, corners);
}
