/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a pool of voices and what asks it for one (FUN_00f0ba00's
 * search) */
struct Voice00f0c5f0 { /* derived name */
    u8 unknown0[0x18];
    u32 groups;  /* +0x18: the groups it is kept for, 0 for any */
    u32 pending; /* +0x1c */
    u8 state;    /* +0x20: 0 free, 2 not to be taken */
    u8 unknown21[0x3];
    s16 priority; /* +0x24: negative, never taken */
    u8 unknown26[0xa];
    u32 age; /* +0x30 */
};

struct Pool00f0c5f0 { /* derived name */
    u8 unknown0[0x8];
    u64 voices; /* +0x8: the first voice's address */
    u64 stride; /* +0x10: the bytes of one voice */
    u8 unknown18[0x4];
    u32 cursor; /* +0x1c: where the search for a free voice starts */
    u8 unknown20[0xc];
    u32 groups; /* +0x2c: the groups it keeps voices for */
};

struct Request00f0c5f0 { /* derived name */
    u8 unknown0[0x18];
    s32 priority; /* +0x18 */
    u8 unknown1c[0xc];
    u32 groups; /* +0x28 */
};

static inline Voice00f0c5f0 *voiceAt(const Pool00f0c5f0 *pool, u32 index) /* derived name */
{
    return reinterpret_cast<Voice00f0c5f0 *>(index * pool->stride + pool->voices);
}

/* derived name: whether a voice may serve the request: one of the request's
 * groups when the pool keeps voices for them, a voice kept for none otherwise */
static inline bool voiceServes(const Pool00f0c5f0 *pool, const Request00f0c5f0 *request,
                               const Voice00f0c5f0 *voice) /* derived name */
{
    if (request->groups != 0 && (pool->groups & request->groups) != 0)
        return (voice->groups & request->groups) != 0;
    return voice->groups == 0;
}

/* derived name: the voice a request gets among the pool's `last` + 1: the
 * first free one from the cursor, or else the one of the lowest priority not
 * under the request's (the greatest age among equals); null when there is none */
Voice00f0c5f0 *FUN_00f0c5f0(const Pool00f0c5f0 *pool, u32 last,
                            const Request00f0c5f0 *request) /* derived name */
{
    u32 index = pool->cursor;
    for (u32 i = 0; i < last + 1; ++i) {
        Voice00f0c5f0 *voice = voiceAt(pool, index);
        if (voice->state == 0 && voice->pending == 0 && voiceServes(pool, request, voice))
            return voice;
        if (++index > last)
            index = 0;
    }
    const s32 floor = request->priority;
    Voice00f0c5f0 *best = 0;
    s32 bestPriority = 0x7fffffff;
    u32 bestAge = 0;
    for (u32 i = 0; i <= last; ++i) {
        Voice00f0c5f0 *voice = voiceAt(pool, i);
        if (voice->state == 2)
            continue;
        const s32 priority = voice->priority;
        if (priority < 0 || priority < floor)
            continue;
        if (!voiceServes(pool, request, voice))
            continue;
        if (priority < bestPriority || (priority == bestPriority && bestAge < voice->age)) {
            best = voice;
            bestPriority = priority;
            bestAge = voice->age;
        }
    }
    return best;
}
