/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sce_audio3d.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_request00ecd8d0.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

extern unsigned int D_179ef90; /* derived name: the port, -1 when closed */

static const u32 kPlaces = 8;            /* derived name */
static const u32 kPlaceParameter = 75;   /* derived name: the place's node, parameters 75 to 82 */
static const u32 kLevelParameter = 83;   /* derived name: the place's level, parameters 83 to 90 */
static const f32 kFullTurn = 6.2831855f; /* derived name */

/* derived names: the attributes of a 3D audio object set here */
enum { kPcm = 1, kPriority = 2, kPosition = 3, kSpread = 4, kGain = 5 };

/* derived name: a callback (its address is taken at 0xec76b9) that hands the
 * samples of a part's first other voice to the voice's 3D audio object: the
 * gain is the voice's own times the levels of the places that go to node 0;
 * returns 0 */
/* NONMATCHING: 643 of 788 bytes, 71 of 167 instructions aligned (the unit
 * alone). From 0xeccb7b on only two registers differ; the base writes the
 * eight places out with each parameter's row of D_1520fb0 folded (0xecc9fe to
 * 0xeccb76), here a loop that reads the table. */
int FUN_00ecc9a0(Request00ecd8d0 *request) /* derived name */
{
    const SndxPart00f0b5d0 *part = static_cast<const SndxPart00f0b5d0 *>(request->unknown8);
    Player00edd500 *sound = part->unknown130;
    if (!sound)
        return 0;
    const SndxVoice00f0b5d0 *voice = part->others[0];
    if (!voice || (request->unknown20 & 0xc))
        return 0;
    Audio3dAttribute attributes[5];
    Parameters00edb7d0 parameters;
    Audio3dPosition position;
    Audio3dPcm pcm;
    FUN_00edca40(sound, &parameters);
    f32 level = 0.0f;
    for (u32 place = 0; place < kPlaces; ++place) {
        if (static_cast<int>(parameters.value(kPlaceParameter + place)) == 0)
            level += parameters.value(kLevelParameter + place);
    }
    const f32 gain = level * voice->unknown6c;
    const f32 spread = voice->unknown84 * kFullTurn;
    const int priority = 0;
    position.x = voice->position[0];
    position.y = voice->position[1];
    position.z = voice->position[2];
    attributes[0].id = kPosition;
    attributes[0].value = &position;
    attributes[0].size = sizeof(position);
    attributes[1].id = kGain;
    attributes[1].value = &gain;
    attributes[1].size = sizeof(gain);
    attributes[2].id = kSpread;
    attributes[2].value = &spread;
    attributes[2].size = sizeof(spread);
    attributes[3].id = kPriority;
    attributes[3].value = &priority;
    attributes[3].size = sizeof(priority);
    pcm.format = 1;
    pcm.samples = *static_cast<void **>(request->unknown0);
    pcm.count = request->sampleCount;
    attributes[4].id = kPcm;
    attributes[4].value = &pcm;
    attributes[4].size = sizeof(pcm);
    sceAudio3dObjectSetAttributes(D_179ef90, voice->object,
                                  sizeof(attributes) / sizeof(attributes[0]), attributes);
    return 0;
}
