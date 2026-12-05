/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016a88c8.h"

/* derived name: the type the destructor looks for among each node's
 * components (`mov rbx, [0x5945fa0]` at each node) */
extern Type00503fb0 *D_5945fa0;

/* derived name: the complete destructor: the blocks of records released,
 * then for each node that has a component of the type at 0x5945fa0 the
 * held object's links taken out (the count read once before the loop,
 * `mov [rbp-0x44], eax`; the index signed, `cdqe`), then the members
 * released, last first, and Object016b9108's body. FUN_00352840 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: 414 of 424 equal, same size: in the component search the
// found pointer, the components' block and the index take rsi, rcx and rdx
// where the base has rcx, rdx and rsi (the greedy allocator's order over
// three ranges of one loop); the rest equal.
Object016a88c8::~Object016a88c8()
{
    releaseEntries();
    const unsigned count = nodes50.size();
    for (unsigned i = 0; i < count; ++i) {
        if (nodes50.at(i).get()->component(D_5945fa0))
            unlinkAll(held30);
    }
}
