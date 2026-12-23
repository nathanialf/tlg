/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb3c90.h"
#include "tlg_game_parameter00f0e220.h"
#include "tlg_libc.h"
#include "tlg_sndx.h"
#include "tlg_types.h"

/* FUN_00ebe2a0, slot 24 (vtable 0x16be9a8, its pointer at 0x16bea78) */
/* derived names: the variable `name` set to `value` for every sound of the
 * list: the first parameter of the sound's handle named `name` (kind 1) has
 * its global variable set; "DopplerValue" is also kept at +0x2e8 */
void Object00eb3c90::FUN_00ebe2a0(const char *name, float value)
{
    for (Object016be370 *object = static_cast<Object016be370 *>(list88.shared); object;
         object = static_cast<Object016be370 *>(object->next)) {
        Sound013b9d70 *sound = object->sound;
        if (!sound)
            continue;
        const int count = FUN_00efce70(sound->handle, 1, 0, nullptr, 0);
        for (int i = 0; i < count; ++i) {
            Parameter00f0e220 parameter;
            FUN_00efce70(sound->handle, 1, i, &parameter, 1);
            if (strcmp(parameter.name, name) == 0) {
                sceSndxSetGlobalVariableByIdF(parameter.value, value);
                break;
            }
        }
    }
    if (strcmp(name, "DopplerValue") == 0)
        doppler2e8 = value;
}
