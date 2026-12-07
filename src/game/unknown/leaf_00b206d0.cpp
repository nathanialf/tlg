/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b54b8.h"

/* derived names: CustomWaterModifier's slot 9 (vtable 0x16b54b8, kept by
 * 0x16b0788 and 0x16b0808): 1 while the modifier is active (+0x50), else its
 * slot 10's result, called through the vtable as a tail call */
int Object016b54b8::slot9()
{
    if (!unknown50) {
        return slot10();
    }
    return 1;
}
