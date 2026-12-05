/* src/include/tlg_game_object016a9990.h: the class whose vtable is at
 * 0x16a9990, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9990_H
#define TLG_GAME_OBJECT016A9990_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a9990
 * (config/vtables.derived.base.txt, stored by its constructor FUN_0042c640,
 * FUN_0042c8c0 and its destructor FUN_0042ca10, not written), derived from
 * Object016b9108 (the root's two names released last by the destructor).
 * Its last field the destructor touches is the pointer at +0x108; the
 * classes over it (Object016a8178, Object016aad98) begin at +0x110 and
 * tail-call its destructor from theirs. Its fields are not traced. */
class Object016a9990 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016a9990();

  private:
    u8 unknown24[0xec];
};

#endif
