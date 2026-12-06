/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb108.h"

/* 0x1358d70: the works deleted and their array emptied, each held
 * reference of the array at +0xc0 emptied by exchange and the array
 * emptied, the block at +0xf0 and the blocks of the entries at +0xf8
 * released; then the members and the bases. Measured in a probe module
 * with leaf_00ebf3f0.cpp, leaf_00cb65f0.cpp and leaf_0134f620.cpp (the
 * plain arrays' release, the root's destructor and the reference array's
 * are calls single-unit). */
// NONMATCHING: in the probe module both 2158 bytes and every instruction the base's but four and the paddings after them (listings aligned by hand; match_check counts 43/533 by position): the works' array's clear() at 0x1358e31 keeps the owner lookup's null arm (`movzx ecx, byte [rsi-0x10]; xor edi, edi; cmp ecx, 0xa; jne`: the open split of tlg_game_block.h's reallocateBlock, round 324E) where the build folds it; the reference array's clear() in the same function (0x135905c) is folded in both
Object016cb108::~Object016cb108()
{
    const int works = array170.size();
    for (int i = 0; i < works; ++i)
        delete array170[i];
    array170.clear();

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
