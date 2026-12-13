/* src/include/tlg_game_object016ae140.h: the class whose vtable is at
 * 0x16ae140 (game region; docs/TARGETS.md), registered "DemoUseChara" (type
 * record 0x58199f0, 0x140 bytes: FUN_007dfc40 at 0x7e6eae). derived names
 * throughout. */
#ifndef TLG_GAME_OBJECT016AE140_H
#define TLG_GAME_OBJECT016AE140_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_slots0136efa0.h"
#include "tlg_game_vector.h"

/* derived names: the class whose vtable is at 0x16ae140
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * FUN_007f46d0, and its destructor FUN_007f48c0), derived from
 * Object016b9108. The destructor (the key function; FUN_007f4cb0 the
 * deleting one) has an empty body: its members are released last first,
 * then the base's. */
class Object016ae140 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_007f46d0 (in func_00805360.cpp, for the
     * including unit's VECTOR_W at 0x5819a30 it copies): the vptr, +0x24 to
     * +0x3b cleared, the position and the rotation the unit's VECTOR_W lane
     * by lane (two 64-bit loads, eight dword stores), +0x60 to +0x97
     * cleared, the array's owner index and its lock, the slots' constructor
     * FUN_0136f080 out of line, then isWarp zero (0x7f47ef to 0x7f4880) */
    Object016ae140(const Name &name)
        : Object016b9108(name), objCharaType(0), pos(VECTOR_W), rot(VECTOR_W), flags(0), isWarp(0)
    {
    }

    virtual ~Object016ae140();

  private:
    Name objName;      /* +0x24: registered */
    int objCharaType;  /* +0x28: registered */
    Name meshName;     /* +0x2c: registered */
    Name skeletonName; /* +0x30: registered */
    Name goType;       /* +0x34: registered */
    Name goSubType;    /* +0x38: registered */
    u8 unknown3c[0x4];
    Float4 pos;                         /* +0x40: registered */
    Float4 rot;                         /* +0x50: registered */
    Ref00503fb0<Object016b9108> held60; /* +0x60: registered "AnimationAssociationData" */
    Ref00503fb0<Object016b9108> held68; /* +0x68: registered "PaAssociationData" */
    Ref00503fb0<Object016b9108> held70; /* +0x70: registered "RagdollAssociationData" */
    Name rdParamName;                   /* +0x78: registered */
    u32 flags;                          /* +0x7c: registered */
    Ref00503fb0<Object016b9108> held80; /* +0x80: registered "Entity" */
    Array01343a80<Ref00503fb0<Object016b9108>> objects88; /* +0x88 */
    Slots0136efa0 slotsA0;                                /* +0xa0 */
    int isWarp;                                           /* +0x130: registered */
    u8 unknown134[0xc];
};

extern Type00503fb0 *D_58199f0;

#endif
