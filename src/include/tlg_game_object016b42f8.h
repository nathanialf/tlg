/* src/include/tlg_game_object016b42f8.h: the class whose vtable is at 0x016b42f8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B42F8_H
#define TLG_GAME_OBJECT016B42F8_H

#include "tlg_game_object016b3c90.h"

/* derived names: the class whose vtable is at 0x16b42f8
 * (config/vtables.derived.base.txt, stored by FUN_00af10e0), derived from
 * Object016b3c90 (LocomotionConvertModifier, regs FUN_005ccd60 0x5e928d: 0x30 bytes, parent
 * AnimationModifier): slots 5 to 6 its own
 * (declared; their bodies are not written here). Its own field (+0x2c)
 * are not traced. */
class Object016b42f8 : public Object016b3c90 /* derived name */
{
  public:
    /* inlined in the creator FUN_00af10e0: the base built from the name, the
     * vptr, AnimationModifier's modifierFlags zero at +0x28 (0xaf11fb), then the body's kind 0x55 and 3 at
     * +0x2c */
    Object016b42f8(const Name &name) : Object016b3c90(name)
    {
        kind = 0x55;
        unknown2c = 3;
    }

    virtual ~Object016b42f8();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown2c; /* +0x2c (the base's tail padding): 3 from the constructor; not traced */
};

/* derived name: the type of Object016b42f8 */
extern Type00503fb0 *D_582fc10;

#endif
