/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aa5d8.h"

/* derived name: the type of Object016aa5d8 (ButterflyAi2Ext) */
extern Type00503fb0 *D_57d9048;

/* derived name: the creator of Object016aa5d8 (ButterflyAi2Ext), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x430 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0x4e1910) */
Object016b9108 *FUN_004df2f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aa5d8));
    D_59458a4.lock();
    D_59458a8 = D_57d9048;
    return new (memory) Object016aa5d8(name);
}
