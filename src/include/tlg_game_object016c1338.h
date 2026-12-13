/* src/include/tlg_game_object016c1338.h: the class whose vtable is at 0x16c1338 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1338_H
#define TLG_GAME_OBJECT016C1338_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c1338
 * (config/vtables.derived.base.txt, stored by FUN_0108eec0 FUN_01090d70), over
 * Base016b4560 (its creator FUN_0108eec0 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_010910a0, slot 1, is the deleting destructor. */
class Object016c1338 : public Base016b4560 /* derived name */
{
  public:
    Object016c1338(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1338();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_0108f020, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
