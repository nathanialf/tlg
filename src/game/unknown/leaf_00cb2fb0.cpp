/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8fd0.h"

/* derived name: the creator of Object016b8fd0 (WaterModifier), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0xc0 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xcb30b1)
 * and the object constructed in place: the base's constructor (0xca34c0) out of line, the
 * rest inlined */
// NONMATCHING: 73/95 single-unit: the grid's five zero fields (+0x88 to +0xa7) and the follower's x at
// +0xa8 become one 36-byte memset here (`vmovups ymm [r15+0x88]`, then the dword); the base stores the
// two sizes as dwords, the two blocks as one xmm and the cells' pointer as a qword (0xcb30ee..0xcb3125):
// its zero stores were not one run for MemCpyOpt. Lead: what splits the run in the base (a store of
// another value or a memory access between them in the constructor's order).
Object016b9108 *FUN_00cb2fb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8fd0));
    D_59458a4.lock();
    D_59458a8 = D_5945850;
    return new (memory) Object016b8fd0(name);
}
