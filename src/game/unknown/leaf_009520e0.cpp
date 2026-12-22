/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b87c8.h"

/* FUN_009520e0: a reference to the light appended to the array
 * (FUN_00818070, called with a temporary reference) when bit 0 of its
 * flags at +0x24 is set, bit 0 of the flags at +0x240 is not, the int at
 * +0x21c is not zero and the float at +0x258 is above 1e-5; returns 1. Its
 * callers are not traced. */
int FUN_009520e0(Object016b87c8 *object, Array00818070 *objects) /* derived name */
{
    if ((object->unknown24 & 1) && !(object->lightFlags & 1) && object->unknown21c != 0 &&
        object->attenRadius > 1e-5f)
        objects->push(Ref00503fb0<Object016b87c8>(object));
    return 1;
}
