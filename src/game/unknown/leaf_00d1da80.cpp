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

/* derived name: takes the object's reference out of the holder's array
 * under the array's lock: a reference to it made for the search (the raise
 * at 0xd1dd31), its index found and the reference dropped, then, when it
 * was there, the element destroyed and the ones after it moved down */
void FUN_00d1dc40(Object00d1da80 *holder, Object016b9108 *object) /* derived name */
{
    holder->array8.lock.lock();
    const int index = holder->array8.indexOf(Ref00503fb0<Object016b9108>(object));
    if (index != -1)
        holder->array8.removeAt(index);
    holder->array8.lock.unlock();
}
