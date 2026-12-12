/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d2178.h"

/* FUN_00d0df00: the constructor: the scene node's (0xc55320), the members
 * in order (each array reads the thread's heap for its owner's index, the
 * reference at +0x4b0 cleared with the first table's bytes in one call),
 * then the eight floats at +0x470 and bit 4 of the node's flags */
// NONMATCHING: 250/255, 1432 bytes for 1435, in a mini with leaf_0139e0d0.cpp and float4_points.cpp (round
// 1774B, 6 compiles): one residual: the first table's bucket count and entry size (+0x6c8 = 64, +0x6cc = 24)
// are one 64-bit store here (`movabs rax, 0x1800000040`) and two dword stores in the base (0xd0e418); the
// second table's are apart in both (float stores follow them). The base never merges the pair: 11 sites of
// `mov dword [r+d], 0x40; mov dword [r+d+4], 0x18`, none of `movabs r, 0x1800000040` (b1774/scan4018.py),
// two of them ends of a store sequence as here (0xaa3800 in FUN_00aa3600, 0xd0e418). EQUAL (255/255) with
// NameTable's blocks, freeList, bucketCount and entrySize as ONE nested member of the template (measured
// with an anonymous struct, b1774/tlg_game_nametable.h.diag_anonymous_pool: the count's address is then
// not on the pair's base and MergeConsecutiveStores' walk from the count stops, DAGCombiner.cpp
// getStoreMergeAndAliasCandidates `equalBaseIndex`); allocate() reads both as the pool's block size and
// entry size. tlg_game_nametable.h is included by 31 units and 30 headers: the template's change is the
// supervisor's (every includer hashed); no row until then.
Object016d2178::Object016d2178(const Name &name)
    : Object016b85e0(name), active(0), unknown2d8(0), unknown2e0(0), unknown378(0)
{
    unknown470[0] = 0.0f;
    unknown470[1] = 0.0f;
    unknown470[2] = 0.0f;
    unknown47c = FLOAT4_X;
    unknown48c = 1.0f;
    flags |= 0x10;
}
