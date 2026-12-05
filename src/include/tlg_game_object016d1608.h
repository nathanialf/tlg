/* src/include/tlg_game_object016d1608.h: the class whose vtable is at 0x16d1608
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D1608_H
#define TLG_GAME_OBJECT016D1608_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16d1608
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00c81ae0
 * and its destructor FUN_013aa9d0), derived from Object016b9108 (the
 * constructor calls that class's constructor 0xcb6310 first). 0x70 bytes
 * (`mov edi, 0x70` before operator new in its creator FUN_00c81980, which
 * calls the constructor out of line). Four joints of a skeleton by name
 * ("jt_Spine2", "jt_Neck", "jt_Neck4", "jt_Slip_Pelvis"), each with a
 * factor; the other fields are traced only where the constructor sets
 * them. */
class Object016d1608 : public Object016b9108 /* derived name */
{
  public:
    Object016d1608(const Name &name); /* FUN_00c81ae0 */

    /* the destructor is written in the class: the complete one, FUN_013aa9c0,
     * is a jump to the base-object one, FUN_013aa9d0 (the four joints'
     * names released, the last first, then the root's destructor in line),
     * and the deleting one, FUN_013aab20, calls it. The class has no key
     * function, so the constructor's unit emits the vtable with them. */
    virtual ~Object016d1608() {}

  private:
    int unknown24;   /* +0x24: 1 from the constructor */
    float unknown28; /* +0x28: 0.6 from the constructor */
    float unknown2c; /* +0x2c: 1.0 from the constructor */
    int unknown30;   /* +0x30: 0 from the constructor */
    u8 unknown34[0xc];
    Vec4 unknown40;   /* +0x40: (0.5, 0, 0, 0) from the constructor (`vmovss; vmovaps`) */
    Name joints[4];   /* +0x50 */
    float factors[4]; /* +0x60: one per joint */
};

#endif
