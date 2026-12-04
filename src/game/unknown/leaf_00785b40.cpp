/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0078b6d0.h"

/* derived name: each object of the array set back to its constructor's
 * values (at(int): the unsigned counter taken as a signed index, `cdqe`,
 * under the count read again after each), then the array emptied and its
 * block given back (clear()) */
void FUN_00785b40(Object0078b6d0 *self) /* derived name */
{
    for (unsigned i = 0; i < self->elements.size(); ++i)
        self->elements.at(i).get()->reset();
    self->elements.clear();
}
