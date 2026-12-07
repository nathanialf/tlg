/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: a voice of the runtime, as far as the patch reads it: -1 at
 * +0xa0 while it is free (leaf_00ec8cf0.cpp) */
struct SndxVoice00f0b5d0 { /* derived name */
    u8 unknown0[0xa0];
    s32 unknowna0; /* +0xa0 */
};

/* derived names: one of the runtime's 0xa8-byte records at +0x40: the part
 * it plays, its voice's index in the voice rack, set while it is in use,
 * and the level its places are patched with */
struct Record00ed1140 {     /* derived name */
    SndxPart00f0b5d0 *part; /* +0x0 */
    u16 voice;              /* +0x8 */
    u8 unknowna[0x12];
    u32 active; /* +0x1c */
    u8 unknown20[0x50];
    f32 level; /* +0x70 */
    u8 unknown74[0x34];
};

struct Runtime00ed1140 { /* derived name */
    u8 unknown0[0x40];
    Record00ed1140 *records; /* +0x40 */
    u32 count;               /* +0x48 */
    u8 unknown4c[0x2c];
    Ngs2Handle00ecc780 *voiceRack; /* +0x78 */
};

extern Runtime00ed1140 *D_5a8dfa0; /* derived name */

void FUN_00ecd060(Ngs2Handle00ecc780 *voice, u32 port, u32 index, float level,
                  int unknown); /* derived name */

static const u32 kPlaces = 8;          /* derived name */
static const u32 kPlaceParameter = 75; /* derived name: the place's node, parameters 75 to 82 */
static const u32 kLevelParameter = 83; /* derived name: the place's level, parameters 83 to 90 */

/* derived name: every record in use with a sound has its voice's eight
 * places patched again from the sound's parameters: the node's index and
 * the level times the record's own */
void FUN_00ed1140() /* derived name */
{
    for (u32 i = 0; i < D_5a8dfa0->count; ++i) {
        Record00ed1140 *record = &D_5a8dfa0->records[i];
        if (!record->active)
            continue;
        SndxPart00f0b5d0 *part = record->part;
        if (!part || !part->unknown130)
            continue;
        int taken = 0;
        if (part->others[0])
            taken = part->others[0]->unknowna0 != -1;
        Parameters00edb7d0 parameters;
        FUN_00edca40(part->unknown130, &parameters);
        for (u32 place = 0; place < kPlaces; ++place) {
            const int index = static_cast<int>(parameters.value(kPlaceParameter + place));
            const f32 level = parameters.value(kLevelParameter + place) * record->level;
            Ngs2Handle00ecc780 *voice;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, record->voice, &voice);
            FUN_00ecd060(voice, place, index, level, taken);
        }
    }
}
