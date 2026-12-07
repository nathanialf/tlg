/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the object as FUN_013b7280 sees it: bit 0 of its byte at
 * +0x24 tested; the rest is not traced */
struct Object013b7280 : Object016b9108 { /* derived name */
    u8 flags24;                          /* +0x24 */
};

/* FUN_013b7280: a reference to the object appended to the array (the
 * append in line, as FUN_013bcad0's) when bit 0 of its flags at +0x24 is
 * set; returns 1. A walker's callback with the type of the objects walked,
 * as FUN_013bcad0 and FUN_013b7530 are. */
int FUN_013b7280(Object013b7280 *object,
                 Array05943280<Ref00503fb0<Object013b7280>> *objects) /* derived name */
{
    if (object->flags24 & 1)
        objects->pushOwned(Ref00503fb0<Object013b7280>(object));
    return 1;
}
