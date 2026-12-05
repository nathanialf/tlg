/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"

/* derived names: a searcher made ready for a mesh: the mesh kept, the node
 * table made for 512 nodes (128 hash heads) unless the one there holds as
 * many, when it is cleared; the small table of 64 nodes (32 heads) made or
 * cleared; the open list made for 512 unless the one there holds as many,
 * when it is emptied. 0x40000000 is success, 0x80000004 a failed
 * allocation (the library's status bits). The module dropped the node
 * count, 512 at its one call (FUN_00b33000). */
static const int kMaxNodes = 512;           /* derived name */
static const int kSuccess = 0x40000000;     /* derived name */
static const int kOutOfMemory = 0x80000004; /* derived name */

// NONMATCHING: the open list's address only (155/156 in the whole module, 635 against 636
// bytes): the base takes &openList once (`mov rdi, [r14 + 0x58]; add r14, 0x58`) and
// addresses [r14] in the free, the clear and the store; the build keeps [r14 + 0x58] at each.
// The node tables' part is equal since the release guard is out of line
// (releaseNavigationBlock, leaf_00b25420.cpp).
int Object009066d0::prepare(const Table016b5608 *mesh)
{
    unknown0 = mesh;

    if (!unknown50 || unknown50->capacity < kMaxNodes) {
        if (unknown50) {
            unknown50->~SearchTable009066d0();
            releaseNavigationBlock(unknown50);
            unknown50 = 0;
        }
        unknown50 = new (D_17ac728(sizeof(SearchTable009066d0), 0))
            SearchTable009066d0(kMaxNodes, roundUpPowerOfTwo(kMaxNodes / 4));
        if (!unknown50)
            return kOutOfMemory;
    } else {
        unknown50->clear();
    }

    if (!unknown48) {
        unknown48 = new (D_17ac728(sizeof(SearchTable009066d0), 0)) SearchTable009066d0(64, 32);
        if (!unknown48)
            return kOutOfMemory;
    } else {
        unknown48->clear();
    }

    if (!unknown58 || unknown58->capacity < kMaxNodes) {
        if (unknown58) {
            unknown58->~OpenHeap009066d0();
            releaseNavigationBlock(unknown58);
            unknown58 = 0;
        }
        unknown58 = new (D_17ac728(sizeof(OpenHeap009066d0), 0)) OpenHeap009066d0(kMaxNodes);
        if (!unknown58)
            return kOutOfMemory;
    } else {
        unknown58->clear();
    }

    return kSuccess;
}
