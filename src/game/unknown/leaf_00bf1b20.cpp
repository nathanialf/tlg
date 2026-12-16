/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_bhvnode.h"
#include "tlg_game_creation.h"

/* derived name: the creator of AnimationState, of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x110 bytes are
 * allocated, the creation lock taken, the type left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0xbf1c21, the type D_58b6970) and
 * the object constructed in place */
Object016b9108 *FUN_00bf1b20(void *, const Name &name)
{
    void *memory = operator new(sizeof(AnimationState));
    D_59458a4.lock();
    D_59458a8 = D_58b6970;
    return new (memory) AnimationState(name);
}
