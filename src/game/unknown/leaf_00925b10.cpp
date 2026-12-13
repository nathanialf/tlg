/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: a factory that creates nothing. FUN_00925b30 passes its
 * address (lea at 0x929fc2) to FUN_00cbb0e0 as the 7th argument, the default
 * when its caller supplies no function, with the int 0x4d0 as its 4th argument;
 * FUN_00cbb0e0 stores the 7th argument at +0x8 of the 0xa8-byte type record it
 * allocates. The factories in that place that do create (FUN_00204080) take
 * two parameters, ignore the first, pass the second (the name) to the base
 * constructor and return the new object: a null object pointer here, with
 * both parameters unused; the registration's creator type,
 * Object016b9108 *(*)(void *, const Name &) (leaf_00cd0730.cpp). */
Object016b9108 *FUN_00925b10(void *, const Name &) /* derived name */
{
    return 0;
}
