/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_part.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_types.h"

/* derived names: what a voice's +0x10 points to: a function at +0x20 called
 * with the voice and the mode of a stop */
struct VoiceOps00f0b830 { /* derived name */
    u8 unknown0[0x20];
    void (*unknown20)(SndxVoice00f0b5d0 *voice, int unknown1); /* +0x20 */
};

/* derived names: a voice of the runtime, as the stop reads and clears it */
struct SndxVoice00f0b5d0 {   /* derived name */
    SndxPart00f0b5d0 *owner; /* +0x0: the part that has it */
    u8 unknown8[0x8];
    const VoiceOps00f0b830 *ops; /* +0x10 */
    u8 unknown18[0x4];
    u32 flags;    /* +0x1c: bit 1 has its function at +0x20 of the ops called */
    u8 unknown20; /* +0x20 */
};

/* derived names: the 0x190 bytes FUN_00edca40 fills: bit 11 + i of the
 * flags at +0x8 set when place i has its node's index in the bytes at +0x124 */
struct Settings00edca40 { /* derived name */
    u8 unknown0[0x8];
    u32 flags; /* +0x8 */
    u8 unknownc[0x118];
    s8 places[8]; /* +0x124 */
    u8 unknown12c[0x64];
};

void FUN_00edca40(Sound00edca40 *sound, Settings00edca40 *settings); /* derived name */

static const u32 kPartPlaces = 8;    /* derived name */
static const u32 kPlaceFlag = 0x800; /* derived name */
static const int kStopKeepsTime = 1; /* derived name */

/* derived name: each voice given the stop's mode when its flag's bit 1 is
 * set, then let go of */
static inline void releaseVoices(SndxVoice00f0b5d0 *const *voices, u32 count,
                                 int mode) /* derived name */
{
    for (u32 i = 0; i < count; ++i) {
        SndxVoice00f0b5d0 *voice = voices[i];
        if (voice->flags & 2)
            voice->ops->unknown20(voice, mode);
        voice->unknown20 = 0;
        voice->flags = 0;
        voice->owner = 0;
    }
}

/* derived name: a part stopped: in mode 1 the runtime's +0x17c0 kept; with
 * others, each of the eight places gives its node back (the index from the
 * sound of the first other's part, 0 for place 0 and -1 for another
 * place it does not set); every voice let go
 * of, both counts 0, the mode kept */
// NONMATCHING: 627 bytes for 608 (2 compiles): frame, the mode-1 copy, the settings call and both voice
// loops are the base's. The eight place reads: the base branches on each flag (`test byte [rbp-0x1b7], 8;
// je; movsx edx, byte [rbp-0x9c]`, the default in edx or r15d before the test), the build speculates each
// read into a select (`and eax, 0x800; movsx ecx; cmp eax, 1; sbb edx, edx; or edx, ecx`), and the mode
// and the part take r15/r12 for the base's r12/r13. Next: what keeps the arm from SimplifyCFG's
// FoldTwoEntryPHINode (load and sext at cost 2, PHINodeFoldingThreshold 2): an arm costing more, or a
// read that is not dereferenceable (the place values reached through a pointer rather than the local)
void FUN_00f0b5d0(SndxPart00f0b5d0 *part, int mode) /* derived name */
{
    if (mode == kStopKeepsTime)
        part->stopped = D_5a8e170->unknown17c0;
    if (part->pending) {
        Settings00edca40 settings;
        FUN_00edca40(part->others[0]->owner->unknown130, &settings);
        for (u32 place = 0; place < kPartPlaces; ++place) {
            int index = place == 0 ? 0 : -1;
            if (settings.flags & (kPlaceFlag << place))
                index = settings.places[place];
            FUN_00ecc880(part, place, index);
        }
    }
    releaseVoices(part->voices, part->state, mode);
    releaseVoices(part->others, part->pending, mode);
    part->pending = 0;
    part->state = 0;
    part->mode = mode;
}
