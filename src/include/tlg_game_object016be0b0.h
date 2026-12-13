/* src/include/tlg_game_object016be0b0.h: the class whose vtable is at
 * 0x16be0b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE0B0_H
#define TLG_GAME_OBJECT016BE0B0_H

#include "tlg_game_object016b9108.h"

void FUN_00e81fb0(Object016b9108 *object); /* derived name (leaf_00e81fb0.cpp) */

/* derived names: the class whose vtable is at 0x16be0b0
 * (config/vtables.derived.base.txt), stored by its creator FUN_00e82a30
 * (leaf_00e82a30.cpp) and its destructor FUN_00e825d0 (leaf_00e825d0.cpp): the
 * destructor passes the object to FUN_00e82150 and runs the root class's
 * destructor, inlined (the root's vtable stored, its two names dropped);
 * FUN_00e82660, slot 1, is the deleting one. The destructor is the class's
 * key function, so that file emits the vtable. Its objects take their
 * type's size (the creator). */
/* derived names: the fields from +0x28, a second base: built after the
 * root and before the class's vptr is stored (`mov qword [r12+0x28], 0;
 * mov dword [r12+0x30], 0` before the vptr's store at 0xe82b69); not
 * traced */
struct Base016be0b0 /* derived name */
{
    Base016be0b0() : unknown0(0), unknown8(0) {}

    void *unknown0; /* +0x0 (+0x28 of the class) */
    int unknown8;   /* +0x8 (+0x30) */
};

class Object016be0b0 : public Object016b9108, public Base016be0b0 /* derived name */
{
  public:
    /* inlined in the creator: the root built from the name (0xcb6310), the
     * second base, the vptr, then the object passed to FUN_00e81fb0 */
    Object016be0b0(const Name &name) : Object016b9108(name)
    {
        FUN_00e81fb0(this);
    }

    virtual ~Object016be0b0();
};

#endif
