/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sound00e7d320.h"

/* derived names: the sound of an id stopped: its reference emptied, what it
 * plays through told and let go, then the sound taken out. An id below zero
 * names none. Called by the script's "SoundStop" (0xe7ceba). */
void FUN_00d63370(Sound00e7d320 *sound, int id)
{
    if (id < 0)
        return;
    for (unsigned i = 0; i < sound->sounds.size(); ++i) {
        SoundEntry00d62fe0 &entry = sound->sounds.at(i);
        if (entry.id == id) {
            entry.resource.clear();
            if (entry.handle) {
                entry.handle->stopped = 1;
                entry.handle = 0;
            }
            sound->sounds.takeOut(i);
            return;
        }
    }
}
