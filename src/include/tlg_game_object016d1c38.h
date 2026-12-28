/* src/include/tlg_game_object016d1c38.h: a handler of arrays of the ledges' 40-byte records that holds four
 * 12-byte items of its own (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D1C38_H
#define TLG_GAME_OBJECT016D1C38_H

#include "tlg_game_name.h"
#include "tlg_game_object016d0298.h"
#include "tlg_game_recordlayout.h"

/* derived names: the class of the vtable at 0x16d1c38
 * (config/vtables.derived.base.txt; stored by FUN_00cd5ca0 and
 * FUN_013af5c0), a handler of arrays as the class at 0x16d0298
 * (tlg_game_object016d0298.h) is, with which it shares slots 2, 5, 8, 9 and 10: the
 * object holds four items of 12 bytes from +0x14, each led by a name, and their
 * count at +0x10 (slot 8, FUN_0139eee0, hands out the next one). */
class Object016d1c38 : public RecordLayout /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store ({2, 0x28, 0, 0} from
     * 0x1544de0 at 0xcd5e50), then the other three names cleared (0xcd5e83 to 0xcd5e97) */
    Object016d1c38() : RecordLayout(2, 40) {}

    /* inline (D45): the base-object destructor FUN_013af5c0 releases the four names, the last
     * first; the complete one FUN_013af250 is its own function, a jump to it; the deleting one is
     * FUN_013af6b0 */
    virtual ~Object016d1c38() {}

    /* slot 3 (FUN_013af260): the class's key function */
    virtual void print(const void *records, int index, String01331840 *text);
    virtual void slot4(); /* derived name: 0x13af280; not traced */
    virtual void slot6(); /* derived name: 0x13af390; not traced */
    virtual void slot7(); /* derived name: 0x13af450; not traced */

    /* describes one member of the record, as Object016d0298's (0xcd5ebf to 0xcd5f7a and three times more) */
    void add(const Name &name, u8 kind, u8 count, u16 size, u32 offset) /* derived name */
    {
        Item016d0298 *item = next();
        item->name = name;
        item->unknown4 = kind;
        item->unknown5 = count;
        item->unknown6 = size;
        item->unknown8 = offset;
    }

    /* the count, read before the items are filled (0xcd5eb2) */
    unsigned size() const /* derived name */
    {
        return fieldCount;
    }

  private:
    Item016d0298 items[4]; /* +0x14 */
};

#endif
