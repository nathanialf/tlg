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
 * tail-call its destructor from theirs. The fields are those the classes
 * over Object016b2930 read; the rest is not traced. */
struct Owner00c57870; /* derived name: leaf_002c4210.cpp's */

class Object016a9990 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016a9990();

  protected:
    u8 unknown24[4];
    /* +0x28: the script call's first argument (type 1), and what slot 29 of
     * the class at 0x16a9ba8 looks a record up in (FUN_00c57870) */
    Owner00c57870 *unknown28;
    int unknown30; /* +0x30: slot 11 of 0x16a9ba8 starts the controller only when set */
    u8 unknown34[0x5c];
    int state; /* +0x90: 1 skips the script call of slot 19; slot 11 of 0x16a9ba8 needs it clear */
    u8 unknown94[0x7c];
};

#endif
