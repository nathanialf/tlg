/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_smallanimalnavipointmanager.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x57da410]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57da410;

/* derived name: the creator of SmallAnimalNaviPointManager, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x190 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place by its
 * constructor FUN_005073e0, which is not inlined. */
Object016b9108 *FUN_00507280(void *, const Name &name)
{
    void *memory = operator new(sizeof(SmallAnimalNaviPointManager));
    D_59458a4.lock();
    D_59458a8 = D_57da410;
    return new (memory) SmallAnimalNaviPointManager(name);
}
