/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1e58.h"

/* derived name: the creator of Object016d1e58 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left (`mov rax, [0x59468d0]; mov [0x59458a8], rax`), and the object
 * constructed in place: the root's constructor (0xcb6310) out of line, the
 * rest inlined */
Object016b9108 *FUN_00cee2f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1e58));
    D_59458a4.lock();
    D_59458a8 = D_59468d0;
    return new (memory) Object016d1e58(name);
}
