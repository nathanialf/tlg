/* src/include/tlg_game_object016d0298.h: a handler of arrays of 12-byte
 * elements that holds four 12-byte items of its own (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D0298_H
#define TLG_GAME_OBJECT016D0298_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: one item, 12 bytes, led by a name. FUN_00bf9780 fills
 * one per member of its 12-byte element (add): the name, then the bytes at
 * +0x4 and +0x5, the half at +0x6 and the word at +0x8 (0xbf9dee to
 * 0xbf9dfc); the four it fills read as a kind (2, 8), a count, a size and
 * the member's offset in the element (0, 2, 4, 8), not traced further. */
struct Item016d0298 /* derived name */
{
    Name name;    /* +0x0 */
    u8 unknown4;  /* +0x4 */
    u8 unknown5;  /* +0x5 */
    u16 unknown6; /* +0x6 */
    u32 unknown8; /* +0x8: slot 2 (FUN_0139ece0) returns it */
};

struct Element016d0298 /* derived name: what the 12 bytes hold is not traced */
{
    u32 unknown0;
    u32 unknown4;
    u32 unknown8;
};

/* derived names: the class of the vtable at 0x16d0298
 * (config/vtables.derived.base.txt; stored by FUN_00bf9780 and
 * FUN_013a05f0), a handler of arrays of 12-byte elements, as the class at
 * 0x16caee0 (leaf_01354780.cpp) is of 4-byte ones: slot 4 (FUN_0139ed10)
 * makes one array a copy of another, slot 6 (FUN_0139ee40) sets an array's
 * count. Slot 5 is the shared emptying FUN_0139edd0. The object holds four
 * items from +0x14 and their count at +0x10 (slot 8, FUN_0139eee0, hands
 * out the next one; slots 9 and 10, FUN_0139ef00, the first). */
class Object016d0298 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({2, 0xc, 0, 0} from 0x1543010 at 0xbf9d2f), then the other three
     * names cleared (0xbf9d37 to 0xbf9d4b), in FUN_00bf9780's guarded static
     * 0x58b7050 */
    Object016d0298() : unknown8(2), unknownC(12), count(0) {}

    /* inline (D45): the base-object destructor FUN_013a05f0 releases the
     * four names, the last first; the complete one FUN_0139ecd0 is its own
     * function, a jump to it; the deleting one FUN_013a06e0 calls it */
    virtual ~Object016d0298() {}

    /* slot 2 (FUN_0139ece0): an item's word at +0x8. The class's key
     * function. */
    virtual int FUN_0139ece0(const Item016d0298 *item) const; /* derived name */
    virtual void slot3(); /* derived name: 0x139ecf0; not traced */
    virtual void
    FUN_0139ed10(Array05943280<Element016d0298> &array,
                 const Array05943280<Element016d0298> &other); /* derived name: slot 4 */
    virtual void slot5(); /* derived name: 0x139edd0; not traced */
    virtual void FUN_0139ee40(Array05943280<Element016d0298> &array,
                              unsigned size); /* derived name: slot 6 */
    virtual void slot7();                     /* derived name: 0x139eed0; not traced */

    /* slot 8 (FUN_0139eee0): the next item, the count raised */
    virtual Item016d0298 *next(); /* derived name */
    virtual void slot9();         /* derived name: 0x139ef00; not traced */
    virtual void slot10();        /* derived name: 0x139ef00; not traced */

    /* describes one member of the 12-byte element: the next item gets the
     * name and the four values (FUN_00bf9780 at 0xbf9d93 to 0xbf9dfc, the
     * name built before the call; FUN_00cd5ca0 does the same on the class at
     * 0x16d1c38, whose slot 8 is the same FUN_0139eee0, at 0xcd5edf) */
    void add(const Name &name, u8 kind, u8 count, u16 size, u32 offset) /* derived name */
    {
        Item016d0298 *item = next();
        item->name = name;
        item->unknown4 = kind;
        item->unknown5 = count;
        item->unknown6 = size;
        item->unknown8 = offset;
    }

    /* the count, read before the items are filled (0xbf9d66) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;          /* +0x8 */
    int unknownC;          /* +0xc: 12, an element's size */
    u32 count;             /* +0x10: the items in use */
    Item016d0298 items[4]; /* +0x14 */
};

#endif
