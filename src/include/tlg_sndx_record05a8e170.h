/* src/include/tlg_sndx_record05a8e170.h: the sound runtime's record behind
 * the pointer at 0x5a8e170 (FUN_00f059c0 shuts it down). Every name here is
 * derived. */
#ifndef TLG_SNDX_RECORD05A8E170_H
#define TLG_SNDX_RECORD05A8E170_H

#include "tlg_sndx_settings05a8e0e0.h"

#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"
#include "tlg_sndx_speakers00f0cdd0.h"

/* derived names: a mutex of the sound runtime in 16 bytes; destroying it
 * destroys the kernel's and zeroes the record */
struct Mutex05a8e170 { /* derived name */

    void lock()
    {
        scePthreadMutexLock(&mutex);
    }

    void unlock()
    {
        scePthreadMutexUnlock(&mutex);
    }

    void destroy()
    {
        scePthreadMutexDestroy(&mutex);
        clearMemory(this, sizeof(*this));
    }

    /* makes the recursive (type 2) mutex under the name: 0 when it was made,
     * else the attribute's release's result (FUN_00f05610) */
    int create(const char *name)
    {
        created = 0;
        pthread_mutexattr_t attr;
        scePthreadMutexattrInit(&attr);
        scePthreadMutexattrSettype(&attr, 2);
        const int result = scePthreadMutexInit(&mutex, &attr, name);
        const int released = scePthreadMutexattrDestroy(&attr);
        if (result < 0)
            return released;
        created = 1;
        return 0;
    }

    pthread_mutex_t mutex;
    u8 created; /* +0x8 */
    u8 padding9[0x7];
};

/* derived names: a ring's head with its count (both made empty by
 * FUN_00f05610: the head pointing at itself) */
struct Ring05a8e170 { /* derived name */

    void init()
    {
        next = this;
        prev = this;
        count = 0;
    }

    Ring05a8e170 *next;
    Ring05a8e170 *prev; /* +0x8 */
    u64 count;          /* +0x10 */
};

/* derived names: a random generator's slot, 32 bytes, the slots linked in a
 * ring by their indices, slot 0 the head (FUN_00f05610) */
struct Generator05a8e170 { /* derived name */
    u16 prev;
    u16 next;    /* +0x2 */
    u32 key;     /* +0x4: whose choices it makes, with the part: 0 for a free slot (FUN_00f03000) */
    u32 part;    /* +0x8 */
    u8 mode;     /* +0xc: 1 each choice once a round, 2 never the last one again, 3 in turn */
    u8 left;     /* +0xd: the choices left of mode 1's round */
    u16 last;    /* +0xe */
    u8 used[14]; /* +0x10: a bit for each choice made in the round */
    u8 unknown1e[0x2];
};

/* derived names: an output of the record: its two speaker layouts, the one
 * a pan at its front takes and the one at its back (FUN_00f0c470) */
struct Output05a8e170 { /* derived name */
    /* +0x0, +0xb8: the front one and the back one, indexed by FUN_00f035f0's
     * second argument (0xf036c7) */
    Speakers00f0cdd0 layouts[2];
};

/* derived name: a function the update calls before (0) and after (1)
 * itself, given its data, the phase and the step (FUN_00f02670) */
typedef void (*UpdateHook05a8e170)(void *data, int phase, float step);

/* derived names: the 0x1858-byte record the pointer at 0x5a8e170 holds,
 * with three mutexes at +0x0, +0x18 and +0x28 */
struct Record05a8e170 { /* derived name */

    /* the random generators' slots and their count (FUN_00f05610) */
    void setGenerators(Generator05a8e170 *slots, u32 count)
    {
        generators = slots;
        generatorCount = count;
    }

    Mutex05a8e170 lock0; /* +0x0: "sce_sndx_update" */
    int unknown10;       /* +0x10: -1 when made */
    u8 padding14[0x4];
    Mutex05a8e170 lock18; /* +0x18: "sce_sndx_flush" */
    Mutex05a8e170 lock28; /* +0x28: "sce_sndx_render" */
    /* +0x38, +0x50: derived name: the lists a waveform player is moved between, by its
     * +0x550 (0xef84cc to 0xef84e1: 0x38 and 0x18 times it) */
    Link05a8e0e0 waveforms[2];
    /* +0x68: the runtime's random seed, stepped by an exchange loop (FUN_00ede120) */
    s32 seed;
    u32 currentOutput; /* +0x6c: the index into outputMap a pan of no output of its own takes */
    u32 unknown70;
    u32 targetMode;             /* +0x74: the setting "targetMode" */
    s32 outputMap[11];          /* +0x78: an output's index (FUN_00f0c470) */
    Output05a8e170 outputs[16]; /* +0xa4 */
    /* +0x17a4: the step FUN_00f02670's update is at, 1 to 8, 0 outside it */
    u32 stage;
    u64 updates;    /* +0x17a8: the updates run */
    f32 updateTime; /* +0x17b0: the last update's seconds, from its start to its end */
    f32 mixTime;    /* +0x17b4: its seconds up to the end of FUN_00ed5340 */
    f32 renderTime; /* +0x17b8: its seconds from there to its end */
    u8 unknown17bc[0x4];
    u64 unknown17c0; /* +0x17c0: copied into a part stopped with mode 1 (FUN_00f0b5d0) */
    u8 unknown17c8[0x4];
    u32 unknown17cc;
    /* volatile: a count other threads change with `lock cmpxchg` (FUN_00ecbf40
     * at 0xecc2d4) */
    volatile s32 unknown17d0;
    u32 unknown17d4;
    s32 unknown17d8;          /* +0x17d8: only the setup's zero store (0xf05739) touches it */
    volatile s32 unknown17dc; /* +0x17dc: volatile: a lock (`lock cmpxchg` at 0xefee64) */
    u8 unknown17e0[0x20];
    Generator05a8e170 *generators; /* +0x1800 */
    u32 generatorCount;            /* +0x1808: the setting "maxRandomGenerators" */
    u32 isUpdateSyncRender;        /* +0x180c: the setting "isUpdateSyncRender" */
    /* +0x1810: the samples the output has played, which the update reads
     * once into a volatile copy (0xf026e2) */
    u64 samples;
    u64 lastSamples; /* +0x1818: their count at the last update */
    /* +0x1820: the samples played since the last update (FUN_00f02670), the
     * runtime's running sample count (FUN_00ef8a70 reads it) */
    u32 now;
    u8 unknown1824[0x4];
    UpdateHook05a8e170 beforeUpdate; /* +0x1828: called with 0 and the step */
    UpdateHook05a8e170 afterUpdate;  /* +0x1830: called with 1 and the step */
    void *beforeUpdateData;          /* +0x1838 */
    void *afterUpdateData;           /* +0x1840 */
    /* +0x1848 and +0x1850: the user's filter callback and its argument: for
     * a filter type from 0x10 to 0x7f FUN_00ec9010 calls it with the type,
     * the order, the frequency, resonance and gain and the five coefficients
     * to fill (1, 0, 0, 0, 0 on entry) */
    void (*filterCallback)(void *argument, u32 type, u32 order, float frequency, float resonance,
                           float gain, float *coefficients);
    void *filterArgument;
};

static_assert(sizeof(Output05a8e170) == 0x170, "an output is 0x170 bytes");
static_assert(__builtin_offsetof(Record05a8e170, outputs) == 0xa4, "the outputs at +0xa4");
static_assert(__builtin_offsetof(Record05a8e170, stage) == 0x17a4, "the update's step at +0x17a4");
static_assert(__builtin_offsetof(Record05a8e170, samples) == 0x1810, "the samples at +0x1810");
static_assert(__builtin_offsetof(Record05a8e170, beforeUpdate) == 0x1828, "the hooks at +0x1828");
static_assert(sizeof(Record05a8e170) == 0x1858, "the record is 0x1858 bytes");

extern Record05a8e170 *D_5a8e170;

#endif
