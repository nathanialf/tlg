/* src/include/tlg_game_object016a98a8.h: the class whose vtable is at 0x16a98a8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A98A8_H
#define TLG_GAME_OBJECT016A98A8_H

#include <float.h>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_names0134f760.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016c7810.h"
#include "tlg_game_value004af700.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the two values a record copies from the object at +0x578
 * of Object016a96d0 (slot 11 of Object016a98a8: 0x2c bytes from its +0x24
 * and 0x1c bytes from its +0x50, 0x428493 to 0x4284ca) */
struct Value00427cc0_78 { /* derived name */

    Value00427cc0_78()
        : unknown0(1.0f), unknown4(0.0f), unknown8(1.0f), unknownc(1.0f), unknown10(0.0f),
          unknown14(0.0f), unknown18(3.0f), unknown1c(0.0f), unknown20(3.0f), unknown24(0.0f),
          unknown28(0)
    {
    }

    float unknown0;  /* +0x0: 1.0 from the constructor */
    float unknown4;  /* +0x4: 0.0 from the constructor */
    float unknown8;  /* +0x8: 1.0 from the constructor */
    float unknownc;  /* +0xc: 1.0 from the constructor */
    float unknown10; /* +0x10: 0.0 from the constructor */
    float unknown14; /* +0x14: 0.0 from the constructor */
    float unknown18; /* +0x18: 3.0 from the constructor */
    float unknown1c; /* +0x1c: 0.0 from the constructor */
    float unknown20; /* +0x20: 3.0 from the constructor */
    float unknown24; /* +0x24: 0.0 from the constructor */
    int unknown28;   /* +0x28: 0 from the constructor (an int: no four floats in a row
                      * from +0x18 are stored as one vector in the creator, 0x423595) */
};

struct Value00427cc0_a4 { /* derived name */

    Value00427cc0_a4()
        : unknown0(1.0f), unknown4(0.0f), unknown8(1.0f), unknownc(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    float unknown0;  /* +0x0: 1.0 from the constructor */
    float unknown4;  /* +0x4: 0.0 from the constructor */
    float unknown8;  /* +0x8: 1.0 from the constructor */
    Float4 unknownc; /* +0xc: zero from the constructor */
};

/* derived names: one of the two records of Object016a98a8, 0x110 bytes: a
 * set of five names (Names0134f760, its destructor out of line) and three
 * names further on, released by the implicit destructor from the last. The
 * constructor (inlined in the creator FUN_004233f0, 0x423569 to 0x4235e3 for
 * the first, 0x4235f7 to 0x423677 for the second) clears the set, sets the
 * floats from +0x78 and clears the names; the members from +0xc4 to +0x103
 * are set by the class's constructor in the first record only. */
struct Record00427cc0 { /* derived name */

    Record00427cc0() : names() {}

    /* the members from +0xc0: the names the second record's are registered
     * under (FUN_00423720, +0x220 to +0x260 of PlayerAi2SensorExt) */

    Names0134f760 names;            /* +0x0: cleared whole (`vmovups ymm` x4 from +0x0) */
    Value00427cc0_78 unknown78;     /* +0x78 */
    Value00427cc0_a4 unknowna4;     /* +0xa4 */
    Name approachDummyTargetName;   /* +0xc0 */
    float possibleApproachDistance; /* +0xc4 */
    Name possibleApproachSubType;   /* +0xc8 */
    /* +0xd0: a vector with an assignment of its own, as a path's point
     * (slot 10 copies it apart from the values around it, `vmovaps` at
     * 0x4281c6). VECTOR_W (func_004294d0.cpp's, 0x57d4500) from the class's
     * constructor and slot 9 */
    PathVector0051e210 approachOrAttachingDirection;
    float approachOrAttachingHeight;             /* +0xe0 */
    float approachOrAttachingDistance;           /* +0xe4 */
    float approachOrAttachingHeightByLiftPa;     /* +0xe8 */
    float approachOrAttachingBaseHeightByLiftPa; /* +0xec */
    float approachOrAttachingAngle;              /* +0xf0 */
    float approachOrAttachingAngleToHit;         /* +0xf4 */
    Name approachOrAttachingSubType;             /* +0xf8 */
    int approachOrAttachingRigidBodyType;        /* +0xfc */
    int approachOrAttachingActiveConstraint; /* +0x100: the last one slot 10 copies (0x42825d) */
};

/* derived names: the class whose vtable is at 0x16a98a8
 * (config/vtables.derived.base.txt, stored by its creator FUN_004233f0 and
 * its destructor FUN_00427cc0), derived from Object016c78d0 (the destructor
 * ends with a jump to that class's, FUN_007b1d50). 0x270 bytes (`mov edi,
 * 0x270` before operator new in the creator); the executable registers it
 * as "PlayerAi2SensorExt" (type record 0x57d44f0, parent SensorExt,
 * FUN_00423720). Two records of 0x110 bytes from +0x50, torn down by the
 * destructor from the last: the first is a second base (not polymorphic),
 * built before the class's vptr is stored (0x4235ed, between the two
 * records' stores), the second a member. The destructor is the class's key function
 * (leaf_00427cc0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016a98a8 : public Object016c78d0, public Record00427cc0 /* derived name */
{
  public:
    /* inlined in the creator FUN_004233f0 and defined with it in the unit
     * whose VECTOR_W it copies (func_004294d0.cpp, 0x57d4500: eight bytes at
     * a time, 0x423562 and 0x4235f0): SensorExt's constructor, the two
     * records, the vptr, then the first record's members from +0xc4 */
    Object016a98a8(const Name &name);

    virtual ~Object016a98a8();

    /* slot 9 (0x427e80, func_004294d0.cpp): the first record's members
     * from +0xc0 put back as the constructor leaves them, its names
     * released */
    virtual void slot9(); /* derived name */
    /* slot 10 (0x427fb0, leaf_00427fb0.cpp): the first record copied to the
     * second unless the rate is none */
    virtual void slot10(float rate); /* derived name */
    virtual void slot11(float rate); /* derived name; 0x4282a0: not traced */
    /* slot 12 (0x429090): waits until no thread holds the lock */
    virtual void slot12(); /* derived name */

    /* +0x160: the second record, copied from the first by slots 10 and 11;
     * the one the class registers, its names' first field
     * "attachingInterestName" at +0x160 (FUN_00aba730 reads two of them) */
    Record00427cc0 record160;
};

#endif
