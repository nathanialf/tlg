/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_soundsource.h"

/* called by FUN_00b51aa0. Never inlined (D106): the base's one call site is a call
 * (0xb51b78, its only reference: no data slot holds the address) and its only caller
 * holds no copy of the body, where this build inlines a local function at its last call */
NOINLINE void FUN_00b4d190(SoundSourceElement *self,
                           const Object016b9108 *object) /* derived name */
{
    if (object)
        self->refEntityName = object->name;
    else
        self->refEntityName.release();
}
