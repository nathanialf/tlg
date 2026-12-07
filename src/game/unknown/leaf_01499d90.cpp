/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object01499f30.h"

/* slot 14 of the device context's vtable (0x16c3a38, its only place in the
 * data): the predicate replaced. A predicate of the kind 5 is let go
 * through slot 32 and set through slot 31 with the value and its block
 * (as Object016c3b40's own slots 7 and 6 do); the calls are virtual, so
 * the method is not the final class's (JsDeviceContextBase). */
void JsDeviceContextBase::setPredication(Object016c3b40 *pPredicate, bool PredicateValue)
{
    if (predicate) {
        if (predicate->getUnknown48() == 5)
            slot32();
        predicate = 0;
    }
    if (pPredicate) {
        if (pPredicate->getUnknown48() == 5)
            slot31(PredicateValue, pPredicate->getBlock());
        predicate = pPredicate;
    }
}
