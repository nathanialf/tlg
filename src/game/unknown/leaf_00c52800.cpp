/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: the creator of Object016b85e0 itself ("Entity", its type
 * record D_5939080), of FUN_002188b0's shape and signature (the first
 * argument is not used): the object's 0x240 bytes are allocated, the
 * creation lock taken, the type's record left for Object016b9108's
 * constructor, and the object constructed in place by Object016b85e0's
 * constructor 0xc55320, called out of line. */
Object016b85e0 *FUN_00c52800(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b85e0));
    D_59458a4.lock();
    D_59458a8 = D_5939080;
    return new (memory) Object016b85e0(name);
}
