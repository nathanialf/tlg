/* src/include/tlg_game_rdnode.h: RdNode, a node of the ragdoll (game
 * region; docs/TARGETS.md). The executable registers the type as "RdNode"
 * (0x59473c0, 0x350 bytes, parent "Entity", which is Object016b85e0; 0xe4abda
 * in FUN_00e10cd0); its creator is FUN_00d0daf0 and its vtable is at 0x16d2118
 * (config/vtables.derived.base.txt). The class's name and the field names
 * from active to rdNodeFlags are the registration's; every other name here
 * is derived. */
#ifndef TLG_GAME_RDNODE_H
#define TLG_GAME_RDNODE_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a block of parameters the class below holds twice, at
 * +0x260 and +0x2e0, each set alike by its creator (0xd0dc6c to 0xd0dcc2,
 * 0xd0dcdc to 0xd0dd3a); 0x50 bytes. The four floats at +0x2c are a copy
 * of FLOAT4_ONE and the floats at +0x3c and +0x48 of FLOAT_ONE, as
 * FUN_005a8340 copies them: integer stores, which keep the three -1.0 before
 * them and the two floats between them out of any vector (0xd0dc7e to
 * 0xd0dcc2: each a dword store, the copy one 16-byte store). Not traced
 * further. */
struct Limits016d2118 { /* derived name */

    Limits016d2118()
        : unknown0(1.0f, 1.0f, 0.99f, 200.0f), unknown10(100.0f), unknown20{-1.0f, -1.0f, -1.0f},
          unknown2c(FLOAT4_ONE), unknown3c(FLOAT_ONE), unknown40(0.2f), unknown44(0.3f),
          unknown48(FLOAT_ONE)
    {
    }

    Float4 unknown0;
    float unknown10;
    u8 unknown14[0xc];
    float unknown20[3];
    Float4 unknown2c;
    float unknown3c;
    float unknown40;
    float unknown44;
    float unknown48;
    u8 unknown4c[0x4];
};

/* a node of the ragdoll (the elements of Ragdoll's RdNode array,
 * tlg_game_object016d2178.h) */
class RdNode : public Object016b85e0
{
  public:
    /* inlined in the creator FUN_00d0daf0: the base's constructor 0xc55320
     * a call, the vptr, the members in their order, then bit 1 of the
     * node's +0x24 set (0xd0dbfd to 0xd0dd67) */
    RdNode(const Name &name)
        : Object016b85e0(name), active(1), unknown240(-1), stiffness(1.0f), damping(0.5f),
          rdNodeFlags(0), unknown250(), unknown25c(0), unknown2b0(0.0f, 0.0f, 0.0f, 1.0f),
          unknown2c0(0.0f, 0.0f, 0.0f, 1.0f), unknown2d0(), unknown330(0), unknown334(0),
          unknown338(0.0f, 1.0f, 0.0f, 0.0f), unknown348(0), unknown34c(1.0f)
    {
        unknown24 |= 2;
    }

    virtual ~RdNode();

    /* the names from active to rdNodeFlags are the type registration's
     * ("RdNode", 0x59473c0, 0x350 bytes: regs.txt); the others not traced */
    int active;               /* +0x238 */
    Name boneName;            /* +0x23c */
    int unknown240;           /* +0x240: -1 from the creator */
    float stiffness;          /* +0x244 */
    float damping;            /* +0x248 */
    u32 rdNodeFlags;          /* +0x24c */
    u32 unknown250[3];        /* +0x250: zero from the creator */
    int unknown25c;           /* +0x25c: zero from the creator */
    Limits016d2118 limits260; /* +0x260 */
    Float4 unknown2b0;        /* +0x2b0: (0, 0, 0, 1) from the creator */
    Float4 unknown2c0;        /* +0x2c0: (0, 0, 0, 1) from the creator */
    u32 unknown2d0[4];        /* +0x2d0: zero from the creator */
    Limits016d2118 limits2e0; /* +0x2e0 */
    int unknown330;           /* +0x330: zero from the creator */
    int unknown334;           /* +0x334: zero from the creator */
    Float4 unknown338;        /* +0x338: (0, 1, 0, 0) from the creator */
    int unknown348;           /* +0x348: zero from the creator */
    float unknown34c;         /* +0x34c: 1.0 from the creator */
};

#endif
