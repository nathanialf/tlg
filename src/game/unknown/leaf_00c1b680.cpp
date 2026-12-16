/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00c1b7f0.h"

/* derived name: the type of Object00c1b7f0 (BhvNodeInstance, regs FUN_00e03660 0xe0ad58: 0x38
 * bytes, parent 0x5949950) */
extern Type00503fb0 *D_5938160;

/* derived name: the creator of Object00c1b7f0 (BhvNodeInstance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x38 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax`) and the object
 * constructed in place, its constructor (leaf_00c1b7f0.cpp) inlined by the link */
Object016b9108 *FUN_00c1b680(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00c1b7f0));
    D_59458a4.lock();
    D_59458a8 = D_5938160;
    return new (memory) Object00c1b7f0(name);
}
