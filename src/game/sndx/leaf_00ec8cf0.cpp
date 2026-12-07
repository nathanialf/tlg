/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sce_audio3d.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

/* derived names: a voice of the runtime (its index in the voice rack at
 * +0x8; the list it is on at +0xa8, the next on that list at +0xb0, as
 * leaf_00ee63b0.cpp reads them) */
struct VoiceOps00f0b830; /* derived name */

struct SndxVoice00f0b5d0 {   /* derived name */
    SndxPart00f0b5d0 *owner; /* +0x0: the part that has it, stopped when another takes it */
    u16 index;               /* +0x8 */
    u8 unknowna[0x6];
    const VoiceOps00f0b830 *ops; /* +0x10 */
    u8 unknown18[0x4];
    u32 flags;    /* +0x1c: 1 when taken; bit 1 has its function at +0x20 of the ops called */
    u8 unknown20; /* +0x20 */
    u8 unknown21; /* +0x21: +0x22 when taken */
    u8 unknown22; /* +0x22 */
    u8 unknown23;
    u16 unknown24; /* +0x24: +0x26 when taken */
    u16 unknown26; /* +0x26 */
    u32 unknown28; /* +0x28: +0x2c when taken */
    u32 unknown2c; /* +0x2c */
    u32 unknown30; /* +0x30 */
    u8 unknown34[0x4];
    float unknown38[4]; /* +0x38 */
    u32 waveform;       /* +0x48: the start's waveform type (FUN_00ec62a0) */
    u8 unknown4c[0x4c];
    u32 unknown98; /* +0x98 */
    u32 unknown9c; /* +0x9c */
    u32 object;    /* +0xa0: the 3D audio object (sceAudio3dObjectReserve), -1 when taken */
    u8 unknowna4[4];
    u32 slot; /* +0xa8 */
    u8 unknownac[4];
    SndxVoice00f0b5d0 *next; /* +0xb0 */
};

/* derived names: the runtime's lists of voices, 0x98 bytes each from +0x138 */
struct VoiceList00ec8cf0 { /* derived name */
    SndxVoice00f0b5d0 *head;
    u8 unknown8[0x90];
};

/* derived names: what a voice's +0x10 points to: a function at +0x20 called
 * with the voice and 2 */
struct VoiceOps00f0b830 { /* derived name */
    u8 unknown0[0x20];
    void (*unknown20)(SndxVoice00f0b5d0 *voice, int unknown1); /* +0x20 */
};

struct Pool00ec8cf0; /* derived name: FUN_00f0ba00's pool of voices */

struct Runtime00ec8cf0 { /* derived name */
    u8 unknown0[0x20];
    Pool00ec8cf0 *at9Pool; /* +0x20: the pool of the AT9 voices (FUN_00ec62a0) */
    u8 unknown28[0x8];
    u32 at9Voices; /* +0x30: its count */
    u8 unknown34[0x4];
    Pool00ec8cf0 *channelPool; /* +0x38: the pool of the channel voices (FUN_00ec62a0) */
    u8 unknown40[0x8];
    u32 channelVoices; /* +0x48: its count */
    u8 unknown4c[0x4];
    Pool00ec8cf0 *pool; /* +0x50 */
    u32 voices;         /* +0x58: the pool's count */
    u8 unknown5c[0x24];
    Ngs2Handle00ecc780 *rack; /* +0x80: the voice rack */
    u8 unknown88[0xb0];
    VoiceList00ec8cf0 lists[1]; /* +0x138 */
};

extern Runtime00ec8cf0 *D_5a8dfa0; /* derived name */

/* derived names: what a part is started with: 1 at +0x0 for an object of
 * the 3D audio port, the waveform type (+0x4), the slot at *ids (the list
 * its voice goes on), a count that must not be 0 (+0x10), the channels
 * (+0x14: the value FUN_00ec8cf0 sends to the voice, the count of voices
 * FUN_00ec62a0 asks of each pool) and the part's source (+0x30) */
struct Start00ec8cf0 { /* derived name */
    u32 unknown0;      /* +0x0 */
    u32 waveform;      /* +0x4 */
    const u32 *ids;    /* +0x8 */
    u32 count;         /* +0x10 */
    u32 channels;      /* +0x14 */
    u8 unknown18[0x18];
    Source00ecc880 *source; /* +0x30: the part's */
};

/* derived names: the request for a voice (FUN_00f0ba00 fills the rest) */
struct Request00ec8cf0 { /* derived name */
    SndxPart00f0b5d0 *part;
    SndxVoice00f0b5d0 *voices[32]; /* +0x8: FUN_00f0ba00's */
    s32 unknown108;                /* +0x108: the count of voices */
    const Start00ec8cf0 *start;    /* +0x110 */
};

/* derived names: the NGS2 parameter of id 0x20000000 */
struct Ngs2StartParam00ec8cf0 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 value;
    u32 unknownc;
};

int FUN_00f0ba00(Request00ec8cf0 *request, int unknown1, Pool00ec8cf0 *pool,
                 int last); /* derived name; not traced */

/* derived name: each voice of a part whose flag's bit 1 is set given its
 * function at +0x20 with 2 */
static inline void signalVoices(SndxVoice00f0b5d0 *const *voices, u32 count) /* derived name */
{
    for (u32 i = 0; i < count; ++i) {
        SndxVoice00f0b5d0 *voice = voices[i];
        if (voice->flags & 2)
            voice->ops->unknown20(voice, 2);
    }
}

/* derived name: a voice taken by the part: the part that had it stopped,
 * its state set again */
static inline void takeVoice(SndxVoice00f0b5d0 *voice, SndxPart00f0b5d0 *part) /* derived name */
{
    if (voice->owner)
        FUN_00f0b5d0(voice->owner, 1);
    voice->owner = part;
    voice->flags = 1;
    voice->unknown20 = 0;
    voice->unknown21 = voice->unknown22;
    voice->unknown24 = voice->unknown26;
    voice->unknown28 = voice->unknown2c;
    voice->unknown30 = 0;
    voice->unknown98 = 0;
    voice->unknown9c = 0;
    voice->unknown38[0] = 0.0f;
    voice->unknown38[1] = 0.0f;
    voice->unknown38[2] = 0.0f;
    voice->unknown38[3] = 0.0f;
    voice->object = -1;
}

/* derived name: the voices of the request: the voices of the part that had
 * each one signalled, then each voice of the request's part taken by it */
void FUN_00f0b830(Request00ec8cf0 *request) /* derived name */
{
    SndxPart00f0b5d0 *const part = request->part;
    for (u32 i = 0; i < static_cast<u32>(request->unknown108); ++i) {
        SndxPart00f0b5d0 *other = request->voices[i]->owner;
        if (!other)
            continue;
        signalVoices(other->voices, other->state);
        signalVoices(other->others, other->pending);
    }
    const u32 count = part->state;
    for (u32 i = 0; i < count; ++i)
        takeVoice(part->voices[i], part);
    const u32 others = part->pending;
    for (u32 i = 0; i < others; ++i)
        takeVoice(part->others[i], part);
}

/* derived name: a part started: -1 with no pool, -7 for a start without a
 * count or ids; the part stopped first when it is playing, a voice asked of
 * the pool (its error returned), the value sent to the voice, and in state 1
 * the voice put on the runtime's list of its slot; 0 */
// NONMATCHING: three compiles; frame, calls, parameter block and the push on
// the list are the base's. (1) The base keeps the pool's load from the first
// test (`mov rdx, [rcx+0x50]; test rdx, rdx`) and reloads the runtime and the
// pool only after the stop's call (load PRE); the build tests memory and
// reloads both after the store to +0x128. (2) The base tests the state
// (`movzx ecx, byte [r14+0x100]; cmp ecx, 1`) before the slot as 32 bits;
// the build tests the slot first as 64 bits (`cmp rax, 0x7e`), written in
// either order. (3) The multiply by 0x98 is scheduled before the store of the
// slot. Lead for (2): the slot read inside the case.
int FUN_00ec8cf0(SndxPart00f0b5d0 *part, const Start00ec8cf0 *start) /* derived name */
{
    Request00ec8cf0 request;
    if (!D_5a8dfa0->pool)
        return -1;
    if (start->count == 0 || !start->ids)
        return -7;
    if (part->state || part->pending)
        FUN_00f0b5d0(part, 0);
    request.part = part;
    request.unknown108 = 0;
    request.start = start;
    part->source = start->source;
    const int result = FUN_00f0ba00(&request, 0, D_5a8dfa0->pool, D_5a8dfa0->voices - 1);
    if (result < 0)
        return result;
    FUN_00f0b830(&request);
    Ngs2StartParam00ec8cf0 parameter;
    Ngs2Handle00ecc780 *handle;
    sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack, part->voices[0]->index, &handle);
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 0x20000000;
    parameter.value = start->channels;
    parameter.unknownc = 0;
    sceNgs2VoiceControl(handle, &parameter.header);
    const u32 slot = *start->ids;
    switch (part->state) {
    case 1:
        if (slot < 127) {
            if (SndxVoice00f0b5d0 *voice = part->voices[0]) {
                SndxVoice00f0b5d0 **head = &D_5a8dfa0->lists[slot].head;
                voice->slot = slot;
                voice->next = *head;
                *head = voice;
            }
        }
        break;
    }
    return 0;
}

/* derived names: the trace and the report of the sound runtime
 * (leaf_00eccf50.cpp); their unread parameters are left unset by the base */
void FUN_00ef9ab0(int, u32 mask, int, int, int, const char *format, ...); /* derived name */
int FUN_00ecc3c0(int code, int, int line, const char *format, ...);       /* derived name */

static const u32 kTraceVoice = 0x40000; /* derived name */

/* derived name: set while the 3D audio port is in use */
extern bool D_5a8df98;
extern unsigned int D_179ef90; /* derived name: the port, -1 when closed */
/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0ec;   /* derived name */
extern const char D_15c1ef2[34]; /* "$%x,$%p,%d:VOICE_ALLOC_AT9 %d/%d\n" */
extern const char D_15c1f14[38]; /* "$%x,$%p,%d:VOICE_ALLOC_CHANNEL %d/%d\n" */
extern const char D_15c1f3a[32]; /* "Unsupported waveform type (%d)\n" */
extern const char D_15c1f5a[68]; /* the report that the 3D audio library was not loaded */
extern const char D_15c1f9e[40]; /* "Failed to sceAudio3dObjectReserve (%X)\n" */

/* derived name: a part started for a waveform: the part stopped first when
 * it is playing; for AT9 (0x42) a voice of the AT9 pool for each channel,
 * then for every supported type a voice of the channel pool for each
 * channel (an error of the pool returned), each traced; the voices taken;
 * the first channel voice given the waveform type and, for an object of the
 * 3D audio port, an object reserved for it (its result returned) */
// NONMATCHING: 754 bytes for 747 in a mini with leaf_00eccf50.cpp (2 compiles; single-unit the report's
// and the trace's unread arguments are set): every instruction equal but the 3D audio flag's test, the base's
// `mov al, byte [D_5a8df98]; and al, 1; je` against the build's `movzx eax; and eax, 1; cmp eax, 1; jne`
// (FUN_00ec6090's base has the build's form for the same flag)
int FUN_00ec62a0(SndxPart00f0b5d0 *part, const Start00ec8cf0 *start) /* derived name */
{
    if (part->state || part->pending)
        FUN_00f0b5d0(part, 0);
    Request00ec8cf0 request;
    request.part = part;
    request.unknown108 = 0;
    request.start = start;
    part->source = start->source;
    switch (start->waveform) {
    case 0x42:
        for (u32 i = 0; i < start->channels; ++i) {
            const int result =
                FUN_00f0ba00(&request, i, D_5a8dfa0->at9Pool, D_5a8dfa0->at9Voices - 1);
            if (result < 0)
                return result;
            if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0)
                FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, D_15c1ef2,
                             part->source ? part->source->id : -7, part->unknown130,
                             part->voices[i]->index, i, start->channels);
        }
        /* fall through */
    case 0x0:
    case 0x1:
    case 0x4:
    case 0x5:
    case 0x8:
    case 0x9:
    case 0xc:
    case 0xd:
    case 0x10:
    case 0x11:
    case 0x14:
    case 0x15:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x28:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
        for (u32 i = 0; i < start->channels; ++i) {
            const int result =
                FUN_00f0ba00(&request, i, D_5a8dfa0->channelPool, D_5a8dfa0->channelVoices - 1);
            if (result < 0)
                return result;
            if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0)
                FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, D_15c1f14,
                             part->source ? part->source->id : -7, part->unknown130,
                             part->others[i]->index, i, start->channels);
        }
        break;
    default:
        FUN_00ecc3c0(-8, 0, 2409, D_15c1f3a, start->waveform);
        break;
    }
    FUN_00f0b830(&request);
    int result = 0;
    if (request.part->pending) {
        SndxVoice00f0b5d0 *voice = request.part->others[0];
        voice->waveform = start->waveform;
        if (start->unknown0 == 1 && voice->object == static_cast<u32>(-1)) {
            if (D_5a8df98) {
                result = sceAudio3dObjectReserve(D_179ef90, &voice->object);
                if (result < 0)
                    FUN_00ecc3c0(result, 0, 2440, D_15c1f9e, result);
            } else {
                FUN_00ecc3c0(part->source ? part->source->id : -7, 0, 2436, D_15c1f5a);
            }
        }
    }
    return result;
}
