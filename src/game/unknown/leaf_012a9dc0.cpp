/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c3220.h"

/* derived name: the class's type (the table's first), left for Object016b9108's
 * constructor (`mov rax, [0x5ad8f08]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Tables00c1ac70 D_5ad8f08;

/* derived name: the creator of Object016c3220, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x200 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place by its
 * constructor FUN_012a9f20, which is not inlined. */
Object016b9108 *FUN_012a9dc0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c3220));
    D_59458a4.lock();
    D_59458a8 = D_5ad8f08.first;
    return new (memory) Object016c3220(name);
}
