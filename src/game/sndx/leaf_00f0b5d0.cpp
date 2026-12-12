/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_part.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

static const u32 kPartPlaces = 8;    /* derived name */
static const u32 kPlaceWord = 2;     /* derived name: parameter 75's word of the marks */
static const u32 kPlaceFlag = 0x800; /* derived name: its bit */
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
        voice->state = 0;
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
// Round 1788C (1 compile): the test as `parameters.isSet(75 + place)` leaves the loop rolled in both
// stages (387 bytes, the arm a branch): the base's branchy copies need a loop the early full unroll
// refuses and the late one (after the last CFGSimplification of stage 1) accepts. Region question
// (round 1792C, no compile): which form shrinks the body between the two unrolls; the lead is
// FUN_00ecd2a0's (sndx_string.cpp): a test out of line at the compile and inlined by the link
// Round 1794C (2 compiles): the defaults 0 and -1 are parameter 75's and 76..82's in D_1520fb0
// (0x1521460 on, kind 0 at +0x124..+0x12b): the read is `(int)parameters.value(75 + place)`, as
// FUN_00ed1140's. value() out of line with the table defined (a mini): unrolled at the compile,
// the link speculates each arm into the select (627 B, the draft's code); value() inline with the
// table in the unit: rolled in both stages (483 B). Lead: the base's arms survive the link's
// CFGSimplification; tools/gen_data_inc.py stops on D_1520fb0's FLT_MAX (float_text, OverflowError)
void FUN_00f0b5d0(SndxPart00f0b5d0 *part, int mode) /* derived name */
{
    if (mode == kStopKeepsTime)
        part->stopped = D_5a8e170->unknown17c0;
    if (part->pending) {
        Parameters00edb7d0 parameters;
        FUN_00edca40(part->others[0]->owner->unknown130, &parameters);
        for (u32 place = 0; place < kPartPlaces; ++place) {
            int index = place == 0 ? 0 : -1;
            if (parameters.dirty[kPlaceWord] & (kPlaceFlag << place))
                index = parameters.places[place];
            FUN_00ecc880(part, place, index);
        }
    }
    releaseVoices(part->voices, part->state, mode);
    releaseVoices(part->others, part->pending, mode);
    part->pending = 0;
    part->state = 0;
    part->mode = mode;
}
