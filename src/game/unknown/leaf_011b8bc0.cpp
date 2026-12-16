/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c1a48.h"

/* derived name: the class's type (the table's first: "condorA_revisePose_Instance"), left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0x11b8cd7) */
extern Tables00c1ac70 D_5ad6398;

/* derived name: the creator of Object016c1a48 (condorA_revisePose_Instance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x10c0 bytes are allocated, the creation lock taken,
 * the type's record left for Object016b9108's constructor, and the object constructed in place
 * by its constructor, called out of line (0x011bd1d0) */
Object016b9108 *FUN_011b8bc0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c1a48));
    D_59458a4.lock();
    D_59458a8 = D_5ad6398.first;
    return new (memory) Object016c1a48(name);
}
