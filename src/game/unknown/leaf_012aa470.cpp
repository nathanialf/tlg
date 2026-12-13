/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c3258.h"

/* derived name: the pair of types whose second is the class's, left for the
 * root's constructor (`mov rax, [0x5ad8f10]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Tables00c1ac70 D_5ad8f08;

/* derived name: the creator of Object016c3258 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_012aa470(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c3258));
    D_59458a4.lock();
    D_59458a8 = D_5ad8f08.second;
    return new (memory) Object016c3258(name);
}
