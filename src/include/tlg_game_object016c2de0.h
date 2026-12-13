/* src/include/tlg_game_object016c2de0.h: the class whose vtable is at 0x16c2de0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2DE0_H
#define TLG_GAME_OBJECT016C2DE0_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c2de0
 * (config/vtables.derived.base.txt, stored by FUN_0127c1f0 FUN_0127d500), over
 * Base016b4560 (its creator FUN_0127c1f0 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_0127d830, slot 1, is the deleting destructor. */
class Object016c2de0 : public Base016b4560 /* derived name */
{
  public:
    Object016c2de0(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c2de0();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_0127c350, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
