/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The constraint groups sorted, the costliest first (0xc6630 calls it under
 * the timer "TtSort"). */
template void hkAlgorithm::explicitStackQuickSort(ConstraintGroups000c6630::Group *pArr,
                                                  int numElem,
                                                  ConstraintGroups000c6630::CostGreater cmpLess);
