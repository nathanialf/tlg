/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aa320.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x57d84e0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57d84e0;

/* derived name: the creator of SoldierTargetPlayer, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x5f0 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place by its
 * constructor FUN_004b7d80, which is not inlined. */
Object016b9108 *FUN_004b7c20(void *, const Name &name)
{
    void *memory = operator new(sizeof(SoldierTargetPlayer));
    D_59458a4.lock();
    D_59458a8 = D_57d84e0;
    return new (memory) SoldierTargetPlayer(name);
}
