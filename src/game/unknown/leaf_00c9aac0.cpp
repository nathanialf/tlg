/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00c9aac0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* Round 582D (scratch d582): an exchange written as an inline function whose body is `lock cmpxchg` (eax out, or its own sete) gives no pushfq anywhere in the module: the flags copied are a compiler exchange's. */
#include "tlg_game_object016b8b70.h"

/* derived names: the table at 0x593b140 of objects by number
 * (tlg_game_object016b8b70.h), filled by FUN_00c99f90 and emptied by the
 * class's destructor 0xc9b6e0 under the table's lock (their `lea` of the
 * table at 0xc9a091 and 0xc9b7f3); FUN_00c9aac0 reads one entry (the callers
 * at 0xba1e63 and 0xd2d708), none where the number is out of range. */
Object016b8b70 *FUN_00c9aac0(u32 number) /* derived name */
{
    D_593b138.lock();
    Object016b8b70 *object = number < 0x1000 ? D_593b140[number] : nullptr;
    D_593b138.unlock();
    return object;
}
