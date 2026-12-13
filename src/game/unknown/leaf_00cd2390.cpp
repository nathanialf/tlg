/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1b20.h"

/* derived name: the creator of Object016d1b20 ("ConstraintMotorSpringDamper"), of
 * FUN_00e93310's shape (the first argument is not used): the object's 0x58
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b9330, 0xcd36c0 (with 2), is called out of line,
 * the rest inlined. */
Object016b9108 *FUN_00cd2390(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1b20));
    D_59458a4.lock();
    D_59458a8 = D_5945d40;
    return new (memory) Object016d1b20(name);
}
