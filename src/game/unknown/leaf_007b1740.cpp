/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a factory that creates nothing. FUN_007b1760 passes its
 * address (lea at 0x7b1b5a) to FUN_00cbb0e0 as the 7th argument, the default
 * when its caller supplies no function, with the int 0x50 as its 4th argument;
 * FUN_00cbb0e0 stores the 7th argument at +0x8 of the 0xa8-byte type record it
 * allocates. The factories in that place that do create (FUN_00204080) take
 * a pointer and the new object's name, ignore the first, pass the name to the
 * base constructor and return the new object (FUN_00b87da0): a null object
 * here, with both parameters unused (SensorExt's vtable holds pure slots,
 * tlg_game_object016c7810.h). */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

Object016b9108 *FUN_007b1740(void *, const Name &) /* derived name */
{
    return 0;
}
