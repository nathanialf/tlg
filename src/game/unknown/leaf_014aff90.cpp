/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hk_reflect.h"

/* The writers bound to the context's caches and the streams (the header's
 * comment). */
// NONMATCHING: 53/72, the same 309 bytes and registers, scheduling only: the parameters' entry copies
// in the base's reverse order (r12d, r14, rbx, r15, r13; ours r15, r13 first), and the second to fourth
// writers of the set load the cache after their two addresses (`lea rdi; lea rdx; mov rsi` at 0x14b0009)
// where ours load it first
void CollideWriters0015e030::FUN_014aff90(const hknpWorldContextPool::Context *context,
                                          hkBlockStream *sharedStreams, StepStreams0015e980 *set,
                                          int mode)
{
    writer100.FUN_000938c0(context->cache250, &sharedStreams[0]);
    writerA0.FUN_000938c0(context->cache260, &sharedStreams[1]);
    writerD0.FUN_000938c0(context->cache260, &sharedStreams[2]);
    writer0.FUN_000938c0(context->cache258, &set->slot0);
    writer28.FUN_000938c0(context->cache258, &set->slot1);
    writer50.FUN_000938c0(context->cache258, &set->slot2);
    writer78.FUN_000938c0(context->cache258, &set->slot3);
    if (mode == 1) {
        writer178.FUN_000938c0(context->cache260, &set->slot6);
        writer128.FUN_000938c0(context->cache258, &set->slot4);
        writer150.FUN_000938c0(context->cache258, &set->slot5);
    }
}
