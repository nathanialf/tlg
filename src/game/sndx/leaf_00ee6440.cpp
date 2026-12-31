/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_placement.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_start.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

/* derived names: a player that mixes other sounds, 0x548 bytes (FUN_00ee6220 makes
 * their table; FUN_00ee63b0 stops one). The bytes at 0x3f0 to 0x3fb are what its
 * voice is started with */
struct Submixer00ee6440 { /* derived name */
    Player00edd500 player;
    u8 starting; /* +0x3f0: its voice is still to be started */
    u8 waveform; /* +0x3f1 */
    u8 bus;      /* +0x3f2 */
    u8 channels; /* +0x3f3 */
    u8 unknown3f4[0x4];
    s8 unknown3f8;
    u8 unknown3f9;
    u8 unknown3fa;
    u8 unknown3fb;
    SndxPart00f0b5d0 part; /* +0x400 */
};

/* derived names: the block of id 0x20000005, 16 bytes (0xee65a0 to 0xee65c3) */
struct Ngs2Param00ee6440 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 unknown8;
    u32 unknownc;
};

/* derived names: what the nodes 7 to 14, 17 to 24 are set with (0xee6b50 to
 * 0xee6cc2, 0xee6dbd to 0xee6e12), and the sixteen values gathered at 0xee6e42 */
struct Filter00ee6440 { /* derived name */
    s32 kind;
    s32 unknown4;
    f32 unknown8;
    f32 unknownc;
    f32 unknown10;
};

struct Send00ee6440 { /* derived name */
    s32 target;
    f32 level;
};

struct Values00ee6440 { /* derived name */
    u32 set;
    u32 changed;
    f32 values[16];
};

extern const PlacementWords00ed4be0 D_57adae0[];

/* derived name: node `node` of a part's voice set from `settings` (a jump table over
 * node - 1, 26 of them, at 0xec907b) */
int FUN_00ec9010(SndxPart00f0b5d0 *part, u32 node, const void *settings); /* derived name */
int FUN_00ec8e90(SndxPart00f0b5d0 *submixer, u32 type);                   /* derived name */
int FUN_00edc860(Player00edd500 *player);                                 /* derived name */
void FUN_00ee70b0(Placement00ef9110 *placement, const Parameters00edb7d0 *parameters,
                  u32 id); /* derived name */

/* NONMATCHING: unit alone, not linked: 4823 bytes against 3177, 922 instructions against
 * 608 (nops apart), 425 of them the base's. */
/* derived name: a submixer's step: its voice started when that is due, its parameters
 * worked out and given to the voice's nodes where their groups say so (`apply`), its
 * peak taken; ended once it is told to and has no children; 0 */
int FUN_00ee6440(Submixer00ee6440 *self, bool apply) /* derived name */
{
    SndxInstance05a8e008 *owner;
    SndxVoice00f0b5d0 *voice;
    u32 groups;
    u32 changed;
    u8 events;
    u32 bits;
    u32 type;
    u32 i;
    f32 level;
    f32 peak;
    if (!(self->player.parameters.unknown28 & 0x40)) {
        if (self->starting) {
            Start00ec8cf0 start;
            u32 bus = self->bus;
            start.unknown0 = self->player.unknownb3;
            start.waveform = self->waveform;
            start.ids = &bus;
            start.count = 1;
            start.channels = self->channels;
            memset(&start.levels, 0, sizeof(start.levels));
            start.source = self->player.owner;
            start.unknown18 = self->unknown3f8;
            start.levels.unknown0 = self->unknown3f9;
            start.levels.unknown4 = self->unknown3fa;
            start.levels.unknown8 = self->unknown3fb;
            if (FUN_00ec8cf0(&self->part, &start) < 0) {
                FUN_00edc860(&self->player);
                return 0;
            }
            if (!self->waveform) {
                if (self->player.owner->flags & 8 && self->part.state) {
                    Ngs2Handle00ecc780 *handle;
                    Ngs2Param00ee6440 parameter;
                    voice = self->part.voices[0];
                    sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &handle);
                    parameter.header.size = sizeof(parameter);
                    parameter.header.next = 0;
                    parameter.header.id = 0x20000005;
                    parameter.unknown8 = 1;
                    sceNgs2VoiceControl(handle, &parameter.header);
                }
                if (self->part.state) {
                    Ngs2Handle00ecc780 *mixer;
                    voice = self->part.voices[0];
                    sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &mixer);
                }
                if (self->part.state) {
                    Ngs2Handle00ecc780 *handle;
                    voice = self->part.voices[0];
                    sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &handle);
                    sndxVoicePatch(handle, 0, D_5a8dfa0->rack70);
                }
                self->player.parameters.dirtyGroups = 0xffffffff;
            }
            self->starting = 0;
        }
        if (apply) {
            Parameters00edb7d0 parameters;
            owner = self->player.owner;
            FUN_00edca40(&self->player, &parameters);
            groups = parameters.dirtyGroups;
            changed = parameters.changedGroups;
            if (groups & 0x321) {
                Placement00ef9110 placement;
                level = parameters.value(1) * parameters.value(4) * parameters.value(24) *
                        parameters.value(3);
                placement.unknown0 = parameters.value(0);
                placement.unknown4 = level * parameters.value(5);
                placement.unknown8 = level * parameters.value(6);
                placement.unknownc = parameters.value(7);
                placement.unknown10 = owner->unknownF2 & 2 ? owner->unknown488 : 0;
                for (i = 0; i < 5; ++i)
                    placement.unknown18[i] = 0;
                placement.direction = parameters.value(10) + parameters.value(25);
                placement.level = parameters.value(11);
                placement.unknown2c = parameters.value(8);
                placement.unknown30 = parameters.value(9);
                placement.unknown3c = parameters.value(12);
                placement.unknown40 = parameters.value(13);
                placement.elevation = parameters.value(14);
                placement.unknown48 = parameters.value(15);
                placement.unknown4c = parameters.value(34);
                placement.unknown50 = parameters.value(27);
                if (groups & 0x100)
                    FUN_00ee70b0(&placement, &parameters, 28);
                if (groups & 0x200)
                    FUN_00ee70b0(&placement, &parameters, 31);
                placement.unknown58 =
                    owner->unknownF2 & 1 ? &owner->unknown498 : &D_57adae0[self->channels];
                FUN_00ec9010(&self->part, 1, &placement);
            }
            if (groups & 0x10) {
                f32 scale;
                level = parameters.value(22);
                scale = parameters.value(23);
                if (self->part.state) {
                    Ngs2Handle00ecc780 *handle;
                    voice = self->part.voices[0];
                    sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &handle);
                    voice->level = level * scale;
                }
            }
            if (groups & 0xff0000 && changed & 0xff0000) {
                for (i = 0; i < 8; ++i) {
                    if (changed & 1u << (16 + i)) {
                        Filter00ee6440 filter;
                        filter.kind = parameters.value(35 + i);
                        filter.unknown4 = parameters.value(43 + i);
                        filter.unknown8 = parameters.value(51 + i);
                        filter.unknownc = parameters.value(59 + i);
                        filter.unknown10 = parameters.value(67 + i);
                        FUN_00ec9010(&self->part, 7 + i, &filter);
                    }
                }
            }
            if (groups & 0xff000000 && changed & 0xff000000) {
                for (i = 0; i < 8; ++i) {
                    if (changed & 1u << (24 + i)) {
                        Send00ee6440 send;
                        send.target = parameters.value(75 + i);
                        send.level = parameters.value(83 + i);
                        FUN_00ec9010(&self->part, 17 + i, &send);
                    }
                }
            }
            if (groups & changed & 0x400) {
                Values00ee6440 values;
                u64 id;
                values.set = 0;
                values.changed = 0;
                for (id = 91; id < 107; ++id) {
                    values.values[id - 91] = parameterOf(&parameters, id);
                    if (parameters.isSet(id))
                        values.set |= 1ul << (id - 91);
                    if (parameters.isChanged(id))
                        values.changed |= 1ul << (id - 91);
                }
                if (self->part.state) {
                    Ngs2Handle00ecc780 *handle;
                    voice = self->part.voices[0];
                    sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &handle);
                }
            }
            events = self->player.parameters.unknown28 & ~self->player.parameters.unknown29;
            for (type = 0, bits = events; bits; ++type, bits >>= 1) {
                if (bits & 1)
                    FUN_00ec8e90(&self->part, type);
            }
        }
        if (self->player.owner->flags & 8) {
            peak = 0.0f;
            for (i = 0; i < self->part.state; ++i) {
                voice = self->part.voices[i];
                if (voice)
                    peak = voice->peak > peak ? voice->peak : peak;
            }
            for (i = 0; i < self->part.pending; ++i) {
                voice = self->part.others[i];
                if (voice)
                    peak = voice->peak > peak ? voice->peak : peak;
            }
            self->player.owner->unknown4cc =
                peak > self->player.owner->unknown4cc ? peak : self->player.owner->unknown4cc;
            self->player.unknown2d4 = peak;
        }
    }
    if (self->player.parameters.unknown28 & 0x40 && !self->player.children.prev->player)
        FUN_00edc860(&self->player);
    return 0;
}
