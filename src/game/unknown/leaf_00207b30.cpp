/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_node.h"
#include "tlg_game_object00207b30.h"

/* derived name: the object's arrays put on the heap at 0x57c9f48 while they
 * have no block, then the object entered in the list of them (D_57c9f88,
 * tlg_game_object00207b30.h) under its lock */
void FUN_00207b30(Object00207b30 *object)
{
    object->array100.setHeap(D_57c9f48.get());
    object->array118.setHeap(D_57c9f48.get());
    object->array130.setHeap(D_57c9f48.get());
    D_57c9f88.lock.lock();
    D_57c9f88.pushOwned(Ref00503fb0<Object00207b30>(object));
    D_57c9f88.lock.unlock();
}
