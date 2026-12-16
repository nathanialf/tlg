/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c34e0.h"

/* derived name: the class's type (the table's first: "condor_lw_A_animFing_Instance"), left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0x12cfe17) */
extern Tables00c1ac70 D_5ad98e8;

/* derived name: the creator of Object016c34e0 (condor_lw_A_animFing_Instance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x3cb0 bytes are allocated, the creation lock taken,
 * the type's record left for Object016b9108's constructor, and the object constructed in place
 * by its constructor, called out of line (0x012d2630) */
Object016b9108 *FUN_012cfd00(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c34e0));
    D_59458a4.lock();
    D_59458a8 = D_5ad98e8.first;
    return new (memory) Object016c34e0(name);
}
