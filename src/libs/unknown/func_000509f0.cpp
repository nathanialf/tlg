/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_thread.h"
#include "tlg_lib_unknown.h"

void hknpWorld::FUN_000509f0()
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtPreSolve");
    simulationStage = 0x10;
    Elements000760c0 *elements = object1d0->elements;
    if (untagSlotLink(signals.preSolveSignal.slots)) {
        ThreadBuffer &signalStream = *D_16dc078;
        signalStream.timerBegin("TtPreSolveSignal");
        signals.preSolveSignal.fire(this);
        signalStream.timerEnd("Et");
    }

    /* Each context's commands since its range started kept in its cell's
     * list, the range started again where the writer is. */
    for (int i = 0; i < contextPool->numUsed0; i++) {
        hknpWorldContextPool::Context &c = contextPool->contexts[i];
        c.fileCommandRange(i);
        c.startCommandRange();
    }

    hknpWorldContextPool *pool = elements->simulationContext;
    stream.timerBegin("TtDispatchCommands");
    hknpWorldContextPool::Context *context = pool->FUN_0016ff90();
    eventDispatcher->setStepContext(elements, context);
    object6d0->setStepContext(elements, context);
    contextPool->FUN_001704b0(context, eventDispatcher);
    object6d0->clearStepContext();
    eventDispatcher->setStepContext(HK_NULL, HK_NULL);
    stream.timerEnd("Et");
    pool->FUN_0016ffe0(context);
    D_16dc078->timerEnd("EtPreSolve");
    simulationStage = 0x20;
}
