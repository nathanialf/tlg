/* src/include/tlg_game_object016ce938.h: a class holding a fixed list of 51
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CE938_H
#define TLG_GAME_OBJECT016CE938_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16ce938
 * (config/vtables.derived.base.txt, stored by FUN_00ad9d20): two ints at
 * +0x8, a list of 51 named values from +0x14, its count at +0x10, held in a
 * NamedValueList013883d0; its slot 2 is FUN_013883d0's append. The other
 * fields are not traced. */
class Object016ce938 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x153fad0 at 0xad9edc), then the other fifty names
     * cleared (0xad9ee4 to 0xada0ce), in FUN_00ad9d20's guarded static
     * 0x582d9a8 */
    Object016ce938() : unknown8(0), unknownC(4) {}

    /* the complete destructor FUN_0138e730 (the body empty, the names
     * released from the last entry down, in a loop); FUN_0138e7b0, slot 1,
     * is the deleting one. The class's key function. */
    virtual ~Object016ce938();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* slots 3 to 5, in the order of the other tables of names (Object016ce490,
     * tlg_game_name.h); slot 5 gives an index its name's string, or the text
     * handed for one out of range (0x7d8b5c: "<ERROR>") */
    virtual const Name *entry(int index) const;                      /* derived name */
    virtual int value(int index) const;                              /* derived name */
    virtual const char *name(int index, const char *fallback) const; /* derived name */
    /* slot 6, as the other tables of names declare it: the int of the name whose string is
     * handed (called by FUN_00719c40 at 0x71b7a9, `call [rax + 0x30]`, with a marker's argument's
     * string). Its body is NOT read */
    virtual int find(const char *string) const; /* derived name */

    /* the count, read before the list is filled (0xada0e9) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<51> list; /* +0x10 */
};

#endif
