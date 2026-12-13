/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b1c50.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5827178]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5827178;

/* derived name: the creator of Object016b1c50, of FUN_002188b0's signature (the first
 * argument is not used): the object's 0x78 bytes are allocated, the creation
 * lock taken, the type's record left for Object016b9108's constructor, and
 * the object constructed in place by FUN_00a27090, called out of line. The
 * registry is handed it beside the deleter FUN_00a27080 (leaf_00a27080.cpp). */
Object016b9108 *FUN_00a26f30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1c50));
    D_59458a4.lock();
    D_59458a8 = D_5827178;
    return new (memory) Object016b1c50(name);
}
