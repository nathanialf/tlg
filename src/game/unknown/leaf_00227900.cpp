/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_task00228980.h"
#include "tlg_simd.h"

extern Type00503fb0 *D_5829020; /* derived name: the AI's type (leaf_00aaef50.cpp) */

/* derived names: the components' update as jobs, when the frame's time is
 * above 0: one job for the whole record (FUN_00228980), then, for each
 * component that takes part (FUN_002283a0's test; the one eight places on
 * fetched ahead, `prefetchnta`) and is an AI with its +0x440 set, a job of
 * its own (FUN_00228a60), held until the group before is done: each job has
 * a group of its own, and FUN_00228980 leaves these components out. The
 * record's job is let go last, so that nothing starts before every job is
 * made */
// NONMATCHING: 970 bytes for 970, 230 of 230 aligned, 209 of 235 by position, with the scheduler's file (leaf_00d67e70.cpp,
// leaf_00d6b750.cpp) out of the module; with it in, FUN_00ce1d20's two classes (leaf_00ce1d20.cpp) stand here too. Left: the
// two descriptors in each other's place of the frame (rbp-0x80 the record's in the base, 0x227964), and, in entry(), the
// ids' high half and the entry's count in each other's register (0x227983, 0x22798e)
void FUN_00227900(Record00228980 *record) /* derived name */
{
    const float time = D_5938c40->unknown19c;
    if (time <= 0.0f)
        return;
    u64 group = FUN_00d67b60();
    GroupJobDescriptor00d680b0 descriptor(FUN_00228980);
    descriptor.setGroup(group);
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object016a7910 *task = new (job->space()) Object016a7910(record, time);
    job->attach(task);
    const unsigned count = record->components.size();
    for (unsigned i = 0, ahead = 8; i < count; ++i, ++ahead) {
        if (ahead < count)
            _mm_prefetch(reinterpret_cast<const char *>(record->components.at(ahead)),
                         _MM_HINT_NTA);
        SimpleAi2Ext *component = record->components.at(i);
        const Object016b85e0 *node = component->node;
        if (component->unknown30 && !(node->unknown24 & 0x80) &&
            (!(node->unknown24 & 0x40) || node->children.size())) {
            Object016b2930 *ai =
                component->isKindOf(D_5829020) ? static_cast<Object016b2930 *>(component) : 0;
            if (ai && ai->unknown440) {
                const u64 next = FUN_00d67b60();
                GroupJobDescriptor00d680b0 own(FUN_00228a60);
                own.setGroup(next);
                own.unknown18 = &ai->unknown448;
                own.unknown20 = -1;
                Job00d680b0 *held = FUN_00d680b0(own);
                Object016a7930 *update = new (held->space()) Object016a7930(ai, time);
                held->attach(update);
                JobHandle00d680b0 handle;
                handle.job = held;
                Object016c8208::hold(group, handle);
                if (held)
                    held->release();
                group = next;
            }
        }
    }
    if (job)
        job->release();
}
