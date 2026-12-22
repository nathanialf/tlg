/* src/include/tlg_game_object016a94b8.h: the class whose vtable is at 0x16a94b8
 * (game region; docs/TARGETS.md), the registered
 * "PlayerAi2Action_PickUp". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016A94B8_H
#define TLG_GAME_OBJECT016A94B8_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16a94b8
 * (config/vtables.derived.base.txt, stored by FUN_003eebc0 FUN_003ef3d0), derived from
 * Object016b9108: its slots 2 to 4 are the base's, slots 5 to 9 its own (declared; their bodies are not written here). Its own fields
 * from +0x28 are set by its constructor FUN_003eebc0.
 * The creator FUN_003eea60 allocates 0x80 bytes (`mov edi, 0x80` before operator new). */
class Object016a94b8 : public Object016b9108 /* derived name */
{
  public:
    Object016a94b8(const Name &name); /* FUN_003eebc0, its row named after it (D15) */
    virtual ~Object016a94b8();
    virtual void slot5(); /* derived name; FUN_003ef730, not traced */
    virtual void slot6(); /* derived name; FUN_003ef740, not traced */
    virtual void slot7(); /* derived name; FUN_003ef750, not traced */
    virtual void slot8(); /* derived name; FUN_003f0640, not traced */
    virtual void slot9(); /* derived name; FUN_003f0c00, not traced */

  private:
    /* +0x28: the destructor releases each Name
     * (`mov r12, [r14+0x28]; mov ecx, [r12+rbx*4]` ... `cmp ebx, eax; jb`), then the block */
    Array01343a80<Name> volumeNames;
    /* the Names from here on are set by the constructor and released by the
     * destructor, last first */
    Name name40;                        /* +0x40: "barrel" */
    Name name44;                        /* +0x44: "BarrelStartStack" */
    Name name48;                        /* +0x48: "BarrelEndStack" */
    Name name4c;                        /* +0x4c: "B_item_move" */
    Name name50;                        /* +0x50: "TROPHY_Move_with_Two_Barrels" */
    Name name54;                        /* +0x54: "Condor" */
    Name name58;                        /* +0x58: "MK_barrel_off_from_boy" */
    Name condorMouthBoneName;           /* +0x5c: "jt_MouthAttach" */
    Float4A condorMouthOffsetBoneSpace; /* +0x60: VECTOR_W */
    Name name70;                        /* +0x70: "Player_Item_Toss" */
    Name name74;                        /* +0x74: "jt_AttachA" */
};

static_assert(sizeof(Object016a94b8) == 0x80, "Object016a94b8: the registered 0x80 bytes");

#endif
