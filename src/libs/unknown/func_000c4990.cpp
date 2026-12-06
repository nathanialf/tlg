/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The gathered constraints' entries sorted by cell pair, then by constraint
 * (0xc6470 calls it under the timer "TtSort"). */
template void
hkAlgorithm::explicitStackQuickSort(ConstraintGather000c5e30::Entry *pArr, int numElem,
                                    hkAlgorithm::less<ConstraintGather000c5e30::Entry> cmpLess);
