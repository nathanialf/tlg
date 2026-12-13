/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016c1520.h"

/* derived name: the creator of Object016c1558 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left (the second of the pair D_5ad1ef8, tlg_game_object016c1520.h:
 * `mov rax, [0x5ad1f00]`), and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_010e9700(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c1558));
    D_59458a4.lock();
    D_59458a8 = D_5ad1ef8.second;
    return new (memory) Object016c1558(name);
}
