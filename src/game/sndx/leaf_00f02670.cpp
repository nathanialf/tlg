/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

extern "C" u64 sceKernelReadTsc();
extern "C" u64 sceKernelGetTscFrequency();
/* the NID EI-5-jlq2dE is this name's (tools/nid_names.py's hash, round 1788C);
 * not yet in config/nid_candidates.txt */
extern "C" int scePthreadGetthreadid();
extern "C" int sceNgs2VoiceGetState(Ngs2Handle00ecc780 *voice, void *state, u64 size);

/* derived names: what the NGS2 voice state of a channel voice holds (0x30
 * bytes, the sampler's: flags, envelope and peak heights, the decoded
 * samples and bytes) and of a pool voice (its first 0x10 bytes) */
struct VoiceState00f02670 { /* derived name */
    u32 flags;              /* bit 0 in use, bit 1 playing, bit 5 paused */
    f32 envelope;           /* +0x4 */
    f32 peak;               /* +0x8 */
    u32 unknownc;           /* +0xc */
    u64 decoded[2];         /* +0x10: the samples and the bytes decoded */
    u8 unknown20[0x10];
};

extern void *D_5a8e158;        /* derived name: the "SNDH" mark before the parts */
extern void *D_5a8e160;        /* derived name: the "SNDF" mark after them */
extern const char D_152254e[]; /* "SNDH" */
extern const char D_1522552[]; /* "SNDF" */
extern const char D_15c430d[]; /* "System buffer has broken\n" */
extern const char D_15c1ed7[]; /* "$%x,$%p,%d:VOICE_FINISHED\n" */
extern volatile s32 D_5a8e0ec; /* derived name */
extern u32 D_179efa0;          /* the log mask */

/* derived names: what heads each part's memory in the arena (leaf_00f05a70.cpp) */
struct Chunk05a8e168 { /* derived name */
    char tag[4];
    u32 size;            /* +0x4 */
    Chunk05a8e168 *self; /* +0x8 */
    Chunk05a8e168 *next; /* +0x10 */
};

extern Chunk05a8e168 *D_5a8e168; /* derived name: the last part's chunk */

static const u32 kTraceVoice = 0x40000;    /* derived name */
static const float kSampleRate = 48000.0f; /* derived name */
static const float kLongestStep = 1.0f;    /* derived name */

int compareMemory(const void *a, const void *b, unsigned long size);      /* sndx_memory.cpp */
int FUN_00f03510(int code, int, int line, const char *format, ...);       /* derived name */
void FUN_00ef9ab0(int, u32 mask, int, int, int, const char *format, ...); /* derived name */
void FUN_00ed5340(float step);                                            /* derived name */
void FUN_00ed5f20(float step);                                            /* derived name */
void FUN_00ed6610(float step);                                            /* derived name */
void FUN_00ed6740();                                                      /* derived name */

/* derived name: whether the runtime's memory is whole: both marks as they
 * were written and every part's chunk between them, pointing at itself */
static inline bool sndxMemoryIntact() /* derived name */
{
    if (compareMemory(D_5a8e158, D_152254e, 4) != 0 || compareMemory(D_5a8e160, D_1522552, 4) != 0)
        return false;
    for (Chunk05a8e168 *chunk = D_5a8e168; chunk; chunk = chunk->next) {
        if (chunk < D_5a8e158 || D_5a8e160 < chunk || chunk->self != chunk)
            return false;
    }
    return true;
}

/* derived names: one update of the runtime by `step` seconds (the samples
 * played since the last one at 48000 a second when the update follows the
 * render, else the step held in 0 to 1): the hook before it, the memory's
 * check, the mix (FUN_00ed5340) under the flush lock, FUN_00ed5f20, the
 * update of the instances (FUN_00ed6610) under the runtime's mutex, each
 * channel voice's and pool voice's NGS2 state read back (a finished voice
 * marked and traced), FUN_00ed6740, the check again, the update's three
 * times and its count, the hook after it; the step the stage at +0x17a4 */
// NONMATCHING: 56/622, 2474 bytes for 2434 in the mini with sndx_memory.cpp (compareMemory inlined
// as the base's four alignment-dispatched compares). The skeleton, stages, locks, loops and time
// spans are the base's order. Two classes (round 1790C): (1) the base never reloads D_5a8e170
// after a plain store through it (0xf026f1 to 0xf0270b, 0xf02c4b/0xf02c55, 0xf02f9a to 0xf02fb3),
// only after calls and volatile accesses, where this build reloads after every store
// (-fno-strict-aliasing, the variable external): GlobalsModRef on an internal variable, the
// link's question (cookbook 16380; local_proof refuses it); (2) +0x1818 is read whole, `mov rdx,
// qword [rcx+0x1818]; sub eax, edx`: measured with the field read and written as volatile (a
// probe, 57/623): the one form that keeps the load 64-bit, not written (no lock-prefixed site).
// The dead second argument of FUN_00f03510 is set single-unit
int FUN_00f02670(float step) /* derived name */
{
    if (D_5a8e170->beforeUpdate)
        D_5a8e170->beforeUpdate(D_5a8e170->beforeUpdateData, 0, step);
    D_5a8e170->stage = 1;
    const u64 start = sceKernelReadTsc();
    if (D_5a8e170->isUpdateSyncRender) {
        /* volatile: the output's thread counts the samples while this reads them */
        volatile u64 samples = D_5a8e170->samples;
        D_5a8e170->now = samples - D_5a8e170->lastSamples;
        D_5a8e170->lastSamples = samples;
        step = D_5a8e170->now / kSampleRate;
    } else {
        step = step < 0.0f ? 0.0f : (kLongestStep < step ? kLongestStep : step);
    }
    if (!sndxMemoryIntact())
        return FUN_00f03510(-12, 0, 868, D_15c430d);
    D_5a8e170->lock0.lock();
    D_5a8e170->unknown10 = scePthreadGetthreadid();
    D_5a8e170->stage = 2;
    D_5a8e170->lock18.lock();
    FUN_00ed5340(step);
    D_5a8e170->lock18.unlock();
    const u64 mixed = sceKernelReadTsc();
    D_5a8e170->stage = 3;
    FUN_00ed5f20(step);
    D_5a8e170->stage = 4;
    D_5a8dfa0->mutex.lock();
    D_5a8e170->stage = 5;
    FUN_00ed6610(step);
    D_5a8e170->stage = 6;
    D_5a8dfa0->mutex.unlock();
    VoiceState00f02670 state;
    for (u32 i = 0; i < D_5a8dfa0->channelVoices; ++i) {
        SndxChannel05a8dfa0 *channel = &D_5a8dfa0->channels[i];
        Ngs2Handle00ecc780 *handle;
        sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, channel->index, &handle);
        sceNgs2VoiceGetState(handle, &state, sizeof(state));
        if ((channel->flags & 0x101) == 1) {
            if ((state.flags & 0x22) == 2) {
                channel->flags |= 0x10;
            } else {
                if ((channel->flags & 0x10) && (state.flags & 0x20))
                    ++D_5a8dfa0->unknown4cb0;
                channel->flags &= ~0x10u;
            }
            if (state.flags & 1) {
                channel->decoded[0] = state.decoded[0];
                channel->decoded[1] = state.decoded[1];
                channel->envelope = state.envelope;
                channel->peak = state.peak;
            } else {
                channel->flags |= 0x100;
                if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0) {
                    SndxPart00f0b5d0 *owner = channel->owner;
                    FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, D_15c1ed7,
                                 owner ? (owner->source ? owner->source->handle : -7) : 0,
                                 owner ? owner->unknown130 : 0, channel->index);
                }
            }
        }
        if (channel->flags & 1)
            ++channel->age;
    }
    for (u32 i = 0; i < D_5a8dfa0->at9Voices; ++i) {
        if (D_5a8dfa0->at9Channels[i].flags & 1)
            ++D_5a8dfa0->at9Channels[i].age;
    }
    for (u32 i = 0; i < D_5a8dfa0->voices; ++i) {
        SndxVoice00f0b5d0 *voice = D_5a8dfa0->pool->voice(i);
        if (!(voice->flags & 1))
            continue;
        if (!(voice->flags & 0x100)) {
            Ngs2Handle00ecc780 *handle;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &handle);
            sceNgs2VoiceGetState(handle, &state, 0x10);
            if (state.flags & 2)
                voice->flags |= 0x10;
            else
                voice->flags &= ~0x10u;
            if (state.flags & 1) {
                voice->peak = state.peak;
                voice->envelope = state.envelope;
            } else {
                voice->peak = 0.0f;
                voice->envelope = 0.0f;
            }
        }
        ++voice->age;
    }
    D_5a8e170->stage = 7;
    FUN_00ed6740();
    D_5a8e170->stage = 8;
    D_5a8e170->unknown10 = -1;
    D_5a8e170->lock0.unlock();
    if (!sndxMemoryIntact())
        return FUN_00f03510(-12, 0, 934, D_15c430d);
    const u64 end = sceKernelReadTsc();
    const float render = end - mixed;
    const float mix = mixed - start;
    const float whole = end - start;
    D_5a8e170->updateTime = whole / sceKernelGetTscFrequency();
    D_5a8e170->mixTime = mix / sceKernelGetTscFrequency();
    D_5a8e170->renderTime = render / sceKernelGetTscFrequency();
    D_5a8e170->stage = 0;
    ++D_5a8e170->updates;
    if (D_5a8e170->afterUpdate)
        D_5a8e170->afterUpdate(D_5a8e170->afterUpdateData, 1, step);
    return 0;
}
