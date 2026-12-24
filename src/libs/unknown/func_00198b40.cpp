/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The object 0x198b40 to 0x198f30 (docs/DECISIONS.md D44): a solver
 * stage's two kinds of work. */

/* The pair index of every two cells, filled by the space splitter's
 * constructor (0x605b0's file); a missing cell (0xff) is row or column 0. */
extern u8 D_57c1660[17 * 17];

/* A list's nodes from the first, run by run, through the modifier manager's
 * object of the run's key (0x198d00 to 0x198d50, 0x198d60 to 0x198d9f; the
 * walk of 0x3f890 with slot 6 in slot 5's place). That it was a function is
 * inferred from the two copies; LLVM 3.3 prices it at 95, under the 225 of a
 * plain function. derived name. */
static void solveNodes(hknpModifierManager *manager, hknpWorldContextPool::Context *context,
                       const SolverStages0018ef40 *stages, const hknpSolverStep &step,
                       hknpWorldObject388Node *node, const SolverMotionRange0018ef40 &rangeA,
                       const SolverMotionRange0018ef40 &rangeB)
{
    do {
        hknpWorldObject380 *object =
            static_cast<hknpWorldObject380 *>(manager->objects4e0[node->key]);
        node = object->FUN_0002d880(context, stages, step, node, stages->velocities + rangeA.first,
                                    stages->velocities + rangeB.first, &rangeA, &rangeB);
    } while (node);
}

/* A stage's solve of one record of its list over the motions of two indices
 * (0x198b40; 0x18f030 calls it): the step set up from the solver's settings,
 * the record's nodes solved between the two indices' motions, or within the
 * second's when the first has none, and the commands the context wrote
 * meanwhile linked into the list of the two cells' pair. derived name. */
// NONMATCHING: the base's size (1004 bytes) and its 261 instructions in its order, 254 equal: what
// is left is one swap of two registers, 0x198cc7 to 0x198cf4: the third index in cl and the
// record's offset in rax in the base, the other way round here. Both live 144 slots, and the
// allocator takes the lower number first at equal size (RegAllocGreedy.cpp:409-419): here the
// index's, a value of two blocks; the offset's is its own block's.
void FUN_00198b40(hknpWorldContextPool::Context *context, int stage, int subStage, int threadIndex,
                  u32 index1, int index2, u8 index3, u8 index4, SolverStages0018ef40 *stages)
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtSolveConstraints");
    switch (stage) {
    case 0:
        stream.timerBegin("TtSolveJacobians0");
        break;
    case 1:
        stream.timerBegin("TtSolveJacobians1");
        break;
    case 2:
        stream.timerBegin("TtSolveJacobians2");
        break;
    default:
        stream.timerBegin("TtSolveJacobians3+");
        break;
    }
    const int listIndex = D_57c1660[((index4 + 1) & 0xff) * 17 + ((index3 + 1) & 0xff)];
    context->startCommandRange();
    hknpWorldObject388Node *node = &stages->lists[index1]->get(index2);
    const SolverMotionRange0018ef40 &rangeA = stages->motionRanges[index3];
    const SolverMotionRange0018ef40 &rangeB = stages->motionRanges[index4];
    hknpModifierManager *manager = context->modifierManager;
    hknpSolverStep step;
    step.FUN_0006c260(*stages->config, stage, subStage);
    if (node->count) {
        if (rangeA.count) {
            solveNodes(manager, context, stages, step, node, rangeA, rangeB);
        } else {
            solveNodes(manager, context, stages, step, node, rangeB, rangeB);
        }
    }
    context->fileCommandRange(listIndex);
    context->startCommandRange();
    stream.timerEnd("Et");
    stream.timerEnd("Et");
}

/* A stage's sub-integration over the motions of one index (0x198f30;
 * 0x18f030 calls it): the step set up from the solver's settings, the
 * motions' velocities integrated (the last step's with the record at +0x220
 * of the context), and the commands the context wrote meanwhile linked into
 * the list of the index's cell with itself. derived name. */
void FUN_00198f30(hknpWorldContextPool::Context *context, int stage, int subStage, int threadIndex,
                  u8 index, SolverStages0018ef40 *stages)
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtSubIntegrate");
    context->startCommandRange();
    hknpSolverStep step;
    step.FUN_0006c260(*stages->config, stage, subStage);
    const int listIndex = cellPairIndex(index, index);
    const SolverMotionRange0018ef40 &range = stages->motionRanges[index];
    const int numMotions = (range.count + 3) & ~3;
    if (stage < stages->config->numSteps - 1) {
        stream.timerBegin("TtSubIntegrate");
        FUN_00148400(context, step, stages->velocities + range.first, stages->sums + range.first,
                     numMotions, *stages->config, stages->motionProperties);
    } else {
        stream.timerBegin("TtSubIntegrateLast");
        if (context->world->enabled4f0) {
            FUN_00148720(step, stages->velocities + range.first, stages->sums + range.first,
                         numMotions, stages->data50, stages->data90, stages->motionProperties,
                         stages, context, context->pointer240, context->record220->data,
                         range.first, context->record220->count);
        } else {
            FUN_00148720(step, stages->velocities + range.first, stages->sums + range.first,
                         numMotions, stages->data50, stages->data90, stages->motionProperties,
                         stages, context, context->pointer240, HK_NULL, 0, 0);
        }
    }
    context->fileCommandRange(listIndex);
    context->startCommandRange();
    stream.timerEnd("Et");
    stream.timerEnd("Et");
}
