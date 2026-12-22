/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b82c8.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00c1f780, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b82c8::~Object016b82c8() {}

/* derived name: the type of Object016b82c8 (CascadeSettings) */
extern Type00503fb0 *D_59383c8;

/* derived name: the creator of Object016b82c8 (CascadeSettings), of
 * FUN_002188b0's signature (the first argument is not used): the object's
 * 0x120 bytes are allocated, the creation lock taken, the type left for
 * Object016b9108's constructor (`mov [0x59458a8], rax` at 0xc1f4b1) and the
 * object constructed in place. FUN_00e10cd0 passes its address to the type
 * registry (lea at 0xe2f109). */
Object016b9108 *FUN_00c1f3b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b82c8));
    D_59458a4.lock();
    D_59458a8 = D_59383c8;
    return new (memory) Object016b82c8(name);
}
