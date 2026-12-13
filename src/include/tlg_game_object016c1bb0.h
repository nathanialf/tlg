/* src/include/tlg_game_object016c1bb0.h: the class whose vtable is at 0x16c1bb0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1BB0_H
#define TLG_GAME_OBJECT016C1BB0_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c1bb0
 * (config/vtables.derived.base.txt, stored by FUN_011eae30 FUN_011ed2b0), over
 * Base016b4560 (its creator FUN_011eae30 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_011ed5e0, slot 1, is the deleting destructor. */
class Object016c1bb0 : public Base016b4560 /* derived name */
{
  public:
    Object016c1bb0(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1bb0();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_011eaf90, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
