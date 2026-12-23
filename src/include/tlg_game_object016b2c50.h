/* src/include/tlg_game_object016b2c50.h: the class whose vtable is at
 * 0x16b2c50 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2C50_H
#define TLG_GAME_OBJECT016B2C50_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b2c50
 * (config/vtables.derived.base.txt), derived from Object016b85e0: three Names (+0x23c, +0x248,
 * +0x278).
 * Its complete destructor FUN_00a99f90 releases them in reverse order, then
 * tail-calls the base's destructor 0xc55550; FUN_00a9a070, slot 1, is the deleting
 * one. The destructor is the class's key function, so leaf_00a99f90.cpp emits the
 * vtable. The other members are not traced.
 * Registered as "Ai2InterestLocator" (regs.txt: 0x290 bytes, parent
 * "Entity", FUN_002370b0 0x24fc77), every field named there; its creator
 * FUN_00a99d90 inlines the constructor after the base's 0xc55320. */
/* derived names: the defaults the constructor copies: a Name (its count
 * raised, 0xa99ec6) and the rotation, the unit's VECTOR_W (func_00a9ac20.cpp holds it), a vector
 * of 16-byte alignment: read as two eight-byte loads, stored as four dwords (0xa99ed1 to 0xa99f2d) */
extern Name D_5829de8;
extern const Vector4 D_5829df0;

class Object016b2c50 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the fields set
     * (0xa99eb8..0xa99f44), then bit 1 of +0x24 set */
    Object016b2c50(const Name &name)
        : Object016b85e0(name), aiType(0), locatorName(D_5829de8), attributes(0), subAttributes(0),
          offsetPos(0.0f), offsetRot(Float4Data(D_5829df0.data())), angle(0.0f), priority(0),
          parentBoneIndex(-1), systemAttributes(0)
    {
        unknown24 |= 2;
    }

    virtual ~Object016b2c50();

    /* the settings from +0x23c back to their defaults, both vectors the
     * unit's VECTOR_W (func_00a9ac20.cpp). The link inlined it in
     * FUN_00ab1d60, its one caller, and the base holds no copy
     * (config/inlined.base.txt) */
    void resetSettings(); /* derived name */

    int aiType;             /* +0x238: "aiType" */
    Name locatorName;       /* +0x23c: "locatorName" */
    unsigned attributes;    /* +0x240: "attributes" */
    unsigned subAttributes; /* +0x244: "subAttributes" */
    Name subAttributesStr;  /* +0x248: "subAttributesStr" */
    u8 unknown24c[0x4];
    Float4A offsetPos;         /* +0x250: "offsetPos" */
    Float4A offsetRot;         /* +0x260: "offsetRot" */
    float angle;               /* +0x270: "angle" */
    int priority;              /* +0x274: "priority" */
    Name parentBoneAssetName;  /* +0x278: "parentBoneAssetName" */
    int parentBoneIndex;       /* +0x27c: "parentBoneIndex" */
    unsigned systemAttributes; /* +0x280: "systemAttributes" */
    u8 unknown284[0xc];
};

extern Type00503fb0 *D_5829dd0; /* derived name: the type of Object016b2c50 */

#endif
