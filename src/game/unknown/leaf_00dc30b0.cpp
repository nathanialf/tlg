/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* The collector's weights' source, as its assertions pass it (`__FILE__`
 * in GarbageCollectorWeights.cpp). derived name. */
#define HKS_GC_WEIGHTS_FILE                                                                        \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/Memory/GarbageCollectorWeights.cpp"

/* hksGcWeightMembers (the name from the assertion's text): the weights as
 * members, in their order (D_151f030, also read by FUN_00dea130 as the
 * members' offsets) */
extern int HksCollector::HksGcWeights::*const D_151f030[12];

/* How many weights the table holds (12), defined with the table's other
 * users (leaf_00dea130.cpp). derived name. */
extern const int hksGcWeightCount;

/* The weights' unit (the assertion's HKS_GC_UNIT: the total compared with
 * 510 and divided by 51). derived name. */
#define HKS_GC_UNIT 51

/* calculateScale (the name from its assertion message): the weights,
 * each checked not negative, totalled; the total in units of HKS_GC_UNIT,
 * which must be at least ten */
/* The check loop stays rolled (`inc rcx; add rax, 8; cmp rcx, 12; jl`): the count is
 * defined in another unit, so it is a load when this unit is optimised and unrolled, and
 * becomes 12 only at the link, which unrolls nothing; the assertion's exit keeps the link's
 * IndVarSimplify from rewriting the test to `jne` (cookbook 13540). */
int HksCollector::HksGcWeights::calculateScale() const
{
    for (int i = 0; i < hksGcWeightCount; ++i) {
        if (!(this->*D_151f030[i] >= 0)) {
            printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
                   "%s() : \"%s\"\n\tat %s(%d)\n",
                   0x148fa89d, "this->*hksGcWeightMembers[i] >= 0", "calculateScale",
                   "Negative weight provided.", HKS_GC_WEIGHTS_FILE, 75);
            __builtin_trap();
        }
    }
    const int total = removeString + finalizeUserdataNoMM + finalizeUserdataGcMM + cleanCoroutine +
                      removeWeak + markObject + traverseString + traverseUserdata +
                      traverseCoroutine + traverseWeakTable + freeChunk + sweepTraverse;
    if (!(total >= HKS_GC_UNIT * 10)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x148fa89e, "total >= HKS_GC_UNIT * 10", "calculateScale",
               "Total weight is not sufficient. Please rescale to higher values.",
               HKS_GC_WEIGHTS_FILE, 84);
        __builtin_trap();
    }
    return total / HKS_GC_UNIT;
}
