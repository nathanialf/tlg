/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

/* derived names: an event sent to a voice of the runtime's submixer rack
 * (D_5a8dfa0's +0x80) by its index: sceNgs2RackGetVoiceHandle, then
 * sceNgs2VoiceControl with one parameter of 12 bytes, id 6, carrying 1 for
 * mode 2 and 3 otherwise (the two functions' NIDs verified). */
void FUN_00ecc780(const SndxVoice00f0b5d0 *voice, int mode) /* derived name */
{
    Ngs2EventParam00ecc780 parameter;
    Ngs2Handle00ecc780 *handle;
    sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, voice->index, &handle);
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 6;
    parameter.event = mode == 2 ? 1 : 3;
    sceNgs2VoiceControl(handle, &parameter.header);
}
