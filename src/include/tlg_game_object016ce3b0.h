/* src/include/tlg_game_object016ce3b0.h: the class whose vtable is at 0x16ce3b0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CE3B0_H
#define TLG_GAME_OBJECT016CE3B0_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ce3b0
 * (config/vtables.derived.base.txt, stored by FUN_00a54580), registered
 * "SpellDebugParameter" (0x30 bytes) with its three flags, cleared after the
 * vptr store (0xa5469e: the first two in one 8-byte store, 0xa546a6 the
 * third); its slots 2 to 4 are the base's. */
class Object016ce3b0 : public Object016b9108 /* derived name */
{
  public:
    Object016ce3b0(const Name &name) : Object016b9108(name), DrawFlag(0), ObjFlag(0), ForceFlag(0)
    {
    }

    virtual ~Object016ce3b0() {}

  private:
    unsigned DrawFlag;  /* +0x24: registered */
    unsigned ObjFlag;   /* +0x28: registered */
    unsigned ForceFlag; /* +0x2c: registered */
};

/* derived name: the type registered "SpellDebugParameter", left for the
 * root's constructor by the creator FUN_00a54580 */
extern Type00503fb0 *D_5827ec8;

#endif
