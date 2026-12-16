/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object013d35e0.h"

/* derived name: the record of the class's type (DebugGeometry), left for the root's
 * constructor (`mov rax, [0x57c9b08]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57c9b08;

/* derived name: the creator of Object016a76f8, the registered "DebugGeometry" (the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place:
 * Object016ba190's constructor (0xd23490) out of line, the rest in line */
Object016b9108 *FUN_00204080(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a76f8));
    D_59458a4.lock();
    D_59458a8 = D_57c9b08;
    return new (memory) Object016a76f8(name);
}
