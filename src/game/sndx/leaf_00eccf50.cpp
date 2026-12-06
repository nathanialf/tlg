/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sce_audio3d.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_types.h"

/* derived names: a voice of the runtime's submixer rack */
struct Mixer00ec8e90 { /* derived name */
    u8 unknown0[0x8];
    u16 index; /* +0x8: its place in the rack */
    u8 unknowna[0x12];
    u32 flags; /* +0x1c */
};

/* derived names: a node of a tree of eight children, counted at +0x4c */
struct Node00eccf50 { /* derived name */
    u32 id;           /* +0x0: the report's "bussId" */
    u8 unknown4[0x4];
    Ngs2Handle00ecc780 *voice; /* +0x8: the voice FUN_00ecd060 patches to, when it has one */
    Ngs2Handle00ecc780 *rack;  /* +0x10: a rack whose voice 0 FUN_00ecccc0 gives the levels */
    u8 unknown18;              /* +0x18: set once the group's voices were sent event 0 */
    u8 unknown19;              /* +0x19 */
    u8 unknown1a;
    u8 levelCount; /* +0x1b: the levels at +0x28 */
    u8 unknown1c[0x8];
    u32 unknown24;   /* +0x24: cleared by FUN_00ecccc0 */
    float levels[8]; /* +0x28: each sent to the rack's voice 0 as the block of id 2 */
    /* +0x48; volatile: the count of its users, which other threads change
     * (FUN_00ecc880 reads it again for its report after the test: 0xecc908,
     * 0xecc920) */
    volatile s32 users;
    /* +0x4c; volatile: the count other threads change (FUN_00ed1880 reads
     * it again for its report after the test: 0xed1971, 0xed1976) */
    volatile s32 references;
    Node00eccf50 *children[8]; /* +0x50 */
    Mixer00ec8e90 *mixer;      /* +0x90: its submixer, when it has one */
};

struct Group00ed1740; /* derived name: below */

/* derived names: the engine's runtime (the pointer at 0x5a8dfa0), its nodes
 * at +0xa8 */
struct Runtime00ecc880 { /* derived name */
    u8 unknown0[0x68];
    Ngs2Handle00ecc780 *rack68;       /* +0x68: a rack whose voice 0 FUN_00ed1740 patches in */
    Ngs2Handle00ecc780 *rack70;       /* +0x70: the rack whose voice 0 takes it */
    Ngs2Handle00ecc780 *voiceRack;    /* +0x78: the rack FUN_00ecc640's voices are in */
    Ngs2Handle00ecc780 *submixerRack; /* +0x80: the rack FUN_00ec8e90's are in */
    u8 unknown88[0x8];
    u32 count90; /* +0x90: rack68's voices from 1 on, the first group */
    u32 count94; /* +0x94: the second group, after the first */
    u8 unknown98[0x10];
    Node00eccf50 nodes[128]; /* +0xa8: node 0 is not given out */
    Group00ed1740 *group;    /* +0x4ca8: FUN_00ecccc0's group of voices */
};

extern Runtime00ecc880 *D_5a8dfa0; /* derived name */

/* derived name: one reference more on every node below a node, and on the
 * node itself when `self` is set (the children are always counted) */
void FUN_00eccf50(Node00eccf50 *node, int self) /* derived name */
{
    /* volatile: the count other threads change, as read (the frame slots at
     * rbp-0x24 and rbp-0x28, as tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    for (int i = 0; i < 8; ++i) {
        if (node->children[i])
            FUN_00eccf50(node->children[i], 1);
    }
    if (self) {
        do {
            current = node->references;
            next = current + 1;
        } while (sndxCompareAndSwap(const_cast<s32 *>(&node->references), current, next) !=
                 current);
    }
}

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c2709[]; /* the source file's path (sndx_engine_ngs2_orbis.c) */
extern const char D_15c2673[]; /* "Invalid Patch Ref Count (%d) bussId=%d\n" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00ecc3c0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c2709, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived name: one reference less on every node below a node, and on the
 * node itself when `self` is set (FUN_00eccf50's reverse); a count gone
 * negative is reported and set back to 0 */
void FUN_00ed1880(Node00eccf50 *node, int self) /* derived name */
{
    /* volatile: the count other threads change, as read (see FUN_00eccf50) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    for (int i = 0; i < 8; ++i) {
        if (node->children[i])
            FUN_00ed1880(node->children[i], 1);
    }
    if (self) {
        do {
            current = node->references;
            next = current - 1;
        } while (sndxCompareAndSwap(const_cast<s32 *>(&node->references), current, next) !=
                 current);
        if (node->references < 0) {
            FUN_00ecc3c0(-1, 0, 804, D_15c2673, node->references, node->id);
            node->references = 0;
        }
    }
}

extern const char D_15c263d[]; /* "Invalid Patch Count (%d) instanceHandle=%d bussId=%d\n" */

/* derived names: what holds nodes in eight places */
struct Source00ecc880 { /* derived name */
    u32 id;             /* +0x0: the report's "instanceHandle" */
};

struct Owner00ecc880 { /* derived name */
    u8 unknown0[0x128];
    Source00ecc880 *source; /* +0x128: named in the report, -7 when there is none */
    void *unknown130;       /* +0x130: the trace's "$%p" */
    u8 unknown138[0x8];
    u8 held[8]; /* +0x140: set while the place holds a node */
};

static const u32 kOwnerPlaces = 8; /* derived name */
static const u32 kNodes = 128;     /* derived name */

/* derived name: the owner's place gives its node back: one user less of the
 * node (a count gone negative reported and set back to 0), one reference
 * less on every node below it, the place free */
void FUN_00ecc880(Owner00ecc880 *owner, u32 place, u32 index) /* derived name */
{
    if (place < kOwnerPlaces && index >= 1 && index < kNodes) {
        sndxReadUnlock(const_cast<s32 *>(&D_5a8dfa0->nodes[index].users));
        if (D_5a8dfa0->nodes[index].users < 0) {
            FUN_00ecc3c0(-1, 0, 883, D_15c263d, D_5a8dfa0->nodes[index].users,
                         owner->source ? owner->source->id : -7, index);
            D_5a8dfa0->nodes[index].users = 0;
        }
        FUN_00ed1880(&D_5a8dfa0->nodes[index], 0);
        owner->held[place] = 0;
    }
}

extern const char D_15c269b[]; /* "Failed to sceAudio3dObjectUnreserve (%X)\n" */
extern const char D_15c26c5[]; /* "$%x,$%p,%d:VOICE_FREE_CHANNEL %d\n" */
/* derived name: set while the 3D audio port is in use */
extern bool D_5a8df98;
extern unsigned int D_179ef90; /* derived name: the port, -1 when closed */
/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0ec; /* derived name */
extern const char D_14b35d1[]; /* "%s" */

int FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */

static const u32 kTraceVoice = 0x40000; /* derived name */

/* derived name: the trace of the runtime: the line printed when the log mask
 * holds one of `mask`'s bits; only the mask and the format are read (the
 * callers leave rdi, rdx, rcx and r8 unset) */
// NONMATCHING: 37/48, same size: the va_list's three lea and the call's
// arguments in another order (the list-ilp class of FUN_00eeadf0's residual)
void FUN_00ef9ab0(int, u32 mask, int, int, int, const char *format, ...) /* derived name */
{
    char text[256];
    va_list args;
    va_start(args, format);
    text[255] = 0;
    text[0] = 0;
    FUN_00ed2060(text, sizeof(text), format, args);
    va_end(args);
    if (D_179efa0 & mask)
        printf(D_14b35d1, text);
}

static const u32 kTracePrint = 4; /* derived name */

/* derived name: the file's own trace: the line formatted when the log mask
 * holds bit 2 or the debug switch D_5a8e0b0 is set, printed only for the mask
 * (read once, before the formatting); 0xf054e0 is its copy in another file */
// NONMATCHING: 54/58, same size: the overflow area's `lea rcx, [rbp + 0x10]` comes
// before the text's address in the base, after the call's arguments in the build
// (the list-ilp class of FUN_00eeadf0's residual)
void FUN_00ecc4a0(const char *format, ...) /* derived name */
{
    const u32 print = D_179efa0 & kTracePrint;
    if (print || D_5a8e0b0 != 0) {
        char text[256];
        va_list args;
        va_start(args, format);
        text[255] = 0;
        text[0] = 0;
        FUN_00ed2060(text, sizeof(text), format, args);
        va_end(args);
        if (print)
            printf(D_14b35d1, text);
    }
}

/* derived name: an event sent to a voice of a rack */
static inline void sndxVoiceEvent(Ngs2Handle00ecc780 *voice, u32 event) /* derived name */
{
    Ngs2EventParam00ecc780 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 6;
    parameter.event = event;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived names: a voice of the runtime's voice rack */
struct Voice00ecc640 {    /* derived name */
    Owner00ecc880 *owner; /* +0x0 */
    u16 index;            /* +0x8: its place in the rack */
    u8 unknowna[0x96];
    s32 object; /* +0xa0: its 3D audio object, -1 when it has none */
};

/* derived name: a voice freed: the event of `mode` sent to it (1 for mode 2,
 * 3 otherwise), its 3D audio object given back (line 1336), the trace */
void FUN_00ecc640(Voice00ecc640 *voice, int mode) /* derived name */
{
    Ngs2Handle00ecc780 *handle;
    sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, voice->index, &handle);
    if (mode == 2)
        sndxVoiceEvent(handle, 1);
    else
        sndxVoiceEvent(handle, 3);
    if (D_5a8df98 && voice->object != -1) {
        const int result = sceAudio3dObjectUnreserve(D_179ef90, voice->object);
        if (result < 0)
            FUN_00ecc3c0(result, 0, 1336, D_15c269b, result);
        voice->object = -1;
    }
    if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0) {
        FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, D_15c26c5,
                     voice->owner->source ? voice->owner->source->id : -7, voice->owner->unknown130,
                     voice->index, mode);
    }
}

extern const char D_15c21c2[]; /* "Unknown submixer event type (%d)\n" */

/* derived names: what drives a submixer's voice */
struct Submixer00ec8e90 { /* derived name */
    Mixer00ec8e90 *mixer; /* +0x0 */
    u8 unknown8[0xf8];
    u8 active; /* +0x100 */
};

struct Ngs2ValueParam00ec8e90 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 value;
    u32 unknownc; /* not set */
};

/* derived name: the parameter 0x20000005 of a voice set (its second word is
 * left as it is); a function of its own in the source: its block is laid
 * out before the caller's handle, as sndxVoiceEvent's */
static inline void sndxVoiceValue(Ngs2Handle00ecc780 *voice, u32 value) /* derived name */
{
    Ngs2ValueParam00ec8e90 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 0x20000005;
    parameter.value = value;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived name: an event sent to an active submixer's voice (line 3834
 * reports a type that is not one); -1 when the submixer is not active */
int FUN_00ec8e90(Submixer00ec8e90 *submixer, u32 type) /* derived name */
{
    int result = -1;
    if (submixer->active) {
        Mixer00ec8e90 *mixer = submixer->mixer;
        Ngs2Handle00ecc780 *handle;
        sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, mixer->index, &handle);
        result = 0;
        switch (type) {
        case 0:
            sndxVoiceEvent(handle, 0);
            mixer->flags = (mixer->flags & ~0xb2u) | 2;
            break;
        case 6:
            sndxVoiceEvent(handle, 2);
            break;
        case 1:
            sndxVoiceEvent(handle, 4);
            break;
        case 2:
            sndxVoiceEvent(handle, 5);
            break;
        case 3:
            sndxVoiceEvent(handle, 1);
            break;
        case 4:
            break;
        case 7:
            sndxVoiceValue(handle, 1);
            break;
        default:
            result = FUN_00ecc3c0(-7, 0, 3834, D_15c21c2, type);
            break;
        }
    }
    return result;
}

extern const char D_15c26e7[]; /* "$%x,$%p,%d:VOICE_FREE_DECODER %d\n" */

/* derived name: the trace of a voice's decoder freed */
void FUN_00ecc5d0(Voice00ecc640 *voice, int decoder) /* derived name */
{
    if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0) {
        FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, D_15c26e7,
                     voice->owner->source ? voice->owner->source->id : -7, voice->owner->unknown130,
                     voice->index, decoder);
    }
}

/* derived names: the parameter block of id 5, 24 bytes: a voice named to
 * another (the ints at +0x8 and +0xc are 0 at the one site) */
struct Ngs2PatchParam00ed1740 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 unknown8;
    u32 unknownc;
    Ngs2Handle00ecc780 *voice; /* +0x10 */
};

/* derived names: one of the racks of a group, 0x250 bytes */
struct GroupRack00ed1740 {    /* derived name */
    Ngs2Handle00ecc780 *rack; /* +0x0 */
    u8 unknown8[0x248];
};

/* derived names: one of the voices of a group, 40 bytes: its rack's place
 * and the node it belongs to */
struct GroupVoice00ed1740 { /* derived name */
    u8 unknown0[0x8];
    u32 rack; /* +0x8 */
    u32 node; /* +0xc: FUN_00ecccc0 */
    u8 unknown10[0x18];
};

/* derived names: a group of voices of two kinds: the first voice and the
 * count of each kind */
struct Group00ed1740 {        /* derived name */
    GroupRack00ed1740 *racks; /* +0x0 */
    u8 unknown8[0x8];
    GroupVoice00ed1740 *voices; /* +0x10 */
    u8 unknown18[0x4];
    u32 first[2]; /* +0x1c */
    u32 count[2]; /* +0x24 */
};

/* derived names: the parameter block of id 2, 16 bytes: a level for one of a voice's ports */
struct Ngs2LevelParam00ecd060 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 port;    /* +0x8 */
    float level; /* +0xc */
};

/* derived name: a voice's port given a level (the block of id 2) */
static inline void sndxVoiceLevel(Ngs2Handle00ecc780 *voice, u32 port,
                                  float level) /* derived name */
{
    Ngs2LevelParam00ecd060 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 2;
    parameter.port = port;
    parameter.level = level;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived name: the voices of the runtime's group that belong to node `id`
 * (voice 0 of each one's rack) sent event 0, once: only for a node marked
 * at +0x19, and the node is marked at +0x18 when one was */
static inline void sndxNodeStartVoices(u32 id) /* derived name */
{
    if (id && D_5a8dfa0->nodes[id].unknown19 && !(id < kNodes && D_5a8dfa0->nodes[id].unknown18)) {
        if (Group00ed1740 *group = D_5a8dfa0->group) {
            if (id < kNodes) {
                int sent = 0;
                for (u32 i = 0; i < group->count[0]; ++i) {
                    if (group->voices[i].node == id) {
                        Ngs2Handle00ecc780 *handle;
                        sceNgs2RackGetVoiceHandle(group->racks[group->voices[i].rack].rack, 0,
                                                  &handle);
                        sndxVoiceEvent(handle, 0);
                        ++sent;
                    }
                }
                if (sent)
                    D_5a8dfa0->nodes[id].unknown18 = 1;
            }
        }
    }
}

/* derived name: a node and every node below it set going, the children
 * first: the node's voices of the group started (sndxNodeStartVoices), then
 * +0x24 cleared and the node's levels given to the ports of voice 0 of its
 * rack */
// NONMATCHING: 626 bytes for 648, 25/155 (the loops, the event and level blocks are the base's).
// Left: the base keeps the node's id in r13d through the group's part and tests `id <= 127` in
// both places after the flags (flag 0x19, then id and flag 0x18, the group, then id again), and
// the tail takes the id as a phi: the loaded one on the early paths, a reload where the group's
// part ends (GVN's PRE: one predecessor without it). The build hoists `id > 127` above the flags
// and reloads the id after one join for every path. With the id read again in each place (the
// first form compiled) the flags' order is the base's but the loop reloads the id after its calls
void FUN_00ecccc0(Node00eccf50 *node) /* derived name */
{
    for (int i = 0; i < 8; ++i) {
        if (node->children[i])
            FUN_00ecccc0(node->children[i]);
    }
    sndxNodeStartVoices(node->id);
    D_5a8dfa0->nodes[node->id].unknown24 = 0;
    if (D_5a8dfa0->nodes[node->id].rack) {
        for (u32 i = 0; i < D_5a8dfa0->nodes[node->id].levelCount; ++i) {
            Ngs2Handle00ecc780 *handle;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->nodes[node->id].rack, 0, &handle);
            sndxVoiceLevel(handle, i, D_5a8dfa0->nodes[node->id].levels[i]);
        }
    }
}

void FUN_00ed13a0(float unknown0);

/* derived name: the voices of one kind of a group started: event 1 to voice
 * 0 of each one's rack; for kind 1 voice 0 of the runtime's rack at +0x68
 * is then named to voice 0 of the one at +0x70 (the block of id 5), and
 * FUN_00ed13a0 runs with 0 */
// NONMATCHING: 309 bytes for 315, 44/80, three compiles; the code up to the frame's slots is the
// base's. Two places. (1) The slots: the base has the block at rbp-0x48 for both calls of
// sceNgs2VoiceControl, then the handles at -0x50, -0x58 and, for the loop's, -0x60; the build
// (the form here) puts the loop's handle first and the block last (-0x38, -0x40, -0x48, -0x60).
// Measured: slots are given in the order of declaration, the first highest; with all four at the
// function's top (block, two handles, the loop's handle) the order is the base's but the block
// no longer shares the slot of sndxVoiceEvent's own (0x58 frame). (2) The block's stores: the base
// keeps `mov dword [rbp-0x44], 5; mov dword [rbp-0x40], 0` apart (the build merges them into one
// qword store of 5) and stores +0x10 before +0xc. A float at +0x8 was compiled and merges all
// the same. Lead, not compiled: one block variable of the function for both calls (a union of
// the parameter blocks, or one 24-byte block), declared first, with no inline helper in the
// loop: it gives (1) whole and changes the chain of stores (2) is decided on
void FUN_00ed1740(Group00ed1740 *group, u32 kind) /* derived name */
{
    Ngs2Handle00ecc780 *handle;
    if (kind > 1)
        return;
    const u32 first = group->first[kind];
    for (u32 i = 0; i < group->count[kind]; ++i) {
        sceNgs2RackGetVoiceHandle(group->racks[group->voices[first + i].rack].rack, 0, &handle);
        sndxVoiceEvent(handle, 1);
    }
    if (kind == 1) {
        Ngs2Handle00ecc780 *rack70 = D_5a8dfa0->rack70;
        Ngs2Handle00ecc780 *rack68 = D_5a8dfa0->rack68;
        Ngs2Handle00ecc780 *target;
        Ngs2Handle00ecc780 *source;
        sceNgs2RackGetVoiceHandle(rack70, 0, &target);
        sceNgs2RackGetVoiceHandle(rack68, 0, &source);
        Ngs2PatchParam00ed1740 parameter;
        parameter.header.size = sizeof(parameter);
        parameter.header.next = 0;
        parameter.header.id = 5;
        parameter.unknown8 = 0;
        parameter.voice = source;
        parameter.unknownc = 0;
        sceNgs2VoiceControl(target, &parameter.header);
    }
    FUN_00ed13a0(0.0f);
}

/* derived name: a voice's port patched to `target` (the block of id 5) */
static inline void sndxVoicePatch(Ngs2Handle00ecc780 *voice, u32 port,
                                  Ngs2Handle00ecc780 *target) /* derived name */
{
    Ngs2PatchParam00ed1740 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 5;
    parameter.unknown8 = port;
    parameter.voice = target;
    parameter.unknownc = 0;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived name: voice `place` of a rack */
static inline Ngs2Handle00ecc780 *sndxRackVoice(Ngs2Handle00ecc780 *rack,
                                                u32 place) /* derived name */
{
    Ngs2Handle00ecc780 *voice;
    sceNgs2RackGetVoiceHandle(rack, place, &voice);
    return voice;
}

/* derived name: a voice's port patched to the voice of node `index` and given `level`: node 0
 * is voice 0 of the rack at +0x70 (not when `unknown` is set), a node with a submixer is the
 * submixer's voice, nodes 100 to 103, 110 to 113, 120 and 121 without a voice of their own are
 * voices of the rack at +0x68 (the first group's, the second's, then the two after them) */
// NONMATCHING: 546 bytes for 572, three compiles. The values are the base's (the handle out of a
// call read back from its slot, every other target in a register). Left: the layout: the base
// falls through into the default arm (index 0, a submixer's voice, the node's own) and jumps to the
// table (`jbe`), with the level's spill in each arm, and builds the patch block in each of four
// predecessors (target 0, a node's voice, a call's, the default's) with only +0xc stored in the
// shared tail; the build lays the table out first. An if-chain does not form the switch.
void FUN_00ecd060(Ngs2Handle00ecc780 *voice, u32 port, u32 index, int unknown,
                  float level) /* derived name */
{
    if (index >= kNodes)
        return;
    if (index == 0 && unknown != 0)
        return;
    Ngs2Handle00ecc780 *target;
    bool patch = true;
    switch (index) {
    case 100:
    case 101:
    case 102:
    case 103:
        target = D_5a8dfa0->nodes[index].voice;
        if (!target) {
            const u32 place = index - 99;
            if (place <= D_5a8dfa0->count90)
                target = sndxRackVoice(D_5a8dfa0->rack68, place);
            else
                target = 0;
        }
        break;
    case 110:
    case 111:
    case 112:
    case 113:
        target = D_5a8dfa0->nodes[index].voice;
        if (!target) {
            const u32 place = index - 109;
            if (place <= D_5a8dfa0->count94)
                target = sndxRackVoice(D_5a8dfa0->rack68, place + D_5a8dfa0->count90);
            else
                target = 0;
        }
        break;
    case 120:
        target = D_5a8dfa0->nodes[index].voice;
        if (!target)
            target = sndxRackVoice(D_5a8dfa0->rack68, D_5a8dfa0->count90 + D_5a8dfa0->count94 + 1);
        break;
    case 121:
        target = D_5a8dfa0->nodes[index].voice;
        if (!target)
            target = sndxRackVoice(D_5a8dfa0->rack68, D_5a8dfa0->count90 + D_5a8dfa0->count94 + 2);
        break;
    default:
        if (index == 0) {
            target = D_5a8dfa0->rack70;
        } else if (Mixer00ec8e90 *mixer = D_5a8dfa0->nodes[index].mixer) {
            Ngs2Handle00ecc780 *handle;
            if (sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, mixer->index, &handle) < 0)
                patch = false;
            target = handle;
        } else {
            target = D_5a8dfa0->nodes[index].voice;
        }
        break;
    }
    if (patch)
        sndxVoicePatch(voice, port, target);
    sndxVoiceLevel(voice, port, level);
}
