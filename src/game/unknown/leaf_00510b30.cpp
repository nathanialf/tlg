/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00510b30: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ab140.h"

/* the class's type (D_57dac00, tlg_game_object016ab140.h) is the record
 * left for Object016b9108's constructor (`mov rax, [0x57dac00]; mov
 * [0x59458a8], rax` before the constructor's call) */

/* derived name: the creator of Object016ab140, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x2a0 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place by its
 * constructor FUN_00510fa0, which is not inlined. */
Object016b9108 *FUN_00510b30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ab140));
    D_59458a4.lock();
    D_59458a8 = reinterpret_cast<Type059458a8 *>(D_57dac00);
    return new (memory) Object016ab140(name);
}
