/* src/include/tlg_game_object016caee0.h: a handler of arrays of 28-byte
 * elements that holds three items of its own (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CAEE0_H
#define TLG_GAME_OBJECT016CAEE0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016d0298.h"

/* derived name: a 28-byte element of the arrays slot 6 sizes, zeroed when
 * made (FUN_01354a60: two overlapping 16-byte stores of zero at +0 and +0xc);
 * what it holds is not traced */
struct Element01354a60 {
    Element01354a60()
        : unknown0(0), unknown4(0), unknown8(0), unknownc(0), unknown10(0), unknown14(0),
          unknown18(0)
    {
    }

    /* copied word by word, the copy a constructor of its own (slot 4's
     * loop: seven `mov edi, [rax+rdx+n]; mov [rsi+rdx+n], edi` pairs) */
    Element01354a60(const Element01354a60 &other)
        : unknown0(other.unknown0), unknown4(other.unknown4), unknown8(other.unknown8),
          unknownc(other.unknownc), unknown10(other.unknown10), unknown14(other.unknown14),
          unknown18(other.unknown18)
    {
    }

    u32 unknown0;
    u32 unknown4;
    u32 unknown8;
    u32 unknownc;
    u32 unknown10;
    u32 unknown14;
    u32 unknown18;
};

/* derived names: the class of the vtable at 0x16caee0
 * (config/vtables.derived.base.txt; made by FUN_005114e0): three 12-byte
 * items from +0x14, each led by a name (+0x14, +0x20 and +0x2c), their count
 * at +0x10, as Object016d0298's four. Its complete destructor 0x1354780 releases +0x2c, then +0x20, then +0x14,
 * and calls no base; the deleting one 0x1354f30 is the compiler's. Slot 5
 * (FUN_0139edd0) empties an array of 4-byte elements it is given and frees
 * its block (the array's clear with 0; the object itself is not read). The
 * other members are not traced. */
class Object016caee0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({2, 0x1c, 0, 0} from 0x1530290 at 0x514e44), then the other two names
     * cleared (0x514e4c and on), in FUN_005114e0's guarded static 0x57dafd8 */
    Object016caee0() : unknown8(2), unknownC(28), count(0) {}

    virtual ~Object016caee0();
    virtual void slot2(); /* derived name: 0x139ece0; not traced */
    virtual void slot3(); /* derived name: 0x1354940; not traced */
    /* derived name: slot 4, the array it is given made a copy of the other
     * it is given (emptied through the owner its block names) */
    virtual void FUN_01354960(Array05943280<Element01354a60> &array,
                              const Array05943280<Element01354a60> &other);
    virtual void FUN_0139edd0(Array05943280<int> &array); /* derived name: slot 5 */
    /* derived name: slot 6, the count of an array of its elements set (the
     * capacity made the count exactly, each element zeroed) */
    virtual void FUN_01354a60(Array05943280<Element01354a60> &array, unsigned size);
    virtual void slot7(); /* derived name: 0x1354b00; not traced */

    /* slot 8 (FUN_0139eee0, Object016d0298's too): the next item, the count
     * raised */
    virtual Item016d0298 *next(); /* derived name */
    virtual void slot9();         /* derived name: 0x139ef00; not traced */
    virtual void slot10();        /* derived name: 0x139ef00; not traced */

    /* describes one member of the 28-byte element, as Object016d0298::add
     * (FUN_005114e0 at 0x514ea8 to 0x514f07) */
    void add(const Name &name, u8 kind, u8 count, u16 size, u32 offset) /* derived name */
    {
        Item016d0298 *item = next();
        item->name = name;
        item->unknown4 = kind;
        item->unknown5 = count;
        item->unknown6 = size;
        item->unknown8 = offset;
    }

    /* the count, read before the items are filled (0x514e71) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;          /* +0x8 */
    int unknownC;          /* +0xc: 28, an element's size */
    u32 count;             /* +0x10: the items in use */
    Item016d0298 items[3]; /* +0x14 */
};

#endif
