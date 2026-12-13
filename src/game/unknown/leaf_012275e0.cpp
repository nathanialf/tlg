/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c23e0.h"

/* derived name: the class's type (the table's first), left for Object016b9108's
 * constructor (`mov rax, [0x5ad7918]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Tables00c1ac70 D_5ad7918;

/* derived name: the creator of Object016c23e0, of FUN_002188b0's signature (the first
 * argument is not used): the object's 0xbc0 bytes are allocated, the creation
 * lock taken, the type's record left for Object016b9108's constructor, and
 * the object constructed in place by FUN_01227740, called out of line. */
Object016b9108 *FUN_012275e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c23e0));
    D_59458a4.lock();
    D_59458a8 = D_5ad7918.first;
    return new (memory) Object016c23e0(name);
}
