/* src/include/tlg_game_object016c3498.h: the class whose vtable is at 0x16c3498 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3498_H
#define TLG_GAME_OBJECT016C3498_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c3498
 * (config/vtables.derived.base.txt, stored by FUN_012ca0b0 FUN_012cd800), over
 * Base016b4560 (its creator FUN_012ca0b0 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_012cdb30, slot 1, is the deleting destructor. */
class Object016c3498 : public Base016b4560 /* derived name */
{
  public:
    Object016c3498(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c3498();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_012ca210, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
