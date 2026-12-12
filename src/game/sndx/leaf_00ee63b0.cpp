/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_part.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

struct Object00ee63b0 { /* derived name */
    u8 unknown0[0x400];
    SndxPart00f0b5d0 part; /* +0x400 */
};

/* derived name: stops the object's part when it has a state; in state 1 its
 * voice is first taken off the runtime's list it is on; 0 */
int FUN_00ee63b0(Object00ee63b0 *self) /* derived name */
{
    SndxPart00f0b5d0 *part = &self->part;
    if (part->state) {
        switch (part->state) {
        case 1:
            if (SndxVoice00f0b5d0 *voice = part->voices[0]) {
                if (voice->slot) {
                    SndxVoice00f0b5d0 **link = &D_5a8dfa0->nodes[voice->slot].voices;
                    while (SndxVoice00f0b5d0 *entry = *link) {
                        SndxVoice00f0b5d0 **next = &entry->next;
                        if (entry == voice) {
                            *link = *next;
                            *next = 0;
                            voice->slot = 0;
                            break;
                        }
                        link = next;
                    }
                }
            }
            break;
        }
        FUN_00f0b5d0(part, 0);
    }
    return 0;
}
