/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: a factory that creates nothing. FUN_00824120 passes its
 * address (lea at 0x826ac3) to FUN_00cbb0e0 as the 7th argument, with the int
 * 0x2a0 as its 4th argument; FUN_00cbb0e0 stores the 7th argument at +0x8 of
 * the 0xa8-byte type record it allocates. The factories in that place that do
 * create (FUN_00204080) take two pointers, ignore the first, pass the second
 * to the base constructor and return the new object: a null object pointer
 * here, with both parameters unused: the registry's creator type, as the
 * other creators FUN_00824120 hands it (FUN_00821ea0, FUN_00822000) */
Object016b9108 *FUN_00822170(void *, const Name &) /* derived name */
{
    return 0;
}
