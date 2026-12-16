/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c1520.h"

/* derived name: the creator of Object016c1520 (condorA_avoidWall_Instance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x6040 bytes are allocated, the creation lock taken,
 * the type's record left for Object016b9108's constructor, and the object constructed in place
 * by its constructor, called out of line (0x010d9730) */
Object016b9108 *FUN_010d55c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c1520));
    D_59458a4.lock();
    D_59458a8 = D_5ad1ef8.first;
    return new (memory) Object016c1520(name);
}
