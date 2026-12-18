/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object01397620.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5833268]; mov [0x59458a8], rax` before the
 * constructor's call, 0xb3ed08) */
extern Type059458a8 *D_5833268;

/* derived name: the creator of Object016b5a40, FUN_00b404d0's shape: the
 * object's 0xd0 bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (Object016cf3a0's vptrs and
 * members, Object016b5c48's references, then the class's own vptrs,
 * 0xb3ed53..0xb3edc8) */
Object016b9108 *FUN_00b3ec10(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b5a40));
    D_59458a4.lock();
    D_59458a8 = D_5833268;
    return new (memory) Object016b5a40(name);
}
