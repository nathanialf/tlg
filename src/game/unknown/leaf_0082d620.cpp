/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeba8.h"

/* derived name: the constructor (0x82d3d0): the base built from the name,
 * the names, arrays and references empty; then the body clears the
 * registered ints and the words from +0xf8 (one 28-byte clear after the
 * other stores) */
// NONMATCHING: _ZN14Object016aeba8C1ERK4Name (0x82d3d0): 109/118 single-file, size 583 of 589: the base stores "status"
// (+0x24) and "lastOp" (+0x28) as two 4-byte stores, the build merges them into one 8-byte store (DAGCombiner
// MergeConsecutiveStores, DAGCombiner.cpp:10835 of 3.7.1: same memory type, consecutive); the rest is the base's.
// Lead (not compiled): what keeps the two stores out of one merge candidate set (a different stored type, or a
// chain the walk does not reach). Not a different type: the registration (0x1ce5a4, 0x1ce6d2, 0x1ce84a) gives
// +0x24, +0x28 and +0x10c the same record (kind 3), +0x140 kind 0. The walk (getStoreMergeAndAliasCandidates)
// starts only at the end of a store sequence and stops at a TokenFactor, a different memory type or a chain with
// two uses; the base also leaves +0x13c/+0x140 apart, so in the base the walk from +0x140 does not reach +0x24.
Object016aeba8::Object016aeba8(const Name &name) : Object016b9108(name)
{
    status = 0;
    lastOp = 0;
    manuallyUnload = 0;
    unknownf8 = 0;
    unknownfc = 0;
    unknown100 = 0;
    unknown104 = 0;
    unknown108 = 0;
    instantiateCounter = 0;
    unknown110 = 0;
}

/* derived name: FUN_0082d620, the key function (FUN_0082dde0 the deleting
 * one): the references at +0xc8 emptied with no room kept (clear(0), the
 * shared 0x138c8d0); then the members, last first, and the base */
Object016aeba8::~Object016aeba8()
{
    objectsc8.clear(0);
}
