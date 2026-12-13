/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d22f0.h"

/* derived name: the creator of Object016d22f0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left (`mov rax, [0x5948ec0]; mov [0x59458a8], rax`), and the object
 * constructed in place: the root's constructor (0xcb6310) out of line, the
 * rest inlined */
Object016b9108 *FUN_00d48ef0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d22f0));
    D_59458a4.lock();
    D_59458a8 = D_5948ec0;
    return new (memory) Object016d22f0(name);
}
