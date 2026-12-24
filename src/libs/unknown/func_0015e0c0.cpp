/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_hk_thread.h"

/* The collide task's cells sorted heaviest first (0x15e7d4 jumps to it). */
template void
hkAlgorithm::quickSortRecursive<hknpCollidePairsTask::Entry20, hknpCollidePairsTask::HeavierFirst>(
    hknpCollidePairsTask::Entry20 *, int, int, hknpCollidePairsTask::HeavierFirst);
