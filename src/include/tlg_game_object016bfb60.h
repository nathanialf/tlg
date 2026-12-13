/* src/include/tlg_game_object016bfb60.h: the class whose vtable is at 0x16bfb60 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BFB60_H
#define TLG_GAME_OBJECT016BFB60_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16bfb60
 * (config/vtables.derived.base.txt, stored by FUN_00f6f830 FUN_00f707b0), over
 * Base016b4560 (its creator FUN_00f6f830 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_00f70ae0, slot 1, is the deleting destructor. */
class Object016bfb60 : public Base016b4560 /* derived name */
{
  public:
    Object016bfb60(const Name &name) : Base016b4560(name) {}

    virtual ~Object016bfb60();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00f6f990, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
