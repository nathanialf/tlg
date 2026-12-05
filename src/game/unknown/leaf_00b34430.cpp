/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object016b5608.h"

/* derived names: calls the variadic FUN_00c831d0 with the object, the format
 * "%s" and the text (al zeroed, no vector arguments), as a tail call, the
 * category and the length unused; slot 3 of the vtable at 0x16b5670 (its
 * pointer at 0x16b5698), the vtable stored by FUN_00b33e00 for the context
 * at +0xf0 of Object016b5608. FUN_00c831d0 formats into a 0x10e0-byte
 * frame. The class's key function, so this unit emits its vtable. */
void Object016b5670::writeLog(int category, const char *text, int length)
{
    FUN_00c831d0(this, "%s", text);
}
