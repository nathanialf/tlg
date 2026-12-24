/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"
#include "tlg_hk_algorithm.h"

/* The boxes' sort by their minimum x (0x13de80 and 0x196720 sort with it). */
template void hkAlgorithm::quickSortRecursive(hkAabb16 *pArr, int d, int h,
                                              hkAlgorithm::less<hkAabb16> cmpLess);
