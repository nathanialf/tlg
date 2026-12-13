/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b5d88.h"

/* derived name: the creator of Object016b5d88 ("ParticleEventVolume"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x590
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016aed28, 0x83dcb0, is called out of line, the rest
 * inlined. */
Object016aed28 *FUN_00b42f60(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b5d88));
    D_59458a4.lock();
    D_59458a8 = D_58333f8;
    return new (memory) Object016b5d88(name);
}
