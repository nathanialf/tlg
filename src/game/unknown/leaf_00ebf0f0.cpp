/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

/* derived name: the count of the voices that play (a voice whose owner
 * has others counts by its first other), -3 when the runtime is
 * not running */
static int countPlayingVoices()
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int count = 0;
        SndxChannel05a8dfa0 *voice = D_5a8dfa0->channels;
        for (u32 i = 0; i < D_5a8dfa0->channelVoices; ++i, ++voice) {
            const SndxChannel05a8dfa0 *playing = voice;
            if (voice->owner && voice->owner->pending)
                playing = voice->owner->others[0];
            if (playing->flags)
                ++count;
        }
        if (sndxLeave(current, next) == 0)
            result = count;
    }
    return result;
}

/* derived names: slot 31 of the vtable at 0x16be9a8 (Object00eb3c90's):
 * the count of the voices that play, 0 when the runtime is not running */
struct Object00ebf0f0; /* derived name */

// NONMATCHING: the count: the base keeps `cmp dword [rdi+0x1c], 0; je; inc r9d` where the
// build folds the increment into `cmp 1; sbb esi, -1` (InstCombine's FoldSelectIntoOp makes the
// select a zext add). A branch from a select is CodeGenPrepare's (a compare of a load with one
// use), so the base's select was made after the last InstCombine, by the link's late
// CFGSimplification: the increment was not an SSA value in any unit's own pipeline (round 406D
// probes: a count through a pointer gives two selects, not one)
int FUN_00ebf0f0(Object00ebf0f0 *self) /* derived name */
{
    const int count = countPlayingVoices();
    return count < 0 ? 0 : count;
}
