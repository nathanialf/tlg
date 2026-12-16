/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8560.h"

/* derived name: the creator of Object016b8560 ("ElectricityEffectSettings"; the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place,
 * its constructor in line (the root's 0xcb6310 called) */
// NONMATCHING: 66/117 in the creator mini (+ leaf_00c32020), 551 bytes for 601 (round 1874E, 1 compile). The base
// stores the constants as a few wide stores whose lanes cross the fields: one ymm from +0x24 (the name's zero and
// seven floats, 0x14e8000), xmm at +0x4c, +0x64 (the colour's four bytes, its intensity and lineWidth, 0x1543a10),
// +0xc8 (lightLifeTimeMinMax and lightColor, 0x1543a60), ymm at +0xf0 (wave and spiral, 0x14e8020): the DAG's
// merge of scalar stores. Here the float runs are vector stores before the DAG (the ymm from +0x28, the name apart)
// and lightColor is four byte stores. Same class as FUN_00d88310's (leaf_00d88310.cpp): the base's constant stores
// in these constructors reach the code generator scalar. Lead: what keeps them scalar through the compile stage.
Object016b9108 *FUN_00c2efa0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8560));
    D_59458a4.lock();
    D_59458a8 = D_5938c38;
    return new (memory) Object016b8560(name);
}
