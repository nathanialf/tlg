/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5821c08]; mov [0x59458a8], rax` before the
 * constructor's call): the record the type "ParticleUpdateObjectInformation"
 * is registered under (FUN_0092ddb0, 0x93779e) */
extern Type059458a8 *D_5821c08;

/* derived name: the creator of Object016b15a0, FUN_0096a910's shape: the
 * object's 0x78 bytes are allocated, the creation lock taken, the type's
 * record left for Object016b9108's constructor, and the object constructed
 * in place: the root's constructor 0xcb6310 a call, the rest inlined after
 * it (Object016cd110's vptrs and members, then Object016b15a0's vptrs,
 * 0x96a854..0x96a8cf). */
Object016b9108 *FUN_0096a720(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b15a0));
    D_59458a4.lock();
    D_59458a8 = D_5821c08;
    return new (memory) Object016b15a0(name);
}
