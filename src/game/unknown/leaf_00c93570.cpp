/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8af0.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x593ab20]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_593ab20;

/* derived name: the creator of Object016b8af0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place by its constructor, out of line */
Object016b9108 *FUN_00c93570(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8af0));
    D_59458a4.lock();
    D_59458a8 = D_593ab20;
    return new (memory) Object016b8af0(name);
}
