/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_types.h"

/* A second entry 0x18d960 builds on its stack to sort (derived names), 16
 * bytes: its index, two ids and the key it is sorted by, the sum of the
 * ints at +0x28 of the two ids' objects (0x18dca0 to 0x18dcd9). */
struct PairSortEntry0018d960 /* derived name */
{
    int index;
    int idA;
    int idB;
    int key;
};

/* The entries' order, the larger key first. derived name. */
struct PairKeyGreater0018d960 /* derived name */
{
    bool operator()(const PairSortEntry0018d960 &a, const PairSortEntry0018d960 &b) const
    {
        return a.key > b.key;
    }
};

// NONMATCHING: one instruction. The first scan's key is loaded ahead of its
// compare (`mov ebx; cmp ebx, r8d`) where the base compares it in memory
// (0x18e123); every other instruction is the base's. Without -g the load
// folds (docs/NOTES.md, Round 101A): the comparator's debug value for `b`
// stands between the load and the compare. ScheduleDAGSDNodes.cpp 866 to 891
// (LLVM 3.3) puts it there when an ordered instruction comes before the
// load, here the index's shift (0x18e118); the 8-byte instances (0x18e1e0,
// 0x18f290) have none and fold. The entries by value and an hkBool result
// change nothing.
/* The entries' sort (0x18e0b0, called at 0x18dcf8). */
template void hkAlgorithm::quickSortRecursive(PairSortEntry0018d960 *pArr, int d, int h,
                                              PairKeyGreater0018d960 cmpLess);
