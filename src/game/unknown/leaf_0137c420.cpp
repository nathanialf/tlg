/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_job0137c420.h"

/* derived name: appends a reference to the job to the array
 * (tlg_game_array.h's push; the growth is the header's); the body is
 * FUN_001b59d0's byte for byte. Never inlined (D106): its only references
 * are the two calls of FUN_0137c420 (0x137c562, 0x137c5d3), which sees its
 * body: the release after the call reads the counter through the raise's
 * address (`cmp dword ptr [r14], 0xdeadc0de` at 0x137c56f, r14 = the job +
 * 8 from 0x137c551), as only a callee known not to keep the reference
 * allows */
NOINLINE void FUN_00925a50(Array05943280<Ref00503fb0<Job0137c420>> *array,
                           const Ref00503fb0<Job0137c420> &value) /* derived name */
{
    array->push(value);
}

/* derived name: queues the job on the object unless the object refuses
 * jobs (0x400 of +0x27c, 0x4000000 of +0x274: the job is then left alone),
 * marking it as holding one (0x10000000 of +0x274, stored before the lock
 * is taken, 0x137c472), then appends a reference to the job under the
 * array's lock (0x137c47a to 0x137c5e9). FUN_0137c3e0 and its seven
 * siblings hand it the job they make */
void FUN_0137c420(Object0137c420 *self, Job0137c420 *job)
{
    if (self->options & 0x400)
        return;
    if (self->state & 0x4000000)
        return;
    self->state |= 0x10000000;
    self->jobs.lock.lock();
    FUN_00925a50(&self->jobs, Ref00503fb0<Job0137c420>(job));
    self->jobs.lock.unlock();
}
