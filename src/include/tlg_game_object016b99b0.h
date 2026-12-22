/* src/include/tlg_game_object016b99b0.h: the class whose vtable is at 0x16b99b0
 * (game region; docs/TARGETS.md). Names are derived but where the
 * registration gives them. */
#ifndef TLG_GAME_OBJECT016B99B0_H
#define TLG_GAME_OBJECT016B99B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_linkedext.h"

/* derived names: the class whose vtable is at 0x16b99b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00cefe40 and
 * its destructor FUN_00cf0c70), registered as "RBSnoopExt" (regs.txt: type
 * record 0x5946918, 0x68 bytes, parent "EntityExt": Object01343880, whose
 * slots 5 to 8 its vtable holds: 0x58a0, FUN_01343880, 0x1af750 twice).
 * Its destructor is its key function (defined out of line,
 * leaf_00cf0c70.cpp): the deleting one FUN_00cf0e40 calls it. The
 * constructor is inlined in the creator after the root's (0xcb6310):
 * +0x28 and +0x30 cleared, the link at +0x38 (LinkedExt013b2e90's: one
 * 16-byte store of zero BEFORE the vptr, 0xceff68, as PhysicsExt's), the
 * vptr, enable 1, flags and the array cleared, then the object added to the
 * snoopers (0xceff58..0xceffc4). Object00cf14d0
 * (tlg_game_object00cf14d0.h) is the script functions' view of the same
 * type; not merged: its array's elements are typed, where the destructor
 * here tears the array down through the plain references' 0x134f620. */
class Object016b99b0 : public LinkedExt013b2e90 /* derived name */
{
  public:
    /* defined in the creator's unit, its one user (leaf_00cefe40.cpp): it
     * reaches the holder, whose header includes this one */
    inline Object016b99b0(const Name &name);

    virtual ~Object016b99b0();

  private:
    int enable;     /* +0x48: "enable" */
    unsigned flags; /* +0x4c: "flags" */
    /* +0x50: "RigidBodyExt", an array of references with its lock (the
     * word at +0x64), emptied to no capacity by the destructor, then torn
     * down (`call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array50;
};

#endif
