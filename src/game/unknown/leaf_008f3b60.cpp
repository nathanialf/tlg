/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b08a8.h"

/* derived name: the type of Object016b08a8 (DarkDome) */
extern Type00503fb0 *D_581fac8;

/* derived name: the creator of Object016b08a8 (DarkDome), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x150 bytes are allocated, the
 * creation lock taken, the type left for Object016b8d40's constructor (`mov [0x59458a8], rax`
 * at 0x8f3c61) and the object constructed in place: Object016b8d40's constructor (0xca34c0)
 * out of line, the rest inlined */
Object016b9108 *FUN_008f3b60(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b08a8));
    D_59458a4.lock();
    D_59458a8 = D_581fac8;
    return new (memory) Object016b08a8(name);
}
