/* src/include/tlg_game_object016b61b0.h: the class whose vtable is at 0x016b61b0 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016B61B0_H
#define TLG_GAME_OBJECT016B61B0_H

#include "tlg_math.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16b61b0
 * (config/vtables.derived.base.txt, stored by FUN_00b47230),
 * RBPenetrationSolver by its registration (0x5833b10: 0x70 bytes, parent
 * EntityExt, FUN_00b473b0 0xb477f9), over Object01343880 (EntityExt): the
 * registered enable at +0x34, two four-float values at +0x40 and +0x50
 * (0, 0, 0, 1 each from the creator: one ymm store from 0x14e5a60) and an
 * int at +0x60. Slot 7 is its own (FUN_00b47aa0; not written here), slots
 * 5, 6 and 8 the base's. */
class Object016b61b0 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b47230: the base's fields, the vptr,
     * then the fields (0xb47366 to 0xb47374) */
    Object016b61b0(const Name &name)
        : Object01343880(name), enable(0), unknown40(0.0f, 0.0f, 0.0f, 1.0f),
          unknown50(0.0f, 0.0f, 0.0f, 1.0f), unknown60(0)
    {
    }

    virtual ~Object016b61b0();
    void FUN_001af750(); /* derived name: slot 7, FUN_00b47aa0; not traced */

  private:
    int enable; /* +0x34: registered */
    u8 unknown38[0x8];
    Float4A unknown40; /* +0x40 */
    Float4A unknown50; /* +0x50 */
    int unknown60;     /* +0x60: zero from the constructor; not traced */
};

extern Type00503fb0 *D_5833b10;

#endif
