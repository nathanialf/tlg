/* src/include/tlg_game_object016aa7d8.h: the class whose vtable is at
 * 0x16aa7d8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA7D8_H
#define TLG_GAME_OBJECT016AA7D8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"

/* derived names: the class whose vtable is at 0x16aa7d8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004ee410 and its
 * destructor FUN_004ee8f0), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced), names and an array of counted references. The destructor is the class's key function
 * (leaf_004ee8f0.cpp), so that unit emits the vtable and the destructors. */
class Object016aa7d8 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa7d8(const Name &name); /* FUN_004ee410, not written */
    virtual ~Object016aa7d8();
    /* slot 8 (its pointer at 0x16aa828): FUN_004eee70 (leaf_004eee70.cpp) */
    virtual void slot8(); /* derived name */

    /* slot 27 (its pointer at 0x16aa8c0): FUN_004f28d0 (func_004f3010.cpp): the volume of
     * the class's sensors made on the head joint */
    virtual void slot27(); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held1a0;     /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Name> names1f0;            /* +0x1f0 */
    Array01343a80<Entry016aaa40> entries208; /* +0x208 */
    Name name220;                            /* +0x220 */
    Name name224;                            /* +0x224 */
    u8 unknown228[0x100];
    Array01343a80<Ref00503fb0<Object016b9108>> references328; /* +0x328 */
    u8 unknown340[0x48];
    Name name388; /* +0x388 */
    Name name38c; /* +0x38c */
};

#endif
