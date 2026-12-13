/* src/include/tlg_game_object016c3518.h: the class whose vtable is at 0x16c3518 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3518_H
#define TLG_GAME_OBJECT016C3518_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c3518
 * (config/vtables.derived.base.txt, stored by FUN_012d9f60 FUN_012da460), over
 * Base016b4560 (its creator FUN_012d9f60 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_012da790, slot 1, is the deleting destructor. */
class Object016c3518 : public Base016b4560 /* derived name */
{
  public:
    Object016c3518(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c3518();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_012da0c0 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
