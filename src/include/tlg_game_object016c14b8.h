/* src/include/tlg_game_object016c14b8.h: the class whose vtable is at 0x16c14b8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C14B8_H
#define TLG_GAME_OBJECT016C14B8_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c14b8
 * (config/vtables.derived.base.txt, stored by FUN_010ce0f0 FUN_010ce5f0), over
 * Base016b4560 (its creator FUN_010ce0f0 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_010ce920, slot 1, is the deleting destructor. */
class Object016c14b8 : public Base016b4560 /* derived name */
{
  public:
    Object016c14b8(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c14b8();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_010ce250 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
