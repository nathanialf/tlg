/* src/include/tlg_game_object016b2ae8.h: the class whose vtable is at
 * 0x16b2ae8, derived from Object016b9108 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2AE8_H
#define TLG_GAME_OBJECT016B2AE8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: the objects the array holds (counted, derived from the
 * root class); not traced. The array's destructor over them is that unit's
 * alone, so the link inlines it in the class's destructor
 * (leaf_00a95920.cpp), as the base shows (no call to 0x134f620 for it) */
class Element016b2ae8 : public Object016b9108
{
};

/* derived names: the class whose vtable is at 0x16b2ae8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a95370
 * and its destructor FUN_00a95920), derived from Object016b9108: its slots
 * 2 to 4 are the base's. Its fields are traced where the constructor
 * clears them (from +0x28, the array's owner index at +0x48) and the
 * destructor tears them down. */
class Object016b2ae8 : public Object016b9108 /* derived name */
{
  public:
    Object016b2ae8(const Name &name); /* FUN_00a95370, not written */
    virtual ~Object016b2ae8();

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108>
        hitActionParamsListSoldier; /* +0x28: registered "HitActionParamsList_Soldier" */
    Ref00503fb0<Object016b9108>
        hitActionParamsListPlayer; /* +0x30: registered "HitActionParamsList_Player" */
    /* +0x38: registered "RdNodeForVolume" (kind 12): an array of references,
     * each released, then its block; its lock word at +0x4c (+0x14 of the
     * array) zero from the constructor (0xa953e4), the object's 0x50 bytes
     * (regs FUN_002370b0 0x27d797) */
    Array01343a80<Ref00503fb0<Element016b2ae8>> rdNodeForVolume;
};

#endif
