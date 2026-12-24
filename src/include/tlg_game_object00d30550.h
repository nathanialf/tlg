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
 * the vtable. 0x40 bytes: the registered "RenderResource" (the type at
 * 0x5948890, FUN_00e10cd0 at 0xe1eadf: 0x40 bytes, parent the root, no
 * fields of its own), the list's head 0x5948898 beside it; the registered
 * parent of "StreamBuffer" (Object016baa48), "Texture" and the other render
 * resources. Value00d48670 (tlg_game_object016ba510.h) is a second view of
 * it, made from the same type. */
class Object016ba268;
class Object016b7670; /* tlg_game_object016b7670.h */

/* derived name: the first object of the list the objects below are kept in */
extern Object016ba268 *D_5948898;

class Object016ba268 : public Object016b9108 /* derived name */
{
  public:
    /* the root made under the name, then the object put first in the list
     * at 0x5948898 (0xc9ac2b to 0xc9ac60, inlined in Object016b8b70's
     * constructor: the old first object's link made to point at this one's,
     * the list read again for the next, then the list's head) */
    Object016ba268(const Name &name) : Object016b9108(name)
    {
        if (D_5948898)
            D_5948898->pprev = &next;
        next = D_5948898;
        pprev = &D_5948898;
        D_5948898 = this;
        unknown38 = 0;
    }

    virtual ~Object016ba268();

    /* the object kept for it at +0x38: what each class over it keeps there
     * is over Object016b7670 (a StreamBuffer's Object016b7108, a Texture's
     * Object016b7840); its own accessor casts down to it */
    Object016b7670 *getObject() const /* derived name */
    {
        return unknown38;
    }

    void setObject(Object016b7670 *object) /* derived name */
    {
        unknown38 = object;
    }

    /* derived name: the object handed back to the holder, where the game has
     * one, and forgotten; in line in the destructor (0xd30550), FUN_00d51e60,
     * FUN_00d66530, FUN_00d418a0 (0xd41b96 to 0xd41bb4) and FUN_00d41de0
     * (0xd41f06 to 0xd41f24). Defined in tlg_game_holder0139d9f0.h, which has
     * the holder */
    void releaseObject();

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

    Object016ba268 **pprev;    /* +0x28: the link that points at this object */
    Object016ba268 *next;      /* +0x30: the next object of the list */
    Object016b7670 *unknown38; /* +0x38: handed back to FUN_0139d9f0 */
};

#endif
