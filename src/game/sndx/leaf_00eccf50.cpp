/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sce_audio3d.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_busnode00eccf50.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_racks00ebf6b0.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_voice.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_decibels.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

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

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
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

static const u32 kOwnerPlaces = 8; /* derived name */
static const u32 kNodes = 128;     /* derived name */

/* derived name: the owner's place gives its node back: one user less of the
 * node (a count gone negative reported and set back to 0), one reference
 * less on every node below it, the place free */
void FUN_00ecc880(SndxPart00f0b5d0 *owner, u32 place, u32 index) /* derived name */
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

size_t FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */

static const u32 kTraceVoice = 0x40000; /* derived name */

/* derived name: the trace of the runtime: the line printed when the log mask
 * holds one of `mask`'s bits; only the mask and the format are read (the
 * callers leave rdi, rdx, rcx and r8 unset) */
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

/* derived name: a voice freed: the event of `mode` sent to it (1 for mode 2,
 * 3 otherwise), its 3D audio object given back (line 1336), the trace */
void FUN_00ecc640(SndxVoice00f0b5d0 *voice, int mode) /* derived name */
{
    Ngs2Handle00ecc780 *handle;
    sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, voice->index, &handle);
    if (mode == 2)
        sndxVoiceEvent(handle, 1);
    else
        sndxVoiceEvent(handle, 3);
    if (D_5a8df98 && voice->object != 0xffffffff) {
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
struct Submixer00ec8e90 {     /* derived name */
    SndxVoice00f0b5d0 *mixer; /* +0x0 */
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
        SndxVoice00f0b5d0 *mixer = submixer->mixer;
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
void FUN_00ecc5d0(SndxVoice00f0b5d0 *voice, int decoder) /* derived name */
{
    if ((D_179efa0 & kTraceVoice) || D_5a8e0ec != 0) {
        FUN_00ef9ab0(0, kTraceVoice, 0, 0, 0, D_15c26e7,
                     voice->owner->source ? voice->owner->source->id : -7, voice->owner->unknown130,
                     voice->index, decoder);
    }
}

/* derived name: the voices of the runtime's group that belong to node `id`
 * (voice 0 of each one's rack) sent event 0, once: only for a node marked
 * at +0x19, and the node is marked at +0x18 when one was */
static inline void sndxNodeStartVoices(u32 id) /* derived name */
{
    if (id && D_5a8dfa0->nodes[id].unknown19 && !(id < kNodes && D_5a8dfa0->nodes[id].unknown18)) {
        if (Racks00ebf6b0 *group = D_5a8dfa0->group) {
            if (id < kNodes) {
                int sent = 0;
                for (u32 i = 0; i < group->entryCounts[0]; ++i) {
                    if (group->entries[i].node == id) {
                        Ngs2Handle00ecc780 *handle;
                        sceNgs2RackGetVoiceHandle(group->racks[group->entries[i].rack].handle, 0,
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
 * FUN_00ed13a0 runs with 0 (the handles declared at the top, as C of the
 * runtime's sources: the base's slots, -0x50, -0x58, -0x60, follow that order) */
void FUN_00ed1740(Racks00ebf6b0 *group, u32 kind) /* derived name */
{
    Ngs2Handle00ecc780 *target;
    Ngs2Handle00ecc780 *source;
    Ngs2Handle00ecc780 *handle;
    if (kind > 1)
        return;
    const u32 first = group->firstEntries[kind];
    for (u32 i = 0; i < group->entryCounts[kind]; ++i) {
        sceNgs2RackGetVoiceHandle(group->racks[group->entries[first + i].rack].handle, 0, &handle);
        sndxVoiceEvent(handle, 1);
    }
    if (kind == 1) {
        Ngs2Handle00ecc780 *rack68 = D_5a8dfa0->rack68;
        sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack70, 0, &target);
        sceNgs2RackGetVoiceHandle(rack68, 0, &source);
        sndxVoicePatch(target, 0, source);
    }
    FUN_00ed13a0(0.0f);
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
void FUN_00ecd060(Ngs2Handle00ecc780 *voice, u32 port, u32 index, float level,
                  int unknown) /* derived name */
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
        } else if (SndxVoice00f0b5d0 *mixer = D_5a8dfa0->nodes[index].voices) {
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

extern const char D_14ccdc0[2];  /* "=" */
extern const char D_15251ec[];   /* "" */
extern const char D_15c2248[5];  /* "; \t\n" */
extern const char D_15c224d[12]; /* "outputLevel" */
extern const char D_15c2259[16]; /* "isLimiterEnable" */

const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);
void FUN_00ed1140();                                         /* derived name */
void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name */

/* derived names: the parameter blocks 0x30000004 (the output's two levels) and 0x30000003 (its
 * limiter) of the runtime's last rack */
struct Ngs2OutputParam00ec18b0 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    f32 levels[2]; /* +0x8 */
};

struct Ngs2LimiterParam00ec18b0 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    int enable;   /* +0x8 */
    f32 unknownc; /* +0xc: 1.0 */
};

/* derived name: a port of voice 0 of one rack patched to voice 0 of another, whose handle is read
 * first; in line at 0xec2286, 0xec2443, 0xec250e, 0xec2d1e and 0xec2e37 */
static inline void patchRacks(Ngs2Handle00ecc780 *rack, u32 port,
                              Ngs2Handle00ecc780 *source) /* derived name */
{
    Ngs2Handle00ecc780 *voice;
    Ngs2Handle00ecc780 *sourceVoice;
    sceNgs2RackGetVoiceHandle(rack, 0, &voice);
    sceNgs2RackGetVoiceHandle(source, 0, &sourceVoice);
    sndxVoicePatch(voice, port, sourceVoice);
}

/* derived name: a port of voice 0 of one rack patched to voice 0 of another and given a level,
 * the product of two formed behind the voice's call (0xec2db5, 0xec2ebe); in line at 0xec2d1e and
 * 0xec2e37 */
static inline void patchRacksAtLevel(Ngs2Handle00ecc780 *rack, u32 port, Ngs2Handle00ecc780 *source,
                                     f32 scale, f32 level) /* derived name */
{
    Ngs2Handle00ecc780 *voice;
    patchRacks(rack, port, source);
    sceNgs2RackGetVoiceHandle(rack, 0, &voice);
    sndxVoiceLevel(voice, port, scale * level);
}

/* derived name: the entries of one kind started: event 0 to voice 0 of each one's rack, its node
 * marked at +0x18; for kind 0 the nodes' users taken off; then a marked node that nobody uses has
 * event 1 sent to its racks' voices and its mark taken off; in line at 0xec3052 to 0xec3260 */
static void startRacks(Racks00ebf6b0 *racks, u32 kind) /* derived name */
{
    Ngs2Handle00ecc780 *handle;
    Ngs2Handle00ecc780 *voice;
    Node00eccf50 *nodes;
    u32 firstEntry;
    u32 i;
    u32 k;
    if (kind > 1)
        return;
    firstEntry = racks->firstEntries[kind];
    for (i = 0; i < racks->entryCounts[kind]; ++i) {
        sceNgs2RackGetVoiceHandle(racks->racks[racks->entries[firstEntry + i].rack].handle, 0,
                                  &handle);
        sndxVoiceEvent(handle, 0);
        D_5a8dfa0->nodes[racks->entries[firstEntry + i].node].unknown18 = 1;
    }
    if (kind == 0) {
        nodes = D_5a8dfa0->nodes;
        for (i = 0; i < kNodes; ++i) {
            const s32 users = nodes[i].users;
            /* the first call stands ahead of the loop (0xec3123), the count tested against 1
             * behind it (0xec3128): one loop for all the users gives neither */
            if (users) {
                FUN_00eccf50(&nodes[i], 0);
                for (s32 n = 1; n != users; ++n)
                    FUN_00eccf50(&nodes[i], 0);
            }
        }
    }
    for (i = 1; i < kNodes; ++i) {
        Node00eccf50 *node = &D_5a8dfa0->nodes[i];
        if (node->voice && node->unknown19 && node->unknown18 && node->users <= 0 &&
            node->references <= 0) {
            int sent = 0;
            for (k = 0; k < racks->entryCounts[0]; ++k) {
                if (racks->entries[k].node == i) {
                    sceNgs2RackGetVoiceHandle(racks->racks[racks->entries[k].rack].handle, 0,
                                              &voice);
                    sndxVoiceEvent(voice, 1);
                    ++sent;
                }
            }
            if (sent)
                D_5a8dfa0->nodes[i].unknown18 = 0;
        }
    }
    FUN_00ed13a0(0.0f);
}

/* derived name: the runtime's racks set by a patch: the output's settings or the nodes set by the
 * patch's scope, the racks given their settings, levels and connections, the group's entries written
 * and its racks started; -7 for no patch or a scope other than 0 and 1; in line in FUN_00ec18b0 */
int sndxApplyPatch(Racks00ebf6b0 *racks, const Patch00efba20 *patch) /* derived name */
{
    u32 kind;
    u32 firstEntry;
    u32 i;
    if (!patch || patch->scope > 1)
        return -7;
    if (patch->scope == 1) {
        const char *settings = patch->settings;
        if (settings && *settings) {
            Ngs2Handle00ecc780 *output;
            char setting[0x40];
            char name[0x20];
            char value[0x20];
            const char *rest;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack68, 0, &output);
            for (rest = FUN_00ed2db0(settings, setting, sizeof(setting), D_15c2248, 0);
                 *rest || setting[0];
                 rest = FUN_00ed2db0(rest, setting, sizeof(setting), D_15c2248, 0)) {
                FUN_00ed2db0(FUN_00ed2db0(setting, name, sizeof(name), D_14ccdc0, 0), value,
                             sizeof(value), D_15251ec, 0);
                if (sameString(name, D_15c224d)) {
                    const f32 level = sndxParseFloat(value);
                    Ngs2OutputParam00ec18b0 parameter;
                    parameter.header.size = sizeof(parameter);
                    parameter.header.next = 0;
                    parameter.header.id = 0x30000004;
                    parameter.levels[0] = level;
                    parameter.levels[1] = level;
                    sceNgs2VoiceControl(output, &parameter.header);
                }
                if (sameString(name, D_15c2259)) {
                    Ngs2LimiterParam00ec18b0 parameter;
                    const char *p = value;
                    int sign = 1;
                    int number = 0;
                    while (*p == ' ' || *p == '\t')
                        ++p;
                    if (*p == '+') {
                        ++p;
                    } else if (*p == '-') {
                        ++p;
                        sign = -1;
                    }
                    if (*p == '$') {
                        for (++p; *p; ++p) {
                            number <<= 4;
                            if (*p >= '0' && *p <= '9')
                                number += *p - '0';
                            else if (*p >= 'a' && *p <= 'f')
                                number += *p - 'a' + 10;
                            else if (*p >= 'A' && *p <= 'F')
                                number += *p - 'A' + 10;
                            else
                                break;
                        }
                    } else {
                        for (; *p >= '0' && *p <= '9'; ++p)
                            number = number * 10 + *p - '0';
                    }
                    parameter.header.size = sizeof(parameter);
                    parameter.header.next = 0;
                    parameter.header.id = 0x30000003;
                    parameter.enable = sign * number;
                    parameter.unknownc = 1.0f;
                    sceNgs2VoiceControl(output, &parameter.header);
                }
            }
        }
    } else if (patch->scope == 0) {
        for (i = 0; i < kNodes; ++i) {
            D_5a8dfa0->nodes[i].reset();
            D_5a8dfa0->nodes[i].clearLevels();
        }
    }
    if (!racks->entryCounts[1]) {
        Ngs2Handle00ecc780 *target;
        Ngs2Handle00ecc780 *source;
        Ngs2Handle00ecc780 *rack68 = D_5a8dfa0->rack68;
        sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack70, 0, &target);
        sceNgs2RackGetVoiceHandle(rack68, 0, &source);
        sndxVoicePatch(target, 0, source);
    }
    for (i = 0; i < patch->rackCount; ++i) {
        Rack00ebf6b0 *rack = &racks->racks[patch->racks[i].rack];
        u32 k;
        rack->unknown14 = 0;
        for (k = 0; k < rack->valueCount; ++k) {
            rack->values[k].node = 0;
            rack->values[k].level = 0.0f;
        }
        FUN_00ecf7f0(rack, patch->racks[i].settings);
    }
    for (i = 0; i < patch->nodeCount; ++i) {
        int first = 1;
        u32 k;
        for (k = 0; k < patch->rackCount; ++k) {
            const RackEntry00ec0170 *entry = &patch->racks[k];
            Ngs2Handle00ecc780 *handle;
            Ngs2Handle00ecc780 *voice;
            u32 port;
            u32 next;
            if (patch->nodes[i].index != entry->node)
                continue;
            handle = racks->racks[entry->rack].handle;
            sceNgs2RackGetVoiceHandle(handle, 0, &voice);
            for (port = 0; port < 8; ++port)
                sndxVoiceLevel(voice, port, 1.0f);
            if (first) {
                Node00eccf50 *node = &D_5a8dfa0->nodes[patch->nodes[i].index];
                node->voice = handle;
                node->id = entry->node;
                if (patch->scope == 1)
                    patchRacks(D_5a8dfa0->rack70, 0, handle);
            }
            for (next = k + 1; next < patch->rackCount; ++next) {
                const RackEntry00ec0170 *candidate = &patch->racks[next];
                if (patch->nodes[i].index == candidate->node)
                    break;
            }
            if (next < patch->rackCount) {
                const RackEntry00ec0170 *nextEntry = &patch->racks[next];
                const Rack00ebf6b0 *rack = &racks->racks[entry->rack];
                Ngs2Handle00ecc780 *levelVoice;
                f32 level = 1.0f;
                if (rack->unknownc == 1)
                    level = gainOfDecibels(rack->decibelsf0 + rack->decibelsf4);
                sceNgs2RackGetVoiceHandle(handle, 0, &levelVoice);
                sndxVoiceLevel(levelVoice, 0, level);
                patchRacks(handle, 0, racks->racks[nextEntry->rack].handle);
            } else {
                D_5a8dfa0->nodes[patch->nodes[i].index].rack = handle;
                if (patch->scope) {
                    patchRacks(handle, 0, D_5a8dfa0->rack68);
                } else {
                    Node00eccf50 *node;
                    Ngs2Handle00ecc780 *target;
                    Ngs2Handle00ecc780 *source;
                    u32 place;
                    switch (entry->node) {
                    case 100:
                    case 101:
                    case 102:
                    case 103:
                        place = entry->node - 99;
                        if (place <= D_5a8dfa0->count90) {
                            sceNgs2RackGetVoiceHandle(handle, 0, &target);
                            sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack68, place, &source);
                            sndxVoicePatch(target, 0, source);
                            if (entry->valueCount) {
                                const f32 level = gainOfDecibels(entry->values[0].level);
                                sndxVoiceLevel(target, 0, level);
                            }
                        }
                        break;
                    case 110:
                    case 111:
                    case 112:
                    case 113:
                        place = entry->node - 109;
                        if (place <= D_5a8dfa0->count94) {
                            place += D_5a8dfa0->count90;
                            sceNgs2RackGetVoiceHandle(handle, 0, &target);
                            sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack68, place, &source);
                            sndxVoicePatch(target, 0, source);
                            if (entry->valueCount) {
                                const f32 level = gainOfDecibels(entry->values[0].level);
                                sndxVoiceLevel(target, 0, level);
                            }
                        }
                        break;
                    case 120:
                        place = D_5a8dfa0->count90 + D_5a8dfa0->count94 + 1;
                        sceNgs2RackGetVoiceHandle(handle, 0, &target);
                        sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack68, place, &source);
                        sndxVoicePatch(target, 0, source);
                        if (entry->valueCount) {
                            const f32 level = gainOfDecibels(entry->values[0].level);
                            sndxVoiceLevel(target, 0, level);
                        }
                        break;
                    case 121:
                        place = D_5a8dfa0->count90 + D_5a8dfa0->count94 + 2;
                        sceNgs2RackGetVoiceHandle(handle, 0, &target);
                        sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack68, place, &source);
                        sndxVoicePatch(target, 0, source);
                        if (entry->valueCount) {
                            const f32 level = gainOfDecibels(entry->values[0].level);
                            sndxVoiceLevel(target, 0, level);
                        }
                        break;
                    }
                    switch (patch->nodes[i].unknownc) {
                    case 0:
                        D_5a8dfa0->nodes[patch->nodes[i].index].unknown19 = 0;
                        D_5a8dfa0->nodes[patch->nodes[i].index].unknown1a = 0;
                        break;
                    case 1:
                        D_5a8dfa0->nodes[patch->nodes[i].index].unknown19 = 1;
                        D_5a8dfa0->nodes[patch->nodes[i].index].unknown1a = 0;
                        break;
                    case 2:
                        D_5a8dfa0->nodes[patch->nodes[i].index].unknown19 = 1;
                        D_5a8dfa0->nodes[patch->nodes[i].index].unknown1a = 1;
                        break;
                    }
                    node = &D_5a8dfa0->nodes[patch->nodes[i].index];
                    node->unknown1c = patch->unknown50 / 1000.0f;
                    node->unknown20 = patch->unknown54 / 1000.0f;
                    node->unknown24 = 0;
                }
            }
            racks->racks[entry->rack].node = entry->node;
            first = 0;
        }
    }
    for (i = 0; i < patch->rackCount; ++i) {
        const RackEntry00ec0170 *entry = &patch->racks[i];
        Rack00ebf6b0 *rack = &racks->racks[entry->rack];
        u32 k;
        for (k = 0; k < entry->valueCount; ++k) {
            const u32 to = entry->values[k].node;
            const f32 level = gainOfDecibels(entry->values[k].level);
            f32 scale = 1.0f;
            if (rack->unknownc == 1)
                scale = gainOfDecibels(rack->decibelsf0 + rack->decibelsf4);
            if (to) {
                u32 other;
                for (other = 0; other < patch->rackCount; ++other) {
                    if (patch->racks[other].node == to) {
                        patchRacksAtLevel(racks->racks[entry->rack].handle, k,
                                          racks->racks[patch->racks[other].rack].handle, scale,
                                          level);
                        break;
                    }
                }
                D_5a8dfa0->nodes[entry->node].children[k] = &D_5a8dfa0->nodes[to];
            } else if (entry->node <= 99) {
                patchRacksAtLevel(racks->racks[entry->rack].handle, k, D_5a8dfa0->rack70, scale,
                                  level);
            }
            rack->values[k].node = to;
            rack->values[k].level = level;
            D_5a8dfa0->nodes[entry->node].levels[k] = level * scale;
        }
        rack->unknown14 = entry->valueCount;
        D_5a8dfa0->nodes[entry->node].levelCount = entry->valueCount;
    }
    kind = patch->scope;
    firstEntry = 0;
    if (patch->rackCount && kind == 1)
        firstEntry = patch->racks[0].rack;
    for (i = 0; i < patch->rackCount; ++i)
        FUN_00ed1a40(&racks->entries[firstEntry + i], &patch->racks[i], sizeof(RackEntry00ec0170));
    racks->firstEntries[patch->scope] = firstEntry;
    racks->entryCounts[patch->scope] = patch->rackCount;
    FUN_00ed1140();
    startRacks(racks, patch->scope);
    if (patch->scope == 0)
        D_5a8dfa0->group = racks;
    return 0;
}
