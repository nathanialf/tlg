/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task016d1d58.h"

/* derived names: a job for each entry of the queue whose two words at +0xdc
 * and +0xe0 are 0: slot 13 with the queue's time (FUN_013b0c40). The jobs of
 * a run of entries of one order word share a group, and each job is held
 * until the group before its own is done (Object016c8208::hold); the first
 * group is made ahead of the loop with one use of its own, dropped at the
 * end, so that nothing starts before every job is made. FUN_013a3900 does
 * the same over its objects (0x13a4881 to 0x13a4ad4) */
// NONMATCHING: 674 bytes for 674, 166 of 171 aligned, with leaf_00d67e70.cpp and leaf_00d6b750.cpp in the module. Left:
// (1) the descriptor's group is read again after the calls (0xce1ef8), kept in the frame here: the link's GVN sees that
// FUN_00d680b0 only reads its parameter; (2) FUN_00d6b750's unread -1 (0xce1eeb), dropped here by the link
void FUN_00ce1d20(CommandQueue05938c40 *queue) /* derived name */
{
    if (queue->count == 0)
        return;
    const u64 first = FUN_00d67b60();
    __sync_fetch_and_add(&D_5989c08->entry(first)->unknown18, 1);
    u64 before = 0;
    u64 group = first;
    int order = 0;
    Entry05938c40 **end = queue->entries + queue->count;
    for (Entry05938c40 **i = queue->entries; i != end; ++i) {
        Entry05938c40 *entry = *i;
        if (entry->unknowndc == 0 && entry->unknowne0 == 0) {
            if (!before || entry->order != order) {
                order = entry->order;
                before = group;
                group = FUN_00d67b60();
            }
            GroupJobDescriptor00d680b0 descriptor(FUN_013b0c40);
            descriptor.setGroup(group);
            const float time = queue->unknown39c; /* read ahead of the call (0xce1e50) */
            Job00d680b0 *job = FUN_00d680b0(descriptor);
            Object016d1d58 *task = new (job->space()) Object016d1d58(entry, time);
            job->attach(task);
            JobHandle00d680b0 handle;
            handle.job = job;
            Object016c8208::hold(before, handle);
            if (job)
                job->release();
        }
    }
    if (Element013bb300 *held = D_5989c08->entry(first))
        D_5989c08->FUN_00d6b9a0(held);
}
