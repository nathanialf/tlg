/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bd6a0.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x598c9c0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_598c9c0;

/* derived name: the creator of Object016bd6a0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (the base's constructor,
 * leaf_00c1b7f0.cpp, by the link) */
Object016b9108 *FUN_00e0daa0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bd6a0));
    D_59458a4.lock();
    D_59458a8 = D_598c9c0;
    return new (memory) Object016bd6a0(name);
}
