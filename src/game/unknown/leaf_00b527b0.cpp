/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b67f0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: under the locks of both arrays, the elements whose bit
 * 0 at +0x24 is clear dropped, the last first (the index a signed 64-bit
 * count, as removeEvery()'s: `movsxd rbx, [r13+0x288]` at 0xb52976), and
 * every volume handed to FUN_00c57220, their array emptied and the registered
 * "reset" cleared. Called by slot 10 while that is set (0xb52f20). */
// NONMATCHING: 143/200 aligned in a mini, 837 bytes for 856 (round 2154C, three compiles): registers
// only, and all of them from one cause. With three instructions of no bytes in the element's drop,
// put into the linked IR by hand, it is the base's to the byte; the same three slots give
// FUN_00925770, FUN_01367fa0 and FUN_00e5b150, and one such instruction on each side of every
// locked instruction gives all four and changes none of 47 rowed functions: a question for the
// compiler, not for this source.
void Object016b67f0::FUN_00b527b0()
{
    elements.lock.lock();
    volumes.lock.lock();
    const int count = elements.size();
    for (s64 i = count; i > 0; --i)
        if (!(elements.begin()[i - 1].get()->unknown24 & 1))
            elements.removeAt(i - 1);
    for (unsigned i = 0; i < volumes.size(); ++i)
        FUN_00c57220(volumes.at(i).get());
    volumes.clear(0);
    unknown324 = 0;
    volumes.lock.unlock();
    elements.lock.unlock();
}
