/* src/include/tlg_game_object002359b0.h: the object FUN_002359b0 and
 * FUN_00230ed0 are given (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT002359B0_H
#define TLG_GAME_OBJECT002359B0_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object FUN_002359b0 is given: its kind at +0x48
 * (8 an Object016aad98, 2 the condor). FUN_002307d0 finds it by the name
 * at +0x28 of its owner as an object of the type D_57d49c0 points to,
 * SimpleAi2Ext in the type registrations, whose field at +0x48 is named
 * charaType there */
class Object002359b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x24];
    int kind; /* +0x48 */
};

#endif
