/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The gathered constraints from first to last cut into groups, a new one
 * where the cell pair changes, each weighed by its constraints' solver
 * work; then the groups sorted. */
// NONMATCHING: 112 of 121, same size (round 820D): every instruction the base's but one
// register pair, the start of the open group in r13 and the gather in r12 where the base has
// them the other way. Their two live ranges tie in Greedy's queue; llc (the 3.3 debug build)
// on this unit's own -O2 .ll, and the live clang on the same .ll with the pipeline off
// (`-Xclang -disable-llvm-optzns`), both give the base's r12/r13: the text round trip's
// use-list order decides it. Lead: a source order of the loop's uses of the gather and the
// start that gives that use-list order in the one-step compile (D58's note: LSR and the queue
// follow use lists). Tried: start as its own local or as the parameter reused.
void ConstraintGroups000c6630::FUN_000c6630(hknpWorld *world,
                                            const ConstraintGather000c5e30 *gather, int first,
                                            int last, hknpConstraint *constraints)
{
    groups.clear();
    groups.reserve(world->spaceSplitter->numCellPairs);
    int start = first;
    int cellPair = -1;
    int cost = 0;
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
