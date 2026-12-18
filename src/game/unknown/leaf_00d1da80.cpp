/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba058.h"

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x1c], r14d` at 0xd1dab1, the creation lock's wait), the reference, held
 * for the call, appended, the lock given back. */
void FUN_00d1da80(Object00d1da80 *holder, Object016ba058 *object)
{
    holder->array8.lock.lock();
    holder->array8.push(Ref00503fb0<Object016b9108>(object));
    holder->array8.lock.unlock();
}
