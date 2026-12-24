/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The gathered constraints from first to last cut into groups, a new one
 * where the cell pair changes, each weighed by its constraints' solver
 * work; then the groups sorted. */
void ConstraintGroups000c6630::FUN_000c6630(hknpWorld *world,
                                            const ConstraintGather000c5e30 *gather, int first,
                                            int last, hknpConstraint *constraints)
{
    groups.clear();
    groups.reserve(world->spaceSplitter->numCellPairs);
    // The order of the three locals is the base's: the cost is set up ahead of the cell pair
    // (0xc669a, 0xc669c), the reverse of their order here, and the start of the open group is in
    // r12, the gather in r13 (0xc668a, 0xc6693): 3.3 gives the start the first of the two only
    // where it is declared behind the cost.
    int cellPair = -1;
    int cost = 0;
    int start = first;
    for (int i = first; i <= last; i++) {
        if (gather->entries[i].cellPair != cellPair && cellPair != -1) {
            Group *group = groups.expandByUnchecked(1);
            group->first = start;
            group->last = i - 1;
            group->cost = cost;
            cost = 0;
            start = i;
        }
        cellPair = gather->entries[i].cellPair;
        const hknpConstraint &constraint = constraints[gather->entries[i].constraintId.value];
        cost += hkMath::max2(1, (constraint.sizeOfSchemas + constraint.numSolverResults +
                                 constraint.numSolverElemTemps) >>
                                    4);
    }
    if (cost) {
        Group *group = groups.expandByUnchecked(1);
        group->first = start;
        group->last = last;
        group->cost = cost;
    }
    D_16dc078->timerBegin("TtSort");
    hkAlgorithm::explicitStackQuickSort(groups.data, groups.getSize(), CostGreater());
    D_16dc078->timerEnd("Et");
}
