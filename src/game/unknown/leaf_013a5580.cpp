/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* derived names: hands the float at +0x39c of the member at +0xb0 of the
 * object the pointer at 0x5938c40 holds to slot 12 of each of that member's
 * entries (the array at +0x3c8, its count at +0x3d0), the float read again
 * for each call; slot 5 of the vtable at 0x16d0f58 (its pointer at
 * 0x16d0f90), one of the 109 vtables whose slot 0 is the destructor of
 * Object013a6a50 (FUN_013a6a50). The object itself is not read. */
class Object013a6a50; /* derived name */

void FUN_013a5580(Object013a6a50 *) /* derived name */
{
    CommandQueue05938c40 *queue = D_5938c40->queue;
    Entry05938c40 **end = queue->entries + queue->count;
    for (Entry05938c40 **entry = queue->entries; entry != end; ++entry)
        (*entry)->slot12(queue->unknown39c);
}
