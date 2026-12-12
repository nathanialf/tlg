/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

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
    for (u32 i = 0; i < D_5a8dfa0->channelVoices; ++i) {
        SndxChannel05a8dfa0 *record = &D_5a8dfa0->channels[i];
        if (!record->flags)
            continue;
        SndxPart00f0b5d0 *part = record->owner;
        if (!part || !part->unknown130)
            continue;
        int taken = 0;
        if (part->others[0])
            taken = part->others[0]->object != 0xffffffff;
        Parameters00edb7d0 parameters;
        FUN_00edca40(part->unknown130, &parameters);
        for (u32 place = 0; place < kPlaces; ++place) {
            const int index = static_cast<int>(parameters.value(kPlaceParameter + place));
            const f32 level = parameters.value(kLevelParameter + place) * record->level;
            Ngs2Handle00ecc780 *voice;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->voiceRack, record->index, &voice);
            FUN_00ecd060(voice, place, index, level, taken);
        }
    }
}
