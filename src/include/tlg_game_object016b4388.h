/* src/include/tlg_game_object016b4388.h: the class whose vtable is at 0x016b4388 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4388_H
#define TLG_GAME_OBJECT016B4388_H

#include "tlg_game_object016b3c90.h"

/* derived names: the class whose vtable is at 0x16b4388
 * (config/vtables.derived.base.txt, stored by FUN_00af16a0), derived from
 * Object016b3c90 (LocomotionScaleModifier, regs FUN_005ccd60 0x5e9b15: 0x30 bytes, parent
 * AnimationModifier): slots 5 to 6 its own
 * (declared; their bodies are not written here). Its own field (+0x2c)
 * are not traced. */
class Object016b4388 : public Object016b3c90 /* derived name */
{
  public:
    /* inlined in the creator FUN_00af16a0: the base built from the name, the
     * vptr, AnimationModifier's modifierFlags zero at +0x28 (0xaf17bb), then the body's kind 0x56 and zero at
     * +0x2c */
    Object016b4388(const Name &name) : Object016b3c90(name)
    {
        kind = 0x56;
        unknown2c = 0;
    }

    virtual ~Object016b4388();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown2c; /* +0x2c (the base's tail padding): zero from the constructor; not traced */
};

/* derived name: the type of Object016b4388 */
extern Type00503fb0 *D_582fd98;

#endif
