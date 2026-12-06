/* src/include/tlg_game_object0096a0a0.h: the class whose vtable is at
 * 0x16b1508 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0096A0A0_H
#define TLG_GAME_OBJECT0096A0A0_H

#include "tlg_game_multibase.h"
#include "tlg_game_object0134f620.h"

/* derived name: the class whose vtable is at 0x16b1508
 * (config/vtables.derived.base.txt, stored by FUN_0096a0a0 and
 * FUN_0137fd40), over Object016cd098 (tlg_game_multibase.h): secondary
 * vtables at +0x10 (Object016cc450's three slots, the thunks 0x137f9d0,
 * 0x137c160 and 0x137c170) and +0x20 (one slot, the thunk 0x96a090). Slots
 * 3 and 4 override the base's pure ones (0xae6a0, 0x3ea80); slots 5 to 8
 * are the overriders of the bases at +0x20 and +0x10 in the order they are
 * declared (FUN_00969e90, FUN_0137fa20, FUN_0137fa70, FUN_0137fa80). Its
 * destructor (FUN_0137fd40) stores the three vptrs, tears the array at
 * +0x30 down and releases the reference at +0x28, then holds the base's
 * (the vptr at +0x10, the reference at +0x18). The object at +0x28 is asked
 * its slots 5 and 6 (FUN_0137fa70, FUN_0137fa20, the latter with -1):
 * Class137ba70's. */
class Object0096a0a0 : public Object016cd098 /* derived name */
{
  public:
    virtual ~Object0096a0a0();
    void slot3();                      /* 0xae6a0; not traced */
    void slot4();                      /* 0x3ea80; not traced */
    int slot0(Object009690d0 *object); /* FUN_00969e90 */
    int FUN_0137ba60();                /* FUN_0137fa20 */
    void FUN_0137ba50();               /* FUN_0137fa70 */
    void FUN_0137ba70(int bits);       /* FUN_0137fa80 */

  private:
    Ref00503fb0<Class137ba70> unknown28; /* +0x28 */
    Object0134f620 unknown30;            /* +0x30 */
    /* +0x48: how FUN_00969e90 fills its object's target: 2 to 4 its
     * modes, 3 and 4 raising the target's count at +0x2b8 */
    int mode48; /* derived name */
};

#endif
