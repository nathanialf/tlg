/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d3280.h"

/* derived name: the creator of Object016d3280 ("ConstraintBreakable"), of
 * FUN_00e93310's shape (the first argument is not used): the object's 0x68
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object00ccfd00, 0xccfbe0 (with 8), is called out of line,
 * the rest inlined. */
Object016b9108 *FUN_00e93a70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d3280));
    D_59458a4.lock();
    D_59458a8 = D_5a8d7b8;
    return new (memory) Object016d3280(name);
}
