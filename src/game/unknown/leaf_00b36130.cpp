/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b56c0.h"

/* derived name: the checker's type, the record left for Object016b9108's
 * constructor (`mov rax, [0x5832e28]; mov [0x59458a8], rax` before the
 * constructor's call; leaf_00b36600.cpp reads it) */
extern Type00503fb0 *D_5832e28;

/* derived name: the creator of Object016b56c0, of FUN_002188b0's signature (the first
 * argument is not used): the object's 0x290 bytes are allocated, the creation
 * lock taken, the type's record left for Object016b9108's constructor, and
 * the object constructed in place by FUN_00b36290, called out of line. The
 * registry is handed it beside the deleter FUN_00b36280 (leaf_00b36280.cpp). */
Object016b85e0 *FUN_00b36130(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b56c0));
    D_59458a4.lock();
    D_59458a8 = D_5832e28;
    return new (memory) Object016b56c0(name);
}
