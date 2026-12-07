/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jscontext.h"
#include "tlg_game_object01499f30.h"

/* slot 4 of the vtables at 0x16c3b40 and 0x16c3b90 (+0x30 from each), a
 * tail call; any other kind does nothing. */
void Object01499f30::End(JsContext *context)
{
    switch (desc.Query) {
    case 2:
        context->writeEvent(block);
        break;
    case 1:
    case 5:
        context->EndOcclusion(block);
        break;
    }
}
