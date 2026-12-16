/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8db8.h"

/* derived name: the creator of Object016b8db8 (ModifierTarget), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x40 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xca3467)
 * and the object constructed in place by its own constructor, out of line (0xca3e70) */
Object016b9108 *FUN_00ca3350(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8db8));
    D_59458a4.lock();
    D_59458a8 = D_5945418;
    return new (memory) Object016b8db8(name);
}
