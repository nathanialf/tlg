/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cba00.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x58187d8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_58187d8;

/* derived name: the creator of Object016cba00, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x30 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place by its
 * constructor FUN_007a27a0, which is not inlined. */
Object016b9108 *FUN_007a2640(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cba00));
    D_59458a4.lock();
    D_59458a8 = D_58187d8;
    return new (memory) Object016cba00(name);
}

Object016cba00 *Object016cba00::cast(Object016b9108 *object)
{
    return object && object->isKindOf(D_58187d8) ? static_cast<Object016cba00 *>(object) : 0;
}
