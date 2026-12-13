/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c31a0.h"

/* derived name: the class's type (the table's first), left for Object016b9108's
 * constructor (`mov rax, [0x5ad8da0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Tables00c1ac70 D_5ad8da0;

/* derived name: the creator of Object016c31a0, of FUN_002188b0's signature (the first
 * argument is not used): the object's 0x210 bytes are allocated, the creation
 * lock taken, the type's record left for Object016b9108's constructor, and
 * the object constructed in place by its constructor, called out of line. */
Object016b9108 *FUN_012a79b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c31a0));
    D_59458a4.lock();
    D_59458a8 = D_5ad8da0.first;
    return new (memory) Object016c31a0(name);
}
