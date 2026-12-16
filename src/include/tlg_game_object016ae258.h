/* src/include/tlg_game_object016ae258.h: the class whose vtable is at 0x016ae258 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016AE258_H
#define TLG_GAME_OBJECT016AE258_H

#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ae258
 * (config/vtables.derived.base.txt, stored by FUN_00805d90 FUN_00805f80),
 * derived from Object016b9108: DemoCharaAnim (regs FUN_007dfc40 0x7e9e6c:
 * 0xb0 bytes, parent the type at 0x5949950). Its destructor FUN_00805f80 ends
 * with that class's (the vtable 0x16b9108 stored, the Names at +0x10 and +0xc
 * released). */
class Object016ae258 : public Object016b9108 /* derived name */
{
  public:
    /* defined in func_0080a960.cpp (it reads that file's VECTOR_W) */
    Object016ae258(const Name &name);

    virtual ~Object016ae258();

  private:
    Name objName;                                               /* +0x24 */
    int assetType;                                              /* +0x28 */
    Name assetName;                                             /* +0x2c */
    Name state;                                                 /* +0x30 */
    float transitionIn;                                         /* +0x34 */
    float transitionOut;                                        /* +0x38 */
    u32 flags;                                                  /* +0x3c */
    int isPlayExtraTrack;                                       /* +0x40 */
    AtomicRef0045c470<Object016b9108> AnimationAssociationData; /* +0x48: a counted reference */
    AtomicRef0045c470<Object016b9108> PaAssociationData;        /* +0x50: a counted reference */
    AtomicRef0045c470<Object016b9108> RagdollAssociationData;   /* +0x58: a counted reference */
    Name rdParamName;                                           /* +0x60 */
    Array01343a80<Name> equipmentList;                          /* +0x68: its lock at +0x7c */
    Float4A pos;                                                /* +0x80 */
    Float4A rot;                                                /* +0x90 */
    Name namea0;                                                /* +0xa0: not registered */
};

/* derived name: the type of Object016ae258 (DemoCharaAnim) */
extern Type00503fb0 *D_581a3a0;

#endif
