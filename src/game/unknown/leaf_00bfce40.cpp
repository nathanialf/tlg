/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d0300.h"

/* derived name: the creator of Object016d0530 ("CurveDataQuat"; the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock
 * taken, the type's record left (`mov rax, [0x58b6fe8]; mov [0x59458a8], rax`),
 * and the object constructed in place, its constructors in line (the
 * root's 0xcb6310 called; the vptr stores of 0x16d0300, the curve class
 * and this one kept between the arrays' owner reads) */
Object016b9108 *FUN_00bfce40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d0530));
    D_59458a4.lock();
    D_59458a8 = D_58b6fe8;
    return new (memory) Object016d0530(name);
}
