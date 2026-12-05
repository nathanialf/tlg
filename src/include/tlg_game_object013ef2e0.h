/* src/include/tlg_game_object013ef2e0.h: the class whose vtable is at
 * 0x16d51b8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013EF2E0_H
#define TLG_GAME_OBJECT013EF2E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object013d2f90.h"

/* derived names: the class whose vtable is at 0x16d51b8
 * (config/vtables.derived.base.txt); its complete destructor FUN_013ef2e0
 * (leaf_013ef2e0.cpp) stores the vtable and releases the array at
 * +0x18 (its block, tlg_game_block.h); the class whose destructor is
 * 0x1006120 holds one at +0x308 and has it inlined (`mov [r14+0x308],
 * vtable` and the block at +0x320). The shape of Object013d2f90 (its slot 2
 * the same body): the pointer at +0x8 and the int at +0x10 stored before
 * the vptr (Base013d2f90), the array at +0x18, then 0, 0, -1 and 1 (the
 * holder's constructor FUN_01005ce0: `mov dword [rbx+0x338], 0` ... `mov
 * dword [rbx+0x344], 1`), with no values made in the constructor. */
class Object013ef2e0 : public Base013d2f90 /* derived name */
{
  public:
    Object013ef2e0()
        : Base013d2f90(&values18), unknown30(0.0f), unknown34(0), unknown38(-1), unknown3c(1)
    {
    }

    virtual ~Object013ef2e0();

    /* slot 2 (FUN_013ed770, the same body as Object013d2f90's, one copy in the executable): the values made 36 zeros, the block reallocated
     * to exactly 36 when the capacity differs */
    virtual void reset(); /* derived name */

  private:
    Array01343a80<u32> values18; /* +0x18: owned by the object, released by the destructor */
    float unknown30;             /* +0x30: zero from the constructor (Object013d2f90's float) */
    int unknown34;               /* +0x34: zero from the constructor */
    int unknown38;               /* +0x38: -1 from the constructor */
    int unknown3c;               /* +0x3c: 1 from the constructor */
    void *unknown40;             /* +0x40: not traced */
};

#endif
