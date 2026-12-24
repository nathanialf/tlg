/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The next triangle of the hull's list. FUN_001522a0 walks the list with it
 * from FUN_000b6d10's first until it returns null. derived name. */
hkgpConvexHullTriangle *hkgpConvexHull::FUN_000b6d00(const hkgpConvexHullTriangle *triangle) const
{
    return triangle->next;
}
