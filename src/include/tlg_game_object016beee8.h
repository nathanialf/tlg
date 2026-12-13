/* src/include/tlg_game_object016beee8.h: the class whose vtable is at 0x16beee8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BEEE8_H
#define TLG_GAME_OBJECT016BEEE8_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16beee8
 * (config/vtables.derived.base.txt, stored by FUN_00f31f60 FUN_00f33190), over
 * Base016b4560 (its creator FUN_00f31f60 clears the int at +0x24 before the
 * vptr store), with a counted reference at +0x28, released after the loop (cleared, then the count dropped). 0x30 bytes (`mov edi, 0x30` before operator
 * new in the creator). FUN_00f33540, slot 1, is the deleting destructor. The
 * destructor of FUN_00f707b0 (leaf_00f707b0.cpp) with these members. */
class Object016beee8 : public Base016b4560 /* derived name */
{
  public:
    Object016beee8(const Name &name) : Base016b4560(name) {}

    virtual ~Object016beee8();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00f320c0, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */

  private:
    Ref00503fb0<Object016b9108>
        held28; /* +0x28: null from the constructor; released after the loop */
};

#endif
