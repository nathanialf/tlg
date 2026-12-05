/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

/* derived names: the counted reference at +0x80 of each object of the
 * array at +0x298 is emptied by compare-and-swap. The counter is unsigned
 * (`inc r12d; cmp r12d, [r14+0x2a0]; jb`) and the array's index a signed
 * int (`movsxd rax, r12d` at each turn). */
void Object016ae1c0::FUN_00804c70() /* derived name */
{
    for (unsigned i = 0; i < slots298.size(); ++i)
        Slot016ae1c0::of(slots298.at(i).get())->unknown80.clear();
}
