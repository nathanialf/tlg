/* src/include/tlg_game_object016c0d98.h: the class whose vtable is at 0x16c0d98 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C0D98_H
#define TLG_GAME_OBJECT016C0D98_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c0d98
 * (config/vtables.derived.base.txt, stored by FUN_01023270 FUN_01024c20), over
 * Base016b4560 (its creator FUN_01023270 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_01024f50, slot 1, is the deleting destructor. */
class Object016c0d98 : public Base016b4560 /* derived name */
{
  public:
    Object016c0d98(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c0d98();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_010233d0, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
