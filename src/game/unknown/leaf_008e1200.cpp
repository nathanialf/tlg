/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted008e3850.h"

/* FUN_008e1200: the holder's object for the source's object at +0x98 (null
 * without one): the array at +0x1d0 searched from its last element for one
 * carrying that object's name; else an object of the type at 0x581f4d0
 * made under the empty name (FUN_00cbc5a0, mode 0), a reference to it
 * appended to the array (FUN_008e3850, an empty reference for null), one
 * more reference taken for the caller and the name given to it through a
 * copy. Its callers are not traced. */
Counted008e3850 *FUN_008e1200(Holder008e1200 *holder, Source008e1200 *source) /* derived name */
{
    if (!source->object98)
        return 0;
    for (int i = holder->objects1d0.size(); i > 0; --i) {
        Counted008e3850 *object = holder->objects1d0.at(i - 1).get();
        if (object->name24 == source->object98->name)
            return object;
    }
    Counted008e3850 *made =
        static_cast<Counted008e3850 *>(FUN_00cbc5a0(D_5945a38, D_581f4d0, Name(), 0));
    Counted008e3850 *object = holder->add(Ref00503fb0<Counted008e3850>(made));
    addReference(object);
    const Name name = source->object98->name;
    object->name24 = name;
    return object;
}
