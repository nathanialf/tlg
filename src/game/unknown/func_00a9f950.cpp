/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b2d48.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a9f950 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582a790(D_15cb5dd, false);
Name D_582a794(D_15cb5e6, false);
Name D_582a798(D_15ca420, false);

// NONMATCHING: 85/101 in its mini with leaf_0139e0d0 (1 compile): the same
// store groups as the base, in another order: the base reads both halves of
// VECTOR_W before any store (0xa9aed4, 0xa9aeec) and stores the position
// (+0x50) before the +0x28 run and the +0x98 / +0xb8 runs before the +0x70
// run (0xa9aef3 to 0xa9af34); here the members' order, the second half read
// after the rotation's first two stores. Lead: where the copy's loads sit
// against the stores (a merged run is placed at its latest store, and a load
// between cuts the walk: llvm-3.7.1 DAGCombiner.cpp
// MergeStoresOfConstantsOrVecElts / getStoreMergeAndAliasCandidates).
/* derived name: the creator of Object016b2d48 (the creator shape: the first
 * argument is not used), in this file for the VECTOR_W it copies (this
 * unit's, at 0x582a310): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00a9adc0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2d48));
    D_59458a4.lock();
    D_59458a8 = D_582a300;
    return new (memory) Object016b2d48(name);
}
