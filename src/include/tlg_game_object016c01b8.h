/* src/include/tlg_game_object016c01b8.h: the class whose vtable is at 0x16c01b8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C01B8_H
#define TLG_GAME_OBJECT016C01B8_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c01b8
 * (config/vtables.derived.base.txt, stored by FUN_00fc5520 FUN_00fc5a20), over
 * Base016b4560 (its creator FUN_00fc5520 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_00fc5d50, slot 1, is the deleting destructor. */
class Object016c01b8 : public Base016b4560 /* derived name */
{
  public:
    Object016c01b8(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c01b8();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00fc5680, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
