/* src/include/tlg_game_object0139d760.h: the class whose destructor is
 * 0x139d760, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT0139D760_H
#define TLG_GAME_OBJECT0139D760_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16bab08
 * (config/vtables.derived.base.txt, stored by FUN_00b7d020 FUN_00d70ae0
 * FUN_00d88310 FUN_0139d760): the type FUN_00d70d10 registers as
 * "WindRecvExt" (0x598a008, 0xf0 bytes, parent EntityExt; regs.txt), over
 * Object01343880 (slots 5 and 6 are that class's, 0x58a0 and 0x1343880;
 * slots 7 and 8 its own, 0xd72f40 and 0xd731c0), its registered fields at
 * their offsets and kinds (1 an int, 4 a float, 5 two floats, 7 four, 10 a
 * list of names, 12 a reference). Its complete destructor is 0x139d760
 * (leaf_0139d760.cpp; the row is named for the address, the symbol for the
 * vtable). The classes derived from it tail-call that destructor from their
 * own (the files that include this header). */
class Object016bab08 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creators FUN_00d70ae0, FUN_00b7d020 and FUN_00d88310
     * (0xd70bed to 0xd70cc6): the flags 0x800, the position (0, 0, 0, 1),
     * the directions zero, the strength's limit -1, the force's interpolation
     * 0.1 and 1, the scales 1, the list empty, the references null */
    Object016bab08(const Name &name)
        : Object01343880(name), flags(0x800), pos(0.0f, 0.0f, 0.0f, 1.0f), radius(0.0f),
          direction(0.0f, 0.0f, 0.0f, 0.0f), rawDirection(0.0f, 0.0f, 0.0f, 0.0f), strength(0.0f),
          maxStrength(-1.0f), force(0.0f), forceInterp{0.1f, 1.0f}, forceScale(1.0f),
          forceMax(1.0f), unknown9c(0), selfWind(1.0f), unknownE8(0)
    {
    }

    virtual ~Object016bab08();

    /* slot 7: FUN_00d72f40, not traced (its body not written) */
    virtual void FUN_001af750();

    /* slot 8: FUN_00d731c0 (leaf_00d731c0.cpp, written over a view) */
    virtual void slot8(); /* derived name */

    /* derived names: the wind's direction and its strength as another object reads them: each read
     * marks the receiver as in use. In line in FUN_00728510 (0x7287cb and 0x7287ff); the direction
     * so in FUN_004315b0 (0x437943), the strength there (0x43735c) and in FUN_00742080 (0x74ca14) */
    Float4 readDirection()
    {
        flags |= 0x40000;
        return direction;
    }

    float readStrength()
    {
        flags |= 0x40000;
        return strength;
    }

    int flags;            /* +0x34: "Flags" */
    u8 unknown38[0x8];    /* +0x38: not stored by the constructor */
    Float4 pos;           /* +0x40: "Pos" */
    float radius;         /* +0x50: "Radius" */
    u8 unknown54[0xc];    /* +0x54: not stored by the constructor */
    Float4 direction;     /* +0x60: "Direction" */
    Float4 rawDirection;  /* +0x70: "RawDirection" */
    float strength;       /* +0x80: "Strength" */
    float maxStrength;    /* +0x84: "MaxStrength" */
    float force;          /* +0x88: "Force" */
    float forceInterp[2]; /* +0x8c: "ForceInterp" */
    float forceScale;     /* +0x94: "ForceScale" */
    float forceMax;       /* +0x98: "ForceMax" */
    int unknown9c;        /* +0x9c */
    u8 unknownA0[0x10];   /* +0xa0: not stored by the constructor */
    float selfWind;       /* +0xb0: "SelfWind" */
    u8 unknownB4[0x4];    /* +0xb4: not stored by the constructor */
    /* +0xb8: "IgnoreList", with its lock at +0xcc; the destructor releases
     * the names first to last (`inc ebx; cmp ebx, eax; jb`) and gives the
     * block back */
    Array01343a80<Name> names;
    /* +0xd0 ("WaterDepthSrc") and +0xd8: counted references, released by
     * the destructor (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`,
     * the count dropped) */
    Ref00503fb0<Object016b9108> heldD0;
    Ref00503fb0<Object016b9108> heldD8;
    Name nameE0;     /* +0xe0: released by the destructor first */
    void *unknownE8; /* +0xe8 */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x598a008]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_598a008;

#endif
