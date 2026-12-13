/* src/include/tlg_game_object016cac70.h: the class of the vtable at
 * 0x16cac70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CAC70_H
#define TLG_GAME_OBJECT016CAC70_H

#include "tlg_types.h"
#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cac70
 * (config/vtables.derived.base.txt, stored by FUN_004080d0): two words at
 * +0x8 (0 and 4 from the constructor), a list of 10 named values from +0x14,
 * its count at +0x10, held in a NamedValueList013883d0; its slot 2 is
 * FUN_013883d0's append. One instance is static, at 0x5818f50, built by
 * FUN_007b1580 (the vtable, then the words and the list's count and first
 * name in one 16-byte store, then the other nine names emptied). */
class Object016cac70 /* derived name */
{
  public:
    Object016cac70() : unknown8(0), unknownC(4) {}

    virtual ~Object016cac70();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x408e2b in FUN_004080d0) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    u32 unknown8;                    /* +0x8 */
    u32 unknownC;                    /* +0xc */
    NamedValueList013883d0<10> list; /* +0x10 */
};

#endif
