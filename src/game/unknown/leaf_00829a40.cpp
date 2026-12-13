/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aeb70.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x581bce8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_581bce8;

/* derived name: the creator of Object016aeb70 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00829a40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aeb70));
    D_59458a4.lock();
    D_59458a8 = D_581bce8;
    return new (memory) Object016aeb70(name);
}
