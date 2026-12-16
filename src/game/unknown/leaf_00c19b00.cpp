/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00c19c80.h"

/* derived name: the type of Object00c19c80 ("BhvLuaScript", regs FUN_00e03660 0xe09b82) */
extern Type00503fb0 *D_5937cd8;

Object00c19c80::Object00c19c80(const Name &name)
    : Object016b9108Kind(name), unknown30(0), next{0, 1, 2, 3}
{
}

/* derived name: the creator of Object00c19c80 (BhvLuaScript), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x48 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xc19c01) and the
 * object constructed in place: Object016b9108's constructor (0xcb6310) out of line, the rest
 * inlined */
Object016b9108 *FUN_00c19b00(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00c19c80));
    D_59458a4.lock();
    D_59458a8 = D_5937cd8;
    return new (memory) Object00c19c80(name);
}
