/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d2178.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x59473c8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_59473c8;

/* derived name: the creator of Object016d2178, of FUN_002188b0's signature (the first
 * argument is not used): the object's 0x900 bytes are allocated, the creation
 * lock taken, the type's record left for Object016b9108's constructor, and
 * the object constructed in place by FUN_00d0df00, called out of line. */
Object016b85e0 *FUN_00d0dda0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2178));
    D_59458a4.lock();
    D_59458a8 = D_59473c8;
    return new (memory) Object016d2178(name);
}
