/* src/include/tlg_game_object016c1160.h: the class whose vtable is at 0x16c1160 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1160_H
#define TLG_GAME_OBJECT016C1160_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c1160
 * (config/vtables.derived.base.txt, stored by FUN_01064ad0 FUN_010679f0), over
 * Base016b4560 (its creator FUN_01064ad0 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_01067d20, slot 1, is the deleting destructor. */
class Object016c1160 : public Base016b4560 /* derived name */
{
  public:
    Object016c1160(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1160();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_01064c30, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
