/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9958.h"

/* derived name: the record of PhysicsWorldExt's type, left for the root's
 * constructor (`mov rax, [0x5946900]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5946900;

/* derived name: the creator of Object016b9958 (PhysicsWorldExt; the creator
 * shape: the first argument is not used): its 0x90 bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed
 * in place: the root's constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00cef2f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b9958));
    D_59458a4.lock();
    D_59458a8 = D_5946900;
    return new (memory) Object016b9958(name);
}
