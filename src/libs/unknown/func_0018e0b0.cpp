/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

// NONMATCHING: one instruction. The first scan's key is loaded ahead of its
// compare (`mov ebx; cmp ebx, r8d`) where the base compares it in memory
// (0x18e123); every other instruction is the base's. Without -g the load
// folds (docs/NOTES.md, Round 101A): the comparator's debug value for `b`
// stands between the load and the compare. ScheduleDAGSDNodes.cpp 866 to 891
// (LLVM 3.3) puts it there when an ordered instruction comes before the
// load, here the index's shift (0x18e118); the 8-byte instances (0x18e1e0,
// 0x18f290) have none and fold. The entries by value and an hkBool result
// change nothing.
// Round 2480X: the fold is the peephole's (PeepholeOptimizer.cpp 551 to 556;
// 517 to 522 drop the load at a debug value). The index's debug value stands
// between the two at selection in 0x18e1e0 as well and is sunk with its copy
// ahead of the peephole: it is not a cause. With the comparator's second
// parameter alone by value the scan is the base's (0x18e110 to 0x18e130) and
// the exchange is not (an `lea` of the element at j, 292 bytes): the pivot's
// debug value is the cause, that form is not the text.
/* The entries' sort (0x18e0b0, called at 0x18dcf8). */
template void hkAlgorithm::quickSortRecursive(PairSortEntry0018d960 *pArr, int d, int h,
                                              PairKeyGreater0018d960 cmpLess);
