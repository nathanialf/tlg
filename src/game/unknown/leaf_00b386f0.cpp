/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5832ff8]; mov [0x59458a8], rax` before the
 * constructor's call, 0xb387e0) */
extern Type059458a8 *D_5832ff8;

/* derived name: the creator of Object016b5860, FUN_00b38190's shape: the
 * object's 0x118 bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (Object016cc758's vptrs and
 * members, the record's defaults, then the class's own vptrs, 0xb387fd..
 * 0xb38984) */
Object016b9108 *FUN_00b386f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b5860));
    D_59458a4.lock();
    D_59458a8 = D_5832ff8;
    return new (memory) Object016b5860(name);
}
