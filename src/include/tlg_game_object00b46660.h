/* src/include/tlg_game_object00b46660.h: the class whose vtable is at
 * 0x16b6160 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00B46660_H
#define TLG_GAME_OBJECT00B46660_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b6d70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_requests0139b6b0.h"

/* derived names: the complete destructor of a class whose vtable is at
 * 0x16b6160 (config/vtables.derived.base.txt; stored by FUN_001bd010 FUN_00b46660 FUN_00b467e0),
 * slot 0 of it: it stores the vtable, calls the class's FUN_00b466a0 on the
 * object, then runs the destructors of its members in reverse order, 0x139b6b0 on the one at +0x28 and 0x134f620 on the one at +0x10,
 * each an array of tlg_game_object0139b6b0.h. FUN_00b467e0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */

class Object00b46660 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object00b46660();
    /* derived name: the references at +0x10 dropped and their block
     * given back (leaf_00b466a0.cpp) */
    void FUN_00b466a0();

    /* +0x10: PhysicsWindProbes (FUN_00a092d0 reads the fields that type
     * registers under the array's lock at +0x24, 0xa0c811 to 0xa0cdfa) */
    RefArray0134f620<Object016b6d70> components;
    Requests0139b6b0<Object016b6d70> requests; /* +0x28: its lock at +0x3c */
};

#endif
