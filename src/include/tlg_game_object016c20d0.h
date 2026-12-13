/* src/include/tlg_game_object016c20d0.h: the class whose vtable is at 0x16c20d0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C20D0_H
#define TLG_GAME_OBJECT016C20D0_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16c20d0
 * (config/vtables.derived.base.txt, stored by FUN_0121df20 FUN_0121e610), over
 * Base016b4560 (its creator FUN_0121df20 clears the int at +0x24 before the
 * vptr store), with a counted reference at +0x28, released after the loop (cleared, then the count dropped). 0x30 bytes (`mov edi, 0x30` before operator
 * new in the creator). FUN_0121e9c0, slot 1, is the deleting destructor. The
 * destructor of FUN_00f707b0 (leaf_00f707b0.cpp) with these members. */
class Object016c20d0 : public Base016b4560 /* derived name */
{
  public:
    Object016c20d0(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c20d0();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_0121e080 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */

  private:
    /* +0x28: the parameter record its slot 5 names, null from the
     * constructor; released after the loop */
    AtomicRef0045c470<Object016b9108> held28;
};

#endif
