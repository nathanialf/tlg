/* src/include/tlg_game_object016aa6e0.h: the class whose vtable is at
 * 0x16aa6e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA6E0_H
#define TLG_GAME_OBJECT016AA6E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_vector.h"

/* derived names: the class whose vtable is at 0x16aa6e0
 * (config/vtables.derived.base.txt, stored by its creator FUN_004e7e20 and its
 * destructor FUN_004e8070), derived from Object016aaa40 (the creator calls
 * that class's constructor FUN_00500940). 0x250 bytes (`mov edi, 0x250`
 * before operator new in the creator). Its fields are traced where the
 * destructor tears them down; the creator's stores from +0x1cc on are not.
 * The destructor is the class's key function (leaf_004e8070.cpp), so that
 * unit emits the vtable and the destructors. */
class Object016aa6e0 : public Object016aaa40 /* derived name */
{
  public:
    /* inlined in its creator FUN_004e7e20 (func_004eb0a0.cpp, the unit whose
     * copy of VECTOR_W it reads at 0x57d9490) */
    Object016aa6e0(const Name &name);
    virtual ~Object016aa6e0();
    /* slot 8 (its pointer at 0x16aa730): FUN_004e82d0 (leaf_004e82d0.cpp) */
    virtual void slot8(); /* derived name */
    /* slot 25: FUN_004e82e0 (leaf_004e82d0.cpp) */
    virtual void slot25(Message016aaa40 *const *message); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held1a0; /* +0x1a0: empty from the creator */
    Array01343a80<Name> names1a8;        /* +0x1a8: empty from the creator */
    Name name1c0;                        /* +0x1c0 */
    Name name1c4;                        /* +0x1c4 */
    /* the rest from the creator's stores (0x4e7f3b to 0x4e801b); the names
     * are the type registration's (regs.txt, CrabAi2Ext at 0x57d9480) */
    int directLeadWorkEdgeIndex; /* +0x1c8: not stored by the creator */
    int unknown1cc;              /* +0x1cc: zero from the creator */
    int unknown1d0;              /* +0x1d0: zero from the creator */
    float unknown1d4[4]; /* +0x1d4: (0.5, 0.1, 0, 0) from the creator, one unaligned store */
    u8 unknown1e4[0xc];
    int unknown1f0;   /* +0x1f0: zero from the creator */
    float unknown1f4; /* +0x1f4: 1.0 from the creator */
    u8 unknown1f8[0x8];
    Vector4 unknown200; /* +0x200: VECTOR_W from the creator */
    Vector4 unknown210; /* +0x210: zero from the creator */
    Vector4 unknown220; /* +0x220: VECTOR_W from the creator */
    bool unknown230;    /* +0x230: false from the creator */
    bool unknown231;    /* +0x231: false from the creator */
    u8 unknown232[0xe];
    float baseMotionRatio; /* +0x240: 1.0 from the creator */
    float turnSpeedRatio;  /* +0x244: 1.0 from the creator */
    int enableDebugDisp;   /* +0x248: zero from the creator */
    u8 unknown24c[0x4];
};

#endif
