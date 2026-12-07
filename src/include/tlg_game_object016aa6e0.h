/* src/include/tlg_game_object016aa6e0.h: the class whose vtable is at
 * 0x16aa6e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA6E0_H
#define TLG_GAME_OBJECT016AA6E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"

/* derived names: the class whose vtable is at 0x16aa6e0
 * (config/vtables.derived.base.txt, stored by its creator FUN_004e7e20 and its
 * destructor FUN_004e8070), derived from Object016aaa40 (the creator calls
 * that class's constructor FUN_00500940). 0x250 bytes (`mov edi, 0x250`
 * before operator new in the creator). Its fields are traced where the
 * destructor tears them down; the creator's stores from +0x1cc on are not.
 * The destructor is the class's key function (leaf_004e8070.cpp), so that
 * unit emits the vtable and the destructors. */
class Object016aa6e0 : public Object016aaa40 /* derived name */
{
  public:
    virtual ~Object016aa6e0();
    /* slot 8 (its pointer at 0x16aa730): FUN_004e82d0 (leaf_004e82d0.cpp) */
    virtual void slot8(); /* derived name */
    /* slot 25: FUN_004e82e0 (leaf_004e82d0.cpp) */
    virtual void slot25(Message016aaa40 *const *message); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held1a0; /* +0x1a0: empty from the creator */
    Array01343a80<Name> names1a8;        /* +0x1a8: empty from the creator */
    Name name1c0;                        /* +0x1c0 */
    Name name1c4;                        /* +0x1c4 */
    u8 unknown1c8[0x88];
};

#endif
