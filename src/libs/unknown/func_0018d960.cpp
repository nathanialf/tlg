/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_hk_thread.h"
#include "tlg_lib_unknown.h"

// NONMATCHING: 151 of 441 lines, 1486 bytes against 1872 (round 2322X). The
// last loop stands twice in the base, once for a dirty index that is none
// (0x18df20): LoopUnswitch's work, which this compiler refuses at -O2
// (PassManagerBuilder.cpp 189, LoopUnswitch.cpp 651; D42, D173). With the
// unswitch on (evidence only: -O3 -fno-vectorize -mllvm
// -inline-threshold=225) this text is equal, 1872 bytes.
/* The step's lists on the stack (derived names): the entries sorted, the
 * layers' or the pairs' (both from rbp-0x140), then the layers' task indices
 * (rbp-0x40). One object is inferred: the first loop stores each index
 * itself (0x18dad0), where this compiler makes one fill of an array
 * that stands alone; no site takes both parts' address. */
struct StepLists0018d960 /* derived name */
{
    union {
        SortEntry0018d960 layers[8];
        PairSortEntry0018d960 pairs[16];
    } entries;

    u16 layerUpdates[8];
};

/* The broad phase's step built into the arrays: the head set up from the
 * world, then the tasks added and tied. An entry index of 0xffff is none.
 * derived names. */
void BroadPhaseTasks0018d640::FUN_0018d960(hknpWorld *world, hknpWorldContextPool *pool,
                                           hkBlockStream *pairsOut, RefArrays1698f80 *arrays)
{
    contextPool = pool;
    /* Kept in the frame and used after the calls without a second read of
     * the member (0x18d992, 0x18daad, 0x18dc70). */
    BroadPhaseLayers00142a40 *broadPhase =
        static_cast<BroadPhaseLayers00142a40 *>(world->object1e0);
    layers = broadPhase;
    bodyManager = &world->bodyManager;
    newPairs = pairsOut;

    u16 dirtyBodies;
    if (broadPhase->lowestMarkedId > broadPhase->highestMarkedId) {
        dirtyBodies = arrays->entry50;
    } else {
        dirtyBodies = arrays->FUN_000922f0(updateDirtyBodiesTask, 1, 0).value;
        arrays->addDependencyIfSet(arrays->entry50, dirtyBodies);
    }

    const u16 finished = arrays->FUN_000922f0(updateFinishedTask, 1, 0).value;
    arrays->addDependencyIfSet(dirtyBodies, finished);

    StepLists0018d960 lists;
    /* The two lists stand at one place of the frame (rbp-0x140: 0x18daf3,
     * 0x18dca0). */
    SortEntry0018d960 *const layerEntries = lists.entries.layers;
    int numEntries = 0;
    /* Read once, ahead of the loop (0x18dab4). */
    const int numLayers = broadPhase->numLayers;
    for (int i = 0; i < numLayers; i++) {
        lists.layerUpdates[i] = 0xffff;
        if (RefArrays::isSet(dirtyBodies) || broadPhase->flag50[i] ||
            broadPhase->updatePending[i]) {
            layerEntries[numEntries].layer = i;
            layerEntries[numEntries].key = broadPhase->trees[i]->numEntries;
            numEntries++;
        }
    }
    hkAlgorithm::quickSort(layerEntries, numEntries, KeyGreater0018d960());
    for (int i = 0; i < numEntries; i++) {
        const int layer = layerEntries[i].layer;
        const u16 update = arrays->FUN_000922f0(updateLayerTasks[layer], 1, 0).value;
        lists.layerUpdates[layer] = update;
        arrays->addDependencyIfSet(dirtyBodies, update);
        arrays->addDependency(update, finished);
    }

    const u16 exportPairs = arrays->FUN_000922f0(exportNewPairsTask, 1, 0).value;
    arrays->entry54 = exportPairs;
    PairSortEntry0018d960 *const pairEntries = lists.entries.pairs;
    const int numPairs = broadPhase->layerPairs.getSize() / 2;
    for (int i = 0; i < numPairs; i++) {
        PairSortEntry0018d960 &entry = pairEntries[i];
        entry.index = i;
        entry.layerA = broadPhase->layerPairs[2 * i];
        entry.layerB = broadPhase->layerPairs[2 * i + 1];
        entry.key = broadPhase->trees[entry.layerA]->numEntries +
                    broadPhase->trees[entry.layerB]->numEntries;
    }
    hkAlgorithm::quickSort(pairEntries, numPairs, PairKeyGreater0018d960());
    for (int i = 0; i < numPairs; i++) {
        const PairSortEntry0018d960 &entry = pairEntries[i];
        const u16 collide = arrays->FUN_000922f0(collideTasks[entry.index], 1, 0).value;
        /* Each layer read once, after the call and after the first
         * dependency (0x18dd5a, 0x18ddc7); the first one's index once as well,
         * kept over the call (0x18dd66, 0x18ddc0, 0x18de40). */
        const int layerA = entry.layerA;
        const u16 updateA = lists.layerUpdates[layerA];
        arrays->addDependencyIfSet(updateA, collide);
        const int layerB = entry.layerB;
        if (layerA != layerB) {
            arrays->addDependencyIfSet(lists.layerUpdates[layerB], collide);
        }
        if (updateA == 0xffff && lists.layerUpdates[layerB] == 0xffff) {
            arrays->addDependencyIfSet(dirtyBodies, collide);
        }
        arrays->addDependency(collide, exportPairs);
    }
}
