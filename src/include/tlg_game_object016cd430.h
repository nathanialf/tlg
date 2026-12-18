/* src/include/tlg_game_object016cd430.h: the class whose vtable is at
 * 0x16cd430 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016CD430_H
#define TLG_GAME_OBJECT016CD430_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16cd430
 * (config/vtables.derived.base.txt, stored by FUN_00991dd0 FUN_013830f0
 * FUN_013831e0), derived from Object016b9108: its slots 2 to 4 are the
 * base's. The executable registers it as "PaAttr" (type record 0x5822300,
 * 0x70 bytes, FUN_00991fe0 0x99530d) with the field names in quotes below.
 * The destructor FUN_013830f0 releases the Names at +0x64 and +0x30. */
class Object016cd430 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00991dd0, defined with it in
     * func_009f43e0.cpp (+0x40 is that file's VECTOR_Z, 0x58224c0, copied
     * lane by lane): the fields in their order (0x991eeb..0x991f9d), the two
     * names made from strings */
    Object016cd430(const Name &name);

    virtual ~Object016cd430();

  private:
    int alignFlags;   /* +0x24: "alignFlags", 0 from the constructor */
    int flags;        /* +0x28: "flags", 1 from the constructor */
    int itemType;     /* +0x2c: "itemType", 0 from the constructor */
    Name itemTypeStr; /* +0x30: "itemTypeStr", "Default" from the constructor */
    int unknown34;    /* +0x34: 1 from the constructor */
    int unknown38;    /* +0x38: 0 from the constructor */
    u8 unknown3c[0x4];
    Float4 unknown40;    /* +0x40: (0, 0, 1, 0) from the constructor */
    int aimToArmLowAxis; /* +0x50: "aimToArmLowAxis", 4 from the constructor */
    float aimInfluence;  /* +0x54: "aimInfluence", 1.0 from the constructor */
    int identifier;      /* +0x58: "identifier", 0 from the constructor */
    int subID;           /* +0x5c: "subID", 0 from the constructor */
    int unknown60;       /* +0x60: 1 from the constructor */
    Name name64;         /* +0x64: "jt_AttachA" from the constructor */
    int unknown68;       /* +0x68: 2 from the constructor */
    int unknown6c;       /* +0x6c: 0 from the constructor */
};

static_assert(sizeof(Object016cd430) == 0x70, "PaAttr is registered with 0x70 bytes");

#endif
