/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0035b210: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a8980.h"

/* the class's type (D_57cf0d0, tlg_game_object016a8980.h) is the record
 * left for Object016b9108's constructor (`mov rax, [0x57cf0d0]; mov
 * [0x59458a8], rax` before the constructor's call) */

/* derived name: the creator of Object016a8980, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x260 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest inlined. */
Object016b85e0 *FUN_0035b210(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a8980));
    D_59458a4.lock();
    D_59458a8 = reinterpret_cast<Type059458a8 *>(D_57cf0d0);
    return new (memory) Object016a8980(name);
}
