/* src/include/tlg_game_condorcmnpathspchkvol.h: the class registered as
 * "CondorCmnPathSpchkVol" (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_CONDORCMNPATHSPCHKVOL_H
#define TLG_GAME_CONDORCMNPATHSPCHKVOL_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b85e0.h"

/* registered as "CondorCmnPathSpchkVol" under "Entity" (0x349595, no field
 * registered): the class whose vtable is at 0x16c76a0
 * (config/vtables.derived.base.txt, stored by its creator FUN_003518e0,
 * where its constructor is inlined after Object016b85e0's), derived from
 * Object016b85e0. 0x260 bytes (the registration's, and `mov edi, 0x260`
 * before operator new in the creator), 0x258 of them used: the rest is the
 * class's 16-byte alignment. CondorCmnPathTool's registered "spchkVols"
 * (+0x50) holds them. Its complete destructor FUN_0134dc10 releases the
 * array's Names first to last and its block, then the Name, then tail-calls
 * the base's destructor 0xc55550; FUN_0134dd20, slot 1, is the deleting
 * one. The destructor is the class's key function (leaf_0134dc10.cpp), so
 * that unit emits the vtable. The member names are derived. */
class CondorCmnPathSpchkVol : public Object016b85e0
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the
     * empty Name (0 at +0x238), the array at +0x240 (its block, count and
     * capacity cleared in one store, its owner index from the thread's
     * heap, its lock free) */
    CondorCmnPathSpchkVol(const Name &name) : Object016b85e0(name) {}

    virtual ~CondorCmnPathSpchkVol();

  private:
    /* +0x238: the name of the "PathEdge" the volume was made for (FUN_00357870:
     * compared at 0x357abb, assigned from the edge's own name at 0x357d03) */
    Name pathEdgeName; /* derived name */
    /* +0x240: the names of the objects in the volume, one added or taken out
     * for each event of FUN_00352860 (0x354107, 0x35402f..0x3540f2) */
    Array01343a80<Name> insideNames; /* derived name */
};

#endif
