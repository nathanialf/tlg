/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016a96d0.h"

/* derived names: with the calling thread's heap replaced by the object's
 * for the call (as slots 13 and 19), the base class's slot 20. */
void Object016a96d0::slot20(float step)
{
    ThreadHeapScope05943280 scope(heap.get());
    Object016b2930::slot20(step);
}
