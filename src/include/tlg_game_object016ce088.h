/* src/include/tlg_game_object016ce088.h: the class whose vtable is at
 * 0x16ce088 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CE088_H
#define TLG_GAME_OBJECT016CE088_H

#include "tlg_types.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_record008e3510.h"

/* derived names: the class of the vtable at 0x16ce088
 * (config/vtables.derived.base.txt; stored by FUN_00a04750 and by its
 * destructor 0x1388780, leaf_01388780.cpp): a message of three names
 * (Object016a7620's, whose vptr the destructor stores once its own member is
 * gone), 0xb0 bytes: an object at +0x18 held by plain pointer and a path's
 * record at +0x20 (Record008e3510), whose destructor runs FUN_01367090 on its
 * references. Made with the pointer and the references empty, the three
 * stored in one 24-byte clear (0xa047c7 to 0xa0482e), the path left as it
 * is; FUN_00a04750 sets both after. */
class Object016ce088 : public Object016a7620 /* derived name */
{
  public:
    Object016ce088(const Name &a, const Name &b, const Name &c) : Object016a7620(a, b, c), other(0)
    {
    }

    /* a copy starts with no references (`mov dword [rbx+8], 0` at
     * 0xa04869) and takes the names, the pointer and the record */
    Object016ce088(const Object016ce088 &message)
        : Object016a7620(message.unknownc, message.unknown10, message.unknown14),
          other(message.other), record(message.record)
    {
    }

    virtual ~Object016ce088();

    Object016b9108 *other; /* +0x18 */
    Record008e3510 record; /* +0x20 */
};

#endif
