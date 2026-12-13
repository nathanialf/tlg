/* src/include/tlg_game_object016ae7e0.h: the class whose vtable is at
 * 0x16ae7e0, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE7E0_H
#define TLG_GAME_OBJECT016AE7E0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"

class Object016b85e0;

/* derived names: the class whose vtable is at 0x16ae7e0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00818b00 and
 * its complete destructor 0x818d10, its row named for it, D15), derived from
 * Object01343880 (its slots 5 and 6, 0x58a0 and 0x1343880; +0x28, the
 * node slot 7 of 0x16b0658 scans, FUN_008eed30, and +0x30 cleared before
 * the vptr's store, 0x846cae; the creator calls 0xcb6310 on the new object,
 * the destructor ends in Object016b9108's: the vptr 0x16b9118, the names at
 * +0x10 and +0xc). 0x9c bytes of data: the creator allocates 0xa0 and stores
 * +0x98 last, and the class at 0x16ae838 (leaf_008190a0.cpp) keeps a name
 * at +0x9c, in the tail. The classes derived from it tail-call its
 * destructor from their own. Only the members the destructor releases are
 * traced; the creator zeroes +0x28, +0x50 to +0x60 and +0x98, makes the
 * arrays' locks free (+0x7c, +0x94) and stores a constant at +0x30 (0x1537fd0: its +0x3c is 1). Slots 7 and 8
 * (0x818e60, 0x818e90) are not traced. */
class Object016ae7e0 : public Object01343880 /* derived name */
{
  public:
    /* in line in the creator FUN_00818b00 and in the constructor of the
     * class derived from it, 0x846c90: Object01343880's constructor (+0x28
     * and +0x30 cleared before this class's vptr is stored), the four words at +0x30 stored as one constant (0x1537fd0:
     * 0, 0, 0, 1), +0x50 to +0x63 cleared, the arrays made empty, +0x98
     * cleared. +0x24, +0x40 to +0x4f and +0x64 are not stored. The field
     * names from +0x50 are the registration's (GameObjectExt, FUN_001bd010
     * 0x1c169e). */
    Object016ae7e0(const Name &name)
        : Object01343880(name), unknown34(0), unknown3c(1), AliveTimeCount(0.0f), Flags(0),
          Flags_Temp(0), AliveTime(0.0f)
    {
    }

    virtual ~Object016ae7e0(); /* 0x818d10 */

  public:
    /* +0x34: 0 from the constructor (its 16-byte store at +0x30 from
     * 0x1537fd0), set to 1 when slot 7 (FUN_00818e60) first runs */
    int unknown34;

  private:
    Name name38;   /* +0x38: released by the destructor, last of its names */
    int unknown3c; /* +0x3c: 1 from the constructor */
    u8 unknown40[0x10];
    float AliveTimeCount; /* +0x50 */

  public:
    Name Type; /* +0x54: set by the derived classes' constructors */

    /* +0x58 (SubType): the first name released; slot 7 of 0x16b0658 looks
     * it up when it is not the empty one (FUN_008eed30) */
    Name name58;

  private:
    unsigned Flags; /* +0x5c */

  public:
    /* +0x60: zeroed by slot 8 (FUN_00818e90), and by the slot 8 of the
     * class at 0x16aef38 at its end, in line (0x846ace) */
    unsigned Flags_Temp;

  private:
    u8 unknown64[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>>
        held68; /* +0x68 (Attributes): released after +0x80 */
    Array01343a80<Ref00503fb0<Object016b9108>>
        held80;      /* +0x80 (References): the first member released */
    float AliveTime; /* +0x98: zero from the constructor */
};

#endif
