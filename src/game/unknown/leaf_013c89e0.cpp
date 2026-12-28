/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: 84/92: the r13 / r14 swap of FUN_013b0c60 / FUN_013b0db0 (greedy's assignment of the
// lock address and the wait queue: the base keeps the lock's address in r13, `lea r13, [r15+0x34]`
// at 0x13c8a29; the build in r14).
#include "tlg_game_node.h"
#include "tlg_game_object016bd420.h"

/* derived names: a FogVolume given a reference (`lock inc [rsi+8]` unless
 * the count is dead, 0x13c8a0f) and put first in the instance's list under
 * the list's lock (0x13c8a21 to 0x13c8b11) */
void FUN_013c89e0(ObjectList00ce2900<LinkedEntity0138c3b0> *list, Object016b85e0 *object)
{
    addReference(object);
    list->add(static_cast<LinkedEntity0138c3b0 *>(object));
}
