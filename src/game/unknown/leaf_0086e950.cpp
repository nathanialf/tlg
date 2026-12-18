/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cc130.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x581dff8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_581dff8;

/* derived name: the creator of Object016af178, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0xd0 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, Object016cc130's and the class's
 * own inlined after it. */
Object016b9108 *FUN_0086e950(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016af178));
    D_59458a4.lock();
    D_59458a8 = D_581dff8;
    return new (memory) Object016af178(name);
}
