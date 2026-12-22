/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <functional>

#include "tlg_game_object016c7d80.h"

/* derived names: the queue's push of an int at its back: the map grown when
 * the element starts a new block and the map has no room for one more, the
 * offset kept inside the map, the element's block allocated when its slot is
 * empty, the value stored and the count raised */
// NONMATCHING: 46/55, same size: the block's mask (mapSize - 1, its constant
// shrunk to 0x3fffffffffffffff as the base's: the add first operand of the
// `and` at InstCombine) is computed after the offset's store and tied as the
// `and`'s second operand; the base computes it before the store and ties it
// as the first (with the operands the other way round the tie is the base's
// but the constant stays -1). Two compiles (round 1149S).
void Deque016c7d80::FUN_0137ab90(const int &value) /* derived name */
{
    if ((offset + count) % 4 == 0 && mapSize <= (count + 4) / 4)
        FUN_00923b80();
    offset &= mapSize * 4 - 1;
    u64 position = offset + count;
    u64 block = (mapSize - 1) & position / 4;
    if (!map[block]) {
        int *allocated = static_cast<int *>(operator new(4 * sizeof(int)));
        if (!allocated)
            std::_Xbad_alloc();
        map[block] = allocated;
    }
    map[block][position % 4] = value;
    ++count;
}
