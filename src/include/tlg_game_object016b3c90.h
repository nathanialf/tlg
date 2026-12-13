/* src/include/tlg_game_object016b3c90.h: the class whose vtable is at 0x016b3c90 (game region;
 * docs/TARGETS.md). modifierFlags is the registration's; every other name is derived. */
#ifndef TLG_GAME_OBJECT016B3C90_H
#define TLG_GAME_OBJECT016B3C90_H

#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b3c90
 * (config/vtables.derived.base.txt, stored by FUN_00ae6cd0): AnimationModifier
 * (regs FUN_005ccd60 0x5d2ecf: 0x30 bytes, parent BhvNode), derived from
 * Object016b9108Kind: its slots 2 to 4 are the base's, slots 5 to 6 its own
 * (declared; their bodies are not written here). Its fields end at +0x2c:
 * the classes derived from it put their own from there (the tail padding:
 * LocomotionConvertModifier's int at +0x2c, FUN_00af10e0) or from +0x30.
 * Their creators inline this constructor: kind 0x4f and modifierFlags zero
 * before their vptr, the kind's store dead where theirs follows in the same
 * block (FUN_00af8e20: `mov dword [r15+0x28], 0` at 0xaf8f3b before the vptr;
 * FUN_00ae7390 keeps both: its array's owner index lies between). */
class Object016b3c90 : public Object016b9108Kind /* derived name */
{
  public:
    Object016b3c90(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x4f;
        modifierFlags = 0;
    }

    virtual ~Object016b3c90();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    u32 modifierFlags; /* +0x28: registered (AnimationModifier) */
};

/* derived name: the type of Object016b3c90 */
extern Type00503fb0 *D_582e5c0; /* AnimationModifier */

#endif
