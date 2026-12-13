/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b26f8.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5828f68]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5828f68;

/* derived name: the creator of Object016b26f8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 89/91 (the same under D113): store widths: the base stores the kind
// alone and merges +0x28 to +0x37 (0xa841cf, 0xa841d7); here +0x24 to +0x33
// merge and +0x34 stays alone. Lead: BhvNode with its own vtable (c1af80)
Object016b9108 *FUN_00a840b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b26f8));
    D_59458a4.lock();
    D_59458a8 = D_5828f68;
    return new (memory) Object016b26f8(name);
}
