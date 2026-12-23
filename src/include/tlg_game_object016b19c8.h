/* src/include/tlg_game_object016b19c8.h: the holder of the attached
 * components, at +0x10 of the physics' holder (tlg_game_object016b1bf0.h)
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B19C8_H
#define TLG_GAME_OBJECT016B19C8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object01387dd0.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b19c8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_001bd010
 * and its destructors), with no base class: a locked array of Object01387dd0
 * at +0x10 (its lock word at +0x24, taken by FUN_009f57c0) and the components
 * to add at +0x28 */
class Object016b19c8 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016b19c8();

    Array01343a80<Object01387dd0>
        attached; /* +0x10: the components attached and their transforms */
    /* +0x28: the components to attach (FUN_00a092d0 makes an entry of each
     * and empties it, 0xa09c5b to 0xa0a089), its lock at +0x3c */
    RefArray0134f620<Object016b1970> added;
};

#endif
