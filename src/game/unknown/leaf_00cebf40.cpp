/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the creator VolumeExt's registration (FUN_00cebf60) hands
 * the registry when its caller gives none (lea at 0xced375, the 7th
 * argument of FUN_00cbb0e0, with the size 0xb0): it creates nothing (`xor
 * eax, eax; ret`), both parameters unused; the creators that do create
 * (FUN_00204080, FUN_007b1740) take the same two and return the new object */
Object016b9108 *FUN_00cebf40(void *, const Name &) /* derived name */
{
    return 0;
}
