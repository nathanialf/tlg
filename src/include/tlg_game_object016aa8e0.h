/* src/include/tlg_game_object016aa8e0.h: the class whose vtable is at 0x16aa8e0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA8E0_H
#define TLG_GAME_OBJECT016AA8E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01353b30.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_vector.h"

/* derived name: the class of the references the part below holds
 * (FUN_004fef10's array). Not traced. */
class Value004fef10 : public Object016b9108 /* derived name */
{
};

/* derived names: the part at +0x2f0 of Object016aa8e0, 0x90 bytes: two
 * vectors set by the constructor, the rest by reset(), which the
 * constructor runs and FUN_004f52d0 inlines too (0x4f63f5: its array
 * emptied out of line, FUN_004fef10). VECTOR_W is the copy of the unit
 * that builds it (func_004fe0b0.cpp, 0x57d9ae0). The fields are not
 * traced. */
struct Part004f3ad0 /* derived name */
{
    Part004f3ad0()
        : unknown0(0.0f, 0.0f, 0.0f, 0.0f), unknown10(VECTOR_W), unknown40(0.0f, 0.0f, 0.0f, 0.0f),
          unknown60(0.0f, 0.0f, 0.0f, 0.0f)
    {
        reset();
    }

    /* every field back to its first value: the zero stores from +0x20 and
     * from +0x40 merge into one store each (`vmovups [r12+9]` over +0x49) */
    void reset() /* derived name */
    {
        unknown0.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown10 = VECTOR_W;
        unknown20 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown30 = false;
        unknown40.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown50 = 0;
        unknown54 = 0;
        unknown58 = false;
        unknown60.set(0.0f, 0.0f, 0.0f, 0.0f);
        references.clear();
        unknown88 = 0;
    }

    Float4A unknown0;  /* +0x0: zeroed lane by lane, as +0x40 and +0x60 */
    Vector4 unknown10; /* +0x10 */
    Float4 unknown20;
    bool unknown30;
    Float4A unknown40;
    int unknown50;
    int unknown54;
    bool unknown58;
    Float4A unknown60;
    RefArray0134f620<Value004fef10> references; /* +0x70 */
    int unknown88;
};

/* derived names: the class whose vtable is at 0x16aa8e0
 * (config/vtables.derived.base.txt, stored by FUN_004f3ad0 FUN_004f3df0), 0x550 bytes
 * (`mov edi, 0x550` before operator new in its creator FUN_004f3970),
 * derived from Object016aaa40 (its destructor, like Object016aa6e0's, calls
 * FUN_00502f90 first and ends in that class's, `jmp 0x500bf0`; its
 * constructor calls that class's first, 0x4f3ae4). The field names are the
 * type registration's (the records before the creator's registration):
 * "turnSpeedRatio", "param_FallOkHeight", "param_HillClimingAngle",
 * "param_LiveryPower", "baseMotionRatio", "bUseRideTrico", "bUseShockBall",
 * "specialAiMode", "bDbgPadControl", "enableDebugDisp"; the rest are typed
 * from the constructor's stores and the destructor's releases. The
 * destructor is the class's key function (leaf_004f3df0.cpp), so that unit
 * emits the vtable and the destructors. */
class Object016aa8e0 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa8e0(const Name &name); /* FUN_004f3ad0 */
    virtual ~Object016aa8e0();
    /* slot 8 (its pointer at 0x16aa930): FUN_004f46c0 (leaf_004f46c0.cpp) */
    virtual void slot8(); /* derived name */
    /* slot 21 (its pointer at 0x16aa998): FUN_004f4b80 (leaf_004f4b80.cpp) */
    virtual void slot21(); /* derived name */
    /* slot 25 (its pointer at 0x16aa9b8): FUN_004f4740 (leaf_004f4740.cpp) */
    virtual void slot25(Message016aaa40 *const *message); /* derived name */
    /* the node's wind object for "bUseShockBall" (leaf_004f4da0.cpp) */
    void FUN_004f4da0(); /* derived name */

  private:
    float turnSpeedRatio;         /* +0x1a0 */
    float param_FallOkHeight;     /* +0x1a4 */
    float param_HillClimingAngle; /* +0x1a8 */
    float param_LiveryPower;      /* +0x1ac */
    /* +0x1b0, +0x200: five pairs, read together (0x4f428a to 0x4f434b); the
     * constructor makes the first of each zero and the second VECTOR_W */
    Vector4 positions1b0[5];             /* derived name */
    Vector4 rotations200[5];             /* derived name */
    Ref00503fb0<Object016b9108> held250; /* +0x250 */
    Array01343a80<Name> names258;        /* +0x258 */
    float baseMotionRatio;               /* +0x270 */
    bool unknown274;
    Vector4 unknown280;                  /* +0x280: cleared by slot 26 */
    Vector4 unknown290;                  /* +0x290: set to VECTOR_W by slot 26 */
    Vector4 unknown2a0;                  /* +0x2a0: the same */
    Ref00503fb0<Object016b9108> held2b0; /* +0x2b0 */
    Ref00503fb0<Object016b9108> held2b8; /* +0x2b8 */
    Array01343a80<u32> values2c0;        /* +0x2c0: elements not traced */
    Array01343a80<u32> values2d8;        /* +0x2d8: elements not traced */
    Part004f3ad0 part2f0;                /* +0x2f0 */
    int unknown380;
    float unknown384;
    int bUseRideTrico; /* +0x388 */
    int bUseShockBall; /* +0x38c */
    bool unknown390;
    Object016cae48 member3a0; /* +0x3a0 */
    Vector4 unknown4e0;
    Vector4 unknown4f0;
    Vector4 unknown500;
    bool unknown510;
    u8 unknown511[0x1f];
    int unknown530;
    int unknown534;
    Name specialAiMode;  /* +0x538 */
    int bDbgPadControl;  /* +0x53c */
    int enableDebugDisp; /* +0x540 */
};

#endif
