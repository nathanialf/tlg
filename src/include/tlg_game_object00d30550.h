/* src/include/tlg_game_object00d30550.h: the class whose destructor is
 * 0xd30550, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00D30550_H
#define TLG_GAME_OBJECT00D30550_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ba268
 * (config/vtables.derived.base.txt: its slots the destructors 0xd30550 and
 * 0xd30630, then Object016b9108's), a root object kept in a list through
 * its link at +0x28 (the link that points at it, then the next object) and
 * holding at +0x38 an object it hands back to the holder at +0x48 of the
 * one at 0x5938c40 (FUN_0139d9f0, as FUN_00d66530 does). The classes derived
 * from it tail-call its destructor from their own (the files that include
 * this header); the destructor is defined in leaf_00d30550.cpp, which emits
 * the vtable. 0x40 bytes. */
class Object016ba268 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ba268();

  protected:
    /* the object taken out of its list: the next one's link pointed at
     * this one's, the link that pointed at this one at the next, both
     * cleared (0xd30589 to 0xd305b7, one 16-byte store of zero) */
    void unlink() /* derived name */
    {
        if (next)
            next->pprev = pprev;
        if (pprev)
            *pprev = next;
        pprev = 0;
        next = 0;
    }

    Object016ba268 **pprev; /* +0x28: the link that points at this object */
    Object016ba268 *next;   /* +0x30: the next object of the list */
    void *unknown38;        /* +0x38: handed back to FUN_0139d9f0 */
};

#endif
