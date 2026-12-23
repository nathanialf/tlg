/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b45590.h"

/* derived names: a component put behind every one of a depth not above its
 * own (nothing for a null one); called by FUN_00a092d0 for a component whose
 * depth has changed (0xa0f16a) and for a request to add one (0xa0f2e0) */
// NONMATCHING: 622 bytes of 620, 174 of 180 instructions aligned: the base's
// release of the reference made for the insertion tests the object again
// behind the insertion's raise (0xb457d4: `test r12, r12; je`) and forms the
// count's address again (0xb457e4); here both are known.
void FUN_00b45600(Object00b45590 *list, Object016b6c20 *pusher)
{
    if (!pusher)
        return;
    const unsigned depth = pusher->depth;
    unsigned index = 0;
    while (index < list->pushers.size() && list->pushers.at(index)->depth <= depth)
        ++index;
    list->pushers.insertAt(index, Ref00503fb0<Object016b9108>(pusher));
}
