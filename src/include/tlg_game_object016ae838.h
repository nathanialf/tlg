/* src/include/tlg_game_object016ae838.h: the class whose vtable is at
 * 0x16ae838, derived from Object016ae7e0 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE838_H
#define TLG_GAME_OBJECT016AE838_H

#include "tlg_game_name.h"
#include "tlg_game_object016ae7e0.h"

/* derived names: the class of the vtable at 0x16ae838
 * (config/vtables.derived.base.txt; made by FUN_00818ea0), derived from the
 * class whose destructor is 0x818d10 (leaf_00846b00.cpp): two Names at +0x9c
 * and +0xa0. Its complete destructor 0x8190a0 (leaf_008190a0.cpp) releases
 * +0xa0, then +0x9c, then runs the base's as a tail call; the deleting one
 * 0x819140 is the compiler's. Slot 2 is FUN_00cb66f0. The other members are
 * not traced. */
class Object016ae838 : public Object016ae7e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00818ea0 (IndicatorGOExt, D_581b518): the
     * base built from the name, the vptr, the two names empty (one quadword
     * store at +0x9c), then bit 0 of the root's flags at +0x16 set
     * (0x81904b to 0x81906a) */
    Object016ae838(const Name &name) : Object016ae7e0(name)
    {
        flags16 |= 1;
    }

    virtual ~Object016ae838();

  protected:
    /* +0x9c: the name of the generators slot 8 of the class below signals.
     * The registration of IndicatorGOExt (0xb0 bytes, FUN_001bd010 0x1c1d87)
     * has Names ExtraAttributes at +0x9c and ExtraReferences at +0xa0: the
     * same layout, not tied to this vtable */
    Name unknown9c;
    Name unknowna0;    /* +0xa0 */
    u8 unknowna4[0xc]; /* to 0xb0 (`mov edi, 0xb0` in FUN_00818ea0; IndicatorGOExt) */
};

/* derived names: the class of the vtable at 0x16b4e18
 * (config/vtables.derived.base.txt), made by the factory FUN_00b1b9f0 (0xb0
 * bytes), derived from Object016ae838: slots 7 and 8 are its own (0xb1bd30,
 * 0xb1bd40), the rest Object016ae838's. Its destructor's body is empty; its
 * complete destructor 0xb1bbf0 holds Object016ae838's inlined (the base's
 * vptr store, its two names, then 0x818d10 as a tail call). */
class Object016b4e18 : public Object016ae838 /* derived name */
{
  public:
    /* inlined in the factory FUN_00b1b9f0 (D_5832a80): Object016ae838's
     * constructor, then this vptr (0xb1bbb0) */
    Object016b4e18(const Name &name) : Object016ae838(name) {}

    virtual ~Object016b4e18();
    /* slot 8, FUN_00b1bd40 (leaf_00b1bd40.cpp) */
    virtual void slot8(); /* derived name */
};

#endif
