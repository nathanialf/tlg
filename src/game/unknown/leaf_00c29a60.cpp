/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00c29c00.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5938708]; mov [0x59458a8], rax` before the
 * constructor's call at 0xc29b50); registered as "DecalGroup" */
extern Type059458a8 *D_5938708;

/* derived name: the creator of Object00c29c00, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x270 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place (its
 * constructor, leaf_00c29c00.cpp, inlined by the link) */
Object016b85e0 *FUN_00c29a60(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00c29c00));
    D_59458a4.lock();
    D_59458a8 = D_5938708;
    return new (memory) Object00c29c00(name);
}
