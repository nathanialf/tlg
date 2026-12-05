/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1520.h"
#include "tlg_game_object0140c8d0.h"
#include "tlg_sce_kernel.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in; while the int at +0x220 is set it waits, yielding,
 * for the count at 0x5823544 to be zero, then clears the int; it empties the
 * reference at +0x238; then the members are released, last first, and the
 * base's destructor FUN_00c1b7f0 runs as a tail call. FUN_010dbbb0, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016c1520::~Object016c1520()
{
    if (registry)
        registry->remove(this);
    if (active220 != 0) {
        while (!__sync_bool_compare_and_swap(&D_5823544, 0, 0))
            scePthreadYield();
        active220 = 0;
    }
    held.clear();
}
