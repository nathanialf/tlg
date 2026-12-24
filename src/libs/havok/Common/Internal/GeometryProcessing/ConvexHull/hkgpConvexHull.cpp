/* src/libs/havok/Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.cpp:
 * the file its assert names (config/homes.base.txt, FUN_000b8d50). */
#include "tlg_lib_unknown.h"

/* The last store of the four flags from +8 stands last: the zero half at +0xc
 * (0xb3455) beside the byte at +0xe (0xb345b) forms only then. Which of the
 * four it is, the bytes do not tell: flagB is inferred. */
hkgpConvexHull::BuildConfig::BuildConfig()
{
    flag0 = false;
    flag1 = false;
    value4 = 0.99999f;
    flag8 = false;
    flag9 = true;
    flagA = false;
    flagC = false;
    flagD = false;
    flagE = false;
    flagB = true;
}

hkgpConvexHull::ExpandConfig::ExpandConfig() : unknown0(1), unknown4(0.00001f), unknown8(0.0f) {}

int hkgpConvexHull::FUN_000b6bf0() const /* derived name */
{
    return data->numVertices;
}

hkgpConvexHullTriangle *hkgpConvexHull::FUN_000b6d10() const /* derived name */
{
    return data->firstTriangle;
}

hkgpConvexHullVertex *hkgpConvexHull::FUN_000b6d20(const hkgpConvexHullTriangle *triangle,
                                                   int index) const /* derived name */
{
    return triangle->vertices[index];
}

/* derived name: the hull's dimension (called at 0x152512, 0x15253d and
 * 0x1525bf by hknpConvexPolytopeShape's builder). */
int hkgpConvexHull::FUN_000b8a80() const /* derived name */
{
    return data->dimension;
}
