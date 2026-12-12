/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

/* derived names: what asks a pool for a voice (FUN_00f0ba00's search) */
struct Request00f0c5f0 { /* derived name */
    u8 unknown0[0x18];
    s32 priority; /* +0x18 */
    u8 unknown1c[0xc];
    u32 groups; /* +0x28 */
};

/* derived name: whether a voice may serve the request: one of the request's
 * groups when the pool keeps voices for them, a voice kept for none otherwise */
static inline bool voiceServes(const Pool00ec8cf0 *pool, const Request00f0c5f0 *request,
                               const SndxVoice00f0b5d0 *voice) /* derived name */
{
    if (request->groups != 0 && (pool->groups & request->groups) != 0)
        return (voice->groups & request->groups) != 0;
    return voice->groups == 0;
}

/* derived name: the voice a request gets among the pool's `last` + 1: the
 * first free one from the cursor, or else the one of the lowest priority not
 * under the request's (the greatest age among equals); null when there is none */
SndxVoice00f0b5d0 *FUN_00f0c5f0(const Pool00ec8cf0 *pool, u32 last,
                                const Request00f0c5f0 *request) /* derived name */
{
    u32 index = pool->cursor;
    for (u32 i = 0; i < last + 1; ++i) {
        SndxVoice00f0b5d0 *voice = pool->voice(index);
        if (voice->state == 0 && voice->flags == 0 && voiceServes(pool, request, voice))
            return voice;
        if (++index > last)
            index = 0;
    }
    const s32 floor = request->priority;
    SndxVoice00f0b5d0 *best = 0;
    s32 bestPriority = 0x7fffffff;
    u32 bestAge = 0;
    for (u32 i = 0; i <= last; ++i) {
        SndxVoice00f0b5d0 *voice = pool->voice(i);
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
