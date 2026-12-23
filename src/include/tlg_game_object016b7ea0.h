/* src/include/tlg_game_object016b7ea0.h: the class whose vtable is at
 * 0x16b7e90 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7EA0_H
#define TLG_GAME_OBJECT016B7EA0_H

#include "tlg_types.h"

/* derived names: the game's own half, the object "CreateGame" of the
 * game's module returns (FUN_00cff180); when no module has the name the
 * object is one of this class itself, 8 bytes (0xcff656; its vtable's
 * address point 0x16b7ea0: the shared empty function and FUN_00021a00 as
 * the two destructors, then FUN_00c18d40 to FUN_00c18d80) */
class Object016b7ea0 /* derived name */
{
  public:
    virtual ~Object016b7ea0();
    virtual int FUN_00c18d40();  /* derived name */
    virtual int FUN_00c18d50();  /* derived name */
    virtual void FUN_00c18d60(); /* derived name; not traced */
    virtual void FUN_00c18d70(); /* derived name; not traced */
    virtual void FUN_00c18d80(); /* derived name; not traced */
};

#endif
