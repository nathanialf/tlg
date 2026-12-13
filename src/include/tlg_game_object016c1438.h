/* src/include/tlg_game_object016c1438.h: the class whose vtable is at 0x16c1438 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1438_H
#define TLG_GAME_OBJECT016C1438_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c1438
 * (config/vtables.derived.base.txt, stored by FUN_010be240 FUN_010c1990), over
 * Base016b4560 (its creator FUN_010be240 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_010c1cc0, slot 1, is the deleting destructor. */
class Object016c1438 : public Base016b4560 /* derived name */
{
  public:
    Object016c1438(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1438();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_010be3a0, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
