/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jscontext.h"
#include "tlg_game_object01499f30.h"

/* slot 6 of the vtable at 0x16c3b40 (its pointer at 0x16c3b80), a tail call
 * (slot 7 calls the context's slot 32). The class's key function, so this
 * file emits Object016c3b40's vtable. */
void Object016c3b40::slot6(JsContext *context, bool flag)
{
    if (unknown48 == 5) {
        context->slot31(flag, block);
    }
}
