/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4408.h"

/* FUN_00af7eb0, the complete destructor (tlg_game_object016b4408.h): the
 * reference at +0x28 emptied by compare-and-swap; each reference of the
 * array at +0x30 emptied the same way (the count read once, a signed
 * index: `test esi, esi; jle`), then its elements destroyed and an empty
 * array assigned to it; the members' destructors and the root's follow.
 * FUN_00af8620, slot 1, is the deleting one. */
// NONMATCHING: in a probe module (c1052/paf7.sh) 1660 bytes against 1900, the first 162 instructions equal: the
// empty array's destructor stays a call (0x134f620) where the base holds it in line (unit stage: cost 270 with
// the local's savings against 225; the members' 290), the wall of FUN_00e63200 and FUN_00b50cd0
Object016b4408::~Object016b4408()
{
    reference28.clear();
    int count = references30.size();
    for (int i = 0; i < count; ++i)
        references30[i].clear();
    references30.removeAll();
    Array01343a80<Ref00503fb0<Object016b9108>> empty;
    references30 = empty;
}
