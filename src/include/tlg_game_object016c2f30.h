/* src/include/tlg_game_object016c2f30.h: the class whose vtable is at 0x16c2f30 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2F30_H
#define TLG_GAME_OBJECT016C2F30_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c2f30
 * (config/vtables.derived.base.txt, stored by FUN_0128f3d0 FUN_01292990), over
 * Base016b4560 (its creator FUN_0128f3d0 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_01292cc0, slot 1, is the deleting destructor. */
class Object016c2f30 : public Base016b4560 /* derived name */
{
  public:
    Object016c2f30(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c2f30();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_0128f530, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
