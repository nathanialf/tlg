/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_node.h"

/* derived names: a counted object (its +0x10 a pointer, 0x207608) with three
 * locked arrays from +0x100, their capacities at +0x10c, +0x124 and +0x13c;
 * their elements and the rest are not traced */
struct Object00207b30 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0xf4];
    HeapArray0029ce80<void *> array100; /* +0x100 */
    HeapArray0029ce80<void *> array118; /* +0x118 */
    HeapArray0029ce80<void *> array130; /* +0x130 */
};

/* derived name: the heap the objects' arrays are put on (FUN_001bd010 sets
 * the reference by exchange, 0x1bde9a) */
extern Ref00503fb0<Owner05943280> D_57c9f48;

/* the objects entered (the block at 0x57c9f88, the count and the capacity at
 * 0x57c9f90, the lock at 0x57c9f9c): the file's own array, as D_57c9f58 of
 * leaf_0020d3d0.cpp is (D17) */
static Array01343a80<Ref00503fb0<Object00207b30>> D_57c9f88;

/* derived name: the object's arrays put on the heap at 0x57c9f48 while they
 * have no block, then the object entered in the file's array under its lock */
void FUN_00207b30(Object00207b30 *object)
{
    object->array100.setHeap(D_57c9f48.get());
    object->array118.setHeap(D_57c9f48.get());
    object->array130.setHeap(D_57c9f48.get());
    D_57c9f88.lock.lock();
    D_57c9f88.pushOwned(Ref00503fb0<Object00207b30>(object));
    D_57c9f88.lock.unlock();
}
