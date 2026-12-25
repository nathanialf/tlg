/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: the task's name for the dumps, its timer's (by the int at
 * +0x18), in the first state's fill colour. The interface's thunk of it
 * (0x155150, slot 6 of the second vtable) is emitted beside it with the body
 * inlined. */
void hknpBuildConstraintsTask::getName(hkStringBuf *name, hkStringBuf *description) const
{
    FUN_000116c0(name, unknown18 ? "Build Activated Constraints" : "Constraints/Build Active");
    if (description) {
        FUN_000116c0(description, FUN_00091b30(0));
    }
}

/* NONMATCHING: 162 of 167, size equal (637 bytes). Left: 0x155300 to
 * 0x155311 only, the tenth argument's choice: the base takes the element
 * ([rbp - 0x58]) and clears it on the fall-through (`jne; xor eax, eax`);
 * here null is taken first and the element fetched behind `je`. Measured:
 * the element as a value already made at the test (a local of the body, a
 * function taken in line) gives the base's choice and a 633-byte body, 82
 * of 167; bound ahead of the loop it gives the base's choice and the world
 * read ahead of the array's start, 160 of 167 (rounds 2440X to 2446X). */
/* Slot 5: the constraints' groups taken one at a time, each group's
 * jacobians built into the context's element under its own timer, its
 * constraint count recorded as a monitor value. The interface's thunk
 * (0x155420, a jump) is emitted with it. */
void hknpBuildConstraintsTask::process()
{
    const ConstraintGroups000c6630 *groups = static_cast<ConstraintGroups000c6630 *>(unknown30);
    if (groups->groups.getSize() == 0 || unknown38 >= groups->groups.getSize()) {
        return;
    }
    hknpWorldObject1d0Large *setup = static_cast<hknpWorldObject1d0Large *>(unknown20);
    Elements000760c0 *elements = setup->elements;
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBeginList("Lt/Physics", "StCollide");
    stream.timerBegin("TtBuildConstraintJacobians");
    hknpWorldContextPool *pool = static_cast<hknpWorldContextPool *>(unknown28);
    hknpWorldContextPool::Context *context = pool->FUN_0016ff90();
    /* The base reads the array's start (0x15525a) and the context's index
     * (0x155261) ahead of the world (0x155264); the index is named first
     * here, as the bytes' order of the two loads asks of this compiler
     * (measured three times). The element's address is made behind the
     * loop's first test (0x155299 to 0x1552bd). */
    int index = context->index;
    Elements000760c0::Element *contextElements = &elements->elements[0];
    hknpWorld *world = context->world;
    hknpConstraint *constraints = world->constraintManager.constraints;
    for (int i = __sync_fetch_and_add(&unknown38, 1); i < groups->groups.getSize();
         i = __sync_fetch_and_add(&unknown38, 1)) {
        stream.timerBegin("TtSubTask");
        const ConstraintGroups000c6630::Group &group = groups->groups[i];
        FUN_000c5340(context, world, constraints, &setup->gather, group.first, group.last,
                     &elements->array30, &contextElements[index].slots[3],
                     &contextElements[index].slots[4],
                     context->world->enabled4f0 ? &contextElements[index] : HK_NULL);
        stream.timerEnd("Et");
        /* The count read once the command is named (0x154f50's form). */
        if (stream.end < stream.capacityMinus16) {
            ThreadBuffer::AddValueCommand *command =
                reinterpret_cast<ThreadBuffer::AddValueCommand *>(stream.end);
            command->commandAndMonitor = "MiNumConstraints";
            command->value = float(group.last + 1 - group.first);
            stream.end = reinterpret_cast<char *>(command + 1);
        }
    }
    stream.timerEnd("Et");
    pool->FUN_0016ffe0(context);
    stream.timerEndList("lt");
}
