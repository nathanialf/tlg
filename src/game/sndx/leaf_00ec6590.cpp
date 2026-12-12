/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

/* derived names: a voice of the runtime, as far as the events read it: its
 * index in the voice rack and its flags (leaf_00ec8cf0.cpp) */
struct SndxVoice00f0b5d0 {   /* derived name */
    SndxPart00f0b5d0 *owner; /* +0x0 */
    u16 index;               /* +0x8 */
    u8 unknowna[0x12];
    u32 flags; /* +0x1c: 2 playing, 0x20 paused, 0x80 released */
};

struct Runtime00ec6590 { /* derived name */
    u8 unknown0[0x78];
    Ngs2Handle00ecc780 *voiceRack; /* +0x78 */
};

extern Runtime00ec6590 *D_5a8dfa0; /* derived name */

/* derived names: the NGS2 parameter of id 0x10000009 */
struct Ngs2PeakParam00ec6590 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 enable;
    u32 unknownc;
};

void FUN_00ef9ab0(int, u32 mask, int, int, int, const char *format, ...); /* derived name */
int FUN_00ecc3c0(int code, int, int line, const char *format, ...);       /* derived name */

/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0ec; /* derived name */

extern const char D_15c1fc6[]; /* "$%x,$%p,%d:VOICE_PLAY %d/%d\n" */
extern const char D_15c1fe3[]; /* "$%x,$%p,%d:VOICE_STOP %d/%d\n" */
extern const char D_15c2000[]; /* "$%x,$%p,%d:VOICE_RELEASE %d/%d\n" */
extern const char D_15c2020[]; /* "$%x,$%p,%d:VOICE_PAUSE %d/%d\n" */
extern const char D_15c203e[]; /* "$%x,$%p,%d:VOICE_RESUME %d/%d\n" */
extern const char D_15c205d[]; /* "$%x,$%p,%d:VOICE_PEAK %d/%d\n" */
extern const char D_15c207a[]; /* "Unknown synthesizer event type (%d)\n" */

static const u32 kTraceVoice = 0x40000; /* derived name */

/* derived name: the trace of an event for one of the part's voices */
static inline void sndxTraceVoice(const char *format, const SndxPart00f0b5d0 *part,
                                  const SndxVoice00f0b5d0 *voice, u32 i) /* derived name */
{
    if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0) {
        FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, format, part->source ? part->source->id : -7,
                     part->unknown130, voice->index, i, part->pending);
    }
}

/* derived name: an event sent to a voice of a rack (leaf_00eccf50.cpp's) */
static inline void sndxVoiceEvent(Ngs2Handle00ecc780 *voice, u32 event) /* derived name */
{
    Ngs2EventParam00ecc780 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 6;
    parameter.event = event;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived name: the peak meter of a voice of a rack switched on or off */
static inline void sndxVoicePeak(Ngs2Handle00ecc780 *voice, u32 enable) /* derived name */
{
    Ngs2PeakParam00ec6590 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 0x10000009;
    parameter.enable = enable;
    parameter.unknownc = 0;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived name: an event sent to each voice of the part's order */
static inline void sndxPartEvent(SndxPart00f0b5d0 *part, u32 event) /* derived name */
{
    for (u32 i = 0; i < part->orderCount; ++i) {
        SndxVoice00f0b5d0 *voice = part->others[part->order[i]];
        if (voice) {
            Ngs2Handle00ecc780 *handle;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, voice->index, &handle);
            sndxVoiceEvent(handle, event);
        }
    }
}

/* derived name: an event of the synthesizer for a part's voices: each voice
 * traced and its flags changed, then the event sent to the voices of the
 * part's order (play 0, pause 4, resume 5, release 1, stop 2; the peak
 * meter switched on) */
// NONMATCHING: 414/429 in the mini with leaf_00eccf50.cpp (the trace's dead arguments go there),
// 1805 bytes against 1805, four compiles (round 1766S). One class in four places, the first loop
// of the cases 0 to 3: the base reads the count of others again right after the trace's call
// (`call 0xef9ab0; mov al, [r13+0x101]`, 0xec6657) and carries it over the store of the voice's
// flags; the build reads it again after that store (`mov [r12+0x1c], eax; mov al, [r13+0x101]`).
// GVN's load PRE puts the load in the one predecessor where it is not available
// (GVN.cpp PerformLoadPRE): in the base that is the trace's block, so the flags' store through
// the voice does not clobber `part->pending` there; here it does (-fno-strict-aliasing: BasicAA
// has a loaded pointer against an argument). Measured: `part` declared __restrict changes
// nothing (compile 3: CaptureTracking gives up past 20 uses of the argument); the first loops
// as one inline function with a __restrict part (a throwaway diagnostic, s1766/
// leaf_00ec6590.cpp.diag6) read the count ONCE before the loop (the call no longer clobbers
// it either: 13/429): the base's fact is narrower than no-alias: the int store through the
// voice does not clobber the part's byte, the call does: what type-based alias analysis
// says of two members of two structs (a hypothesis: nothing compiled with it). The same class is
// noted in FUN_00edd500, FUN_00ec8cf0 and FUN_00eff690 (leaf_00edd500.cpp, leaf_00ec8cf0.cpp,
// leaf_00efa740.cpp): a region question for the sndx prefix (which stores clobber which loads),
// not this function's. Settled on the way: the frame (the event's block at rbp-0x40 beside the
// guard, the handle at rbp-0x48) needs the peak's 16-byte block in an inline function of its
// own (its alloca is then first in the entry and the stack colouring merges the events' blocks
// into it); written in the case, the handle's slot comes first (compiles 2, 3).
int FUN_00ec6590(SndxPart00f0b5d0 *part, u32 event) /* derived name */
{
    if (part->pending) {
        switch (event) {
        case 0:
            for (u32 i = 0; i < part->pending; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[i];
                if (voice) {
                    sndxTraceVoice(D_15c1fc6, part, voice, i);
                    voice->flags = (voice->flags & ~0xb0) | 2;
                }
            }
            sndxPartEvent(part, 0);
            break;
        case 1:
            for (u32 i = 0; i < part->pending; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[i];
                if (voice) {
                    sndxTraceVoice(D_15c2020, part, voice, i);
                    voice->flags |= 0x20;
                }
            }
            sndxPartEvent(part, 4);
            break;
        case 2:
            for (u32 i = 0; i < part->pending; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[i];
                if (voice) {
                    sndxTraceVoice(D_15c203e, part, voice, i);
                    voice->flags &= ~0x20;
                }
            }
            sndxPartEvent(part, 5);
            break;
        case 3:
            for (u32 i = 0; i < part->pending; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[i];
                if (voice) {
                    sndxTraceVoice(D_15c2000, part, voice, i);
                    voice->flags |= 0x80;
                }
            }
            sndxPartEvent(part, 1);
            break;
        case 4:
            break;
        case 6:
            for (u32 i = 0; i < part->pending; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[i];
                if (voice)
                    sndxTraceVoice(D_15c1fe3, part, voice, i);
            }
            sndxPartEvent(part, 2);
            break;
        case 7:
            for (u32 i = 0; i < part->pending; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[i];
                if (voice)
                    sndxTraceVoice(D_15c205d, part, voice, i);
            }
            for (u32 i = 0; i < part->orderCount; ++i) {
                SndxVoice00f0b5d0 *voice = part->others[part->order[i]];
                if (voice) {
                    Ngs2Handle00ecc780 *handle;
                    sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, voice->index, &handle);
                    sndxVoicePeak(handle, 1);
                }
            }
            break;
        default:
            FUN_00ecc3c0(-7, 0, 2668, D_15c207a, event);
            break;
        }
    }
    return 0;
}
