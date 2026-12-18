/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5832ec8]; mov [0x59458a8], rax` before the
 * constructor's call, 0xb38280) */
extern Type059458a8 *D_5832ec8;

/* derived name: the creator of Object016b57c0, FUN_00953850's shape: the
 * object's 0x80 bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (Object016cef10's vptrs and
 * members, Collision016b57c0's fields, then the class's own vptrs and its
 * references, 0xb3829d..0xb38337) */
Object016b9108 *FUN_00b38190(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b57c0));
    D_59458a4.lock();
    D_59458a8 = D_5832ec8;
    return new (memory) Object016b57c0(name);
}
