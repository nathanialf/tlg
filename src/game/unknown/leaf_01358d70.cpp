/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb108.h"

/* 0x1358d70: the works deleted and their array emptied, each held
 * reference of the array at +0xc0 emptied by exchange and the array
 * emptied, the block at +0xf0 and the blocks of the entries at +0xf8
 * released; then the members and the bases. Measured in a probe module
 * with leaf_00ebf3f0.cpp, leaf_00cb65f0.cpp and leaf_0134f620.cpp (the
 * plain arrays' release, the root's destructor and the reference array's
 * are calls single-unit). */
// NONMATCHING: in the probe module 2174 bytes against 2158, the difference the padding below; the works'
// array emptied with clearOwned now gives the base's owner lookup at 0x1358e31 and every instruction to 0x13593a8
// is equal. Left: the nested loop over the arrays at +0x58 (0x13593a8 to 0x1359403) takes the counter in r15d and
// the cursor in r12 where the base has r12d and r15, and pads its inner loop's head with one more nop (the 16 bytes).
Object016cb108::~Object016cb108()
{
    const int works = array170.size();
    for (int i = 0; i < works; ++i)
        delete array170[i];
    array170.clearOwned();

    const int references = arrayc0.size();
    for (int i = 0; i < references; ++i)
        arrayc0[i].clear();
    arrayc0.clear();

    if (unknownf0) {
        releaseBlock(unknownf0);
        unknownf0 = 0;
    }

    const int entries = arrayf8.size();
    for (int i = 0; i < entries; ++i) {
        releaseBlock(arrayf8[i].block);
        arrayf8[i].block = 0;
    }
    arrayf8.removeAll();
}
