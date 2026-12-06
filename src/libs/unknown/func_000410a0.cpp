/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_freelist.h"
#include "tlg_lib_unknown.h"

/* The compound shapes' instance array's growth (0x410a0; their constructor
 * calls it twice, 0x4134d and 0x413f0). */
template void
hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>::grow(int growBy);
