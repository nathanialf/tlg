/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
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
    u8 unknown48[0x50];
    u32 unknown98; /* +0x98 */
    u32 unknown9c; /* +0x9c */
    s32 unknowna0; /* +0xa0: -1 when taken */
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
    u8 unknown0[0x50];
    Pool00ec8cf0 *pool; /* +0x50 */
    u32 voices;         /* +0x58: the pool's count */
    u8 unknown5c[0x24];
    Ngs2Handle00ecc780 *rack; /* +0x80: the voice rack */
    u8 unknown88[0xb0];
    VoiceList00ec8cf0 lists[1]; /* +0x138 */
};

extern Runtime00ec8cf0 *D_5a8dfa0; /* derived name */

/* derived names: what a part is started with: the slot at *ids (the list
 * its voice goes on), a count that must not be 0 (+0x10), the value sent to
 * the voice (+0x14) and one kept in the player (+0x30) */
struct Start00ec8cf0 { /* derived name */
    u8 unknown0[0x8];
    const u32 *ids; /* +0x8 */
    u32 count;      /* +0x10 */
    u32 value;      /* +0x14 */
    u8 unknown18[0x18];
    u64 kept; /* +0x30 */
};

/* derived names: a part and what follows it in its owner */
struct Player00ec8cf0 { /* derived name */
    SndxPart00f0b5d0 part;
    u8 unknown108[0x20];
    u64 kept; /* +0x128: the start's +0x30 */
};

/* derived names: the request for a voice (FUN_00f0ba00 fills the rest) */
struct Request00ec8cf0 { /* derived name */
    Player00ec8cf0 *player;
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
    voice->unknowna0 = -1;
}

/* derived name: the voices of the request: the voices of the part that had
 * each one signalled, then each voice of the player's part taken by it */
// NONMATCHING: 462 bytes against 449, 69/119 (3 compiles): everything up to the player's part is the
// base's; in the two take loops the base keeps an index counted up from 0 (`mov rbx, [r15 + r12*8]`,
// `inc r12; cmp r14d, r12d; jne`, the count zero-extended and tested in 64 bits), the build walks a
// pointer and counts the count down (`add r12, 8; dec r15d`). The index as int or as u8 gives the
// same or worse: the loop's form, not the index type. A u64 index (round 1305E, for the base's 64-bit
// guard `test r14, r14`) gives that guard but still the pointer walk with a 64-bit count down: the base's
// exit test is a truncated compare of a widened index (`cmp r14d, r12d`) that LSR left alone
void FUN_00f0b830(Request00ec8cf0 *request) /* derived name */
{
    Player00ec8cf0 *const player = request->player;
    for (u32 i = 0; i < static_cast<u32>(request->unknown108); ++i) {
        SndxPart00f0b5d0 *part = request->voices[i]->owner;
        if (!part)
            continue;
        signalVoices(part->voices, part->state);
        signalVoices(part->others, part->pending);
    }
    SndxPart00f0b5d0 *const part = &player->part;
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
int FUN_00ec8cf0(Player00ec8cf0 *player, const Start00ec8cf0 *start) /* derived name */
{
    Request00ec8cf0 request;
    if (!D_5a8dfa0->pool)
        return -1;
    if (start->count == 0 || !start->ids)
        return -7;
    if (player->part.state || player->part.pending)
        FUN_00f0b5d0(&player->part, 0);
    request.player = player;
    request.unknown108 = 0;
    request.start = start;
    player->kept = start->kept;
    const int result = FUN_00f0ba00(&request, 0, D_5a8dfa0->pool, D_5a8dfa0->voices - 1);
    if (result < 0)
        return result;
    FUN_00f0b830(&request);
    Ngs2StartParam00ec8cf0 parameter;
    Ngs2Handle00ecc780 *handle;
    sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack, player->part.voices[0]->index, &handle);
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 0x20000000;
    parameter.value = start->value;
    parameter.unknownc = 0;
    sceNgs2VoiceControl(handle, &parameter.header);
    const u32 slot = *start->ids;
    switch (player->part.state) {
    case 1:
        if (slot < 127) {
            if (SndxVoice00f0b5d0 *voice = player->part.voices[0]) {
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
