/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016be130.h"

/* derived name: the type of Object016be130 (Emitter) */
extern Type00503fb0 *D_5a8d1e8;

/* derived name: the creator of Object016be130 (Emitter), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x330 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0xe871f0) */
Object016b9108 *FUN_00e82d20(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016be130));
    D_59458a4.lock();
    D_59458a8 = D_5a8d1e8;
    return new (memory) Object016be130(name);
}
