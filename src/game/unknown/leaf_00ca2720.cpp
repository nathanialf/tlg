/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d16a0.h"

/* derived name: the creator of Object016d16a0 ("Mesh"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x240
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
Object016b85e0 *FUN_00ca2720(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d16a0));
    D_59458a4.lock();
    D_59458a8 = D_59453d0;
    return new (memory) Object016d16a0(name);
}
