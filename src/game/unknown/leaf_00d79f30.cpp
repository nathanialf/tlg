/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the type of Object016d26d8 (SwingParam) */
extern Type00503fb0 *D_598a058;

/* derived name: the creator of Object016d26d8 (SwingParam), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x90 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xd7a031) and the
 * object constructed in place: Object016b9108's constructor (0xcb6310) out of line, the rest
 * inlined */
Object016b9108 *FUN_00d79f30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d26d8));
    D_59458a4.lock();
    D_59458a8 = D_598a058;
    return new (memory) Object016d26d8(name);
}
