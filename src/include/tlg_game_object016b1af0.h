/* src/include/tlg_game_object016b1af0.h: the class whose vtable is at
 * 0x16b1af0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1AF0_H
#define TLG_GAME_OBJECT016B1AF0_H

#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b1af0
 * (config/vtables.derived.base.txt, stored by FUN_00a02870 FUN_00a033c0
 * FUN_00a034e0), derived from Object01343880: slots 5, 7 and 8 override
 * the base's (FUN_00a035f0, FUN_00a03660, FUN_00a03680; declared, their
 * bodies are not members yet). 0x60 bytes (`mov edi,
 * 0x60` before operator new in the creator): the type FUN_00a029f0 registers
 * as "ForceFieldProbe" (parent EntityExt; regs.txt), the fields it
 * registers under their names. FUN_00a092d0 reads them (0xa0e3d7 to
 * 0xa0eac8). */
class Object016b1af0 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, 0 and 1.0 from
     * +0x34 in one `movabs`, the offset's four lanes cleared in one 16-byte
     * store at +0x40, `mov qword [r15+0x50], 0` */
    Object016b1af0(const Name &name)
        : Object01343880(name), flags(0), forceScale(1.0f), forceOffset(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    virtual ~Object016b1af0();
    /* slot 5, FUN_00a035f0: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual int FUN_000058a0(Object016b85e0 *node);
    /* slot 7, FUN_00a03660: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual void FUN_001af750();
    /* slot 8, FUN_00a03680: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual void slot8();

    int flags;          /* +0x34: "flags": with bit 0 no field acts on it (0xa0e3db) */
    float forceScale;   /* +0x38: "forceScale" */
    u8 unknown3c[0x4];  /* +0x3c: not stored by the constructor */
    Float4 forceOffset; /* +0x40: "forceOffset", in the node's space (0xa0eabc) */
    /* +0x50: the node's body (FUN_009f5540 keeps it, 0xa0e3f1), empty from
     * the constructor, released by the destructor */
    Ref00503fb0<Object016b9108> held50;
    u8 unknown58[0x8];
};

/* derived name: the complete destructor FUN_00a033c0: the body is empty; the
 * members are released, last first, then the base's destructor is inlined.
 * FUN_00a034e0, slot 1, is the deleting one and holds this one inlined.
 * Defined here, so the unit that creates the object (leaf_00a02870.cpp)
 * emits the vtable and both destructors. */
inline Object016b1af0::~Object016b1af0() {}

#endif
