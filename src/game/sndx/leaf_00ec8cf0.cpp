/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_types.h"

/* derived names: a voice of the runtime (its index in the voice rack at
 * +0x8; the list it is on at +0xa8, the next on that list at +0xb0, as
 * leaf_00ee63b0.cpp reads them) */
struct SndxVoice00f0b5d0 { /* derived name */
    u8 unknown0[0x8];
    u16 index; /* +0x8 */
    u8 unknowna[0x9e];
    u32 slot; /* +0xa8 */
    u8 unknownac[4];
    SndxVoice00f0b5d0 *next; /* +0xb0 */
};

/* derived names: the runtime's lists of voices, 0x98 bytes each from +0x138 */
struct VoiceList00ec8cf0 { /* derived name */
    SndxVoice00f0b5d0 *head;
    u8 unknown8[0x90];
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
    u8 unknown8[0x100];
    s32 unknown108;             /* +0x108 */
    const Start00ec8cf0 *start; /* +0x110 */
};

/* derived names: the NGS2 parameter of id 0x20000000 */
struct Ngs2StartParam00ec8cf0 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 value;
    u32 unknownc;
};

int FUN_00f0ba00(Request00ec8cf0 *request, int unknown1, Pool00ec8cf0 *pool,
                 int last);                  /* derived name; not traced */
void FUN_00f0b830(Request00ec8cf0 *request); /* derived name; not traced */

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
    sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack, player->part.voice->index, &handle);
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
            if (SndxVoice00f0b5d0 *voice = player->part.voice) {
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
