/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The records' sort by key (0x14a990 sorts what it filled, 0x14aa32). The
 * key is a member struct, so the swap's tail copy (clang's field memcpy from
 * `key` to `index`, 18 bytes) takes its own address. */
template void hkAlgorithm::quickSortRecursive(SortRecord0014a340 *pArr, int d, int h,
                                              hkAlgorithm::less<SortRecord0014a340> cmpLess);
