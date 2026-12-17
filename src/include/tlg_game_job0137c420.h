/* src/include/tlg_game_job0137c420.h: the jobs FUN_0137c3e0 and its
 * siblings queue on an object, and that object as far as FUN_0137c420 reads
 * it (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_JOB0137C420_H
#define TLG_GAME_JOB0137C420_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* a job: a counted object (the vtables of FUN_0137c3e0's classes hold
 * Counted00c14bc0's release in slot 2, 0x69a0 at 0x16ccbc8 and 0x16ccab0;
 * the count at +0x8 raised and dropped by FUN_0137c420), 16 bytes (`mov
 * edi, 0x10` at 0x137c3e9). The classes share every slot but slot 3, which
 * takes the object the job is queued on (FUN_0137c620, not written as a
 * member yet) */
class Job0137c420 : public Counted00c14bc0 /* derived name */
{
};

/* the object the jobs are queued on (field names derived) */
struct Object0137c420 /* derived name */
{
    u8 pad0[0x240];
    /* +0x240: the queued jobs, under the array's lock at +0x254 (`lock
     * cmpxchg [rbx+0x254]` at 0x137c47a, the array at `add rbx, 0x240`
     * 0x137c535) */
    Array01343a80<Ref00503fb0<Job0137c420>> jobs;
    u8 pad258[0x274 - 0x258];
    /* +0x274: 0x4000000 refuses a job, 0x10000000 is set when one is
     * queued (FUN_0137c420, 0x137c455 and 0x137c460) */
    unsigned state;
    u8 pad278[0x27c - 0x278];
    /* +0x27c: 0x400 refuses a job (`test byte ptr [rbx+0x27d], 4` at
     * 0x137c442) */
    unsigned options;
};

void FUN_0137c420(Object0137c420 *self, Job0137c420 *job); /* derived name */

#endif
