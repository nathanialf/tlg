/* src/include/tlg_game_object016b99b0.h: the class whose vtable is at 0x16b99b0
 * (game region; docs/TARGETS.md). Names are derived but where the
 * registration gives them. */
#ifndef TLG_GAME_OBJECT016B99B0_H
#define TLG_GAME_OBJECT016B99B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_base016cbbf8.h"

class Object016b99b0;

/* derived name: adds an RBSnoopExt to the game's snoopers (0xceffc4); not
 * traced */
void FUN_00cf1d70(Object016b9a08 *snoopers, Object016b99b0 *ext);

/* derived names: the class whose vtable is at 0x16b99b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00cefe40 and
 * its destructor FUN_00cf0c70), registered as "RBSnoopExt" (regs.txt: type
 * record 0x5946918, 0x68 bytes, parent "EntityExt": Object01343880, whose
 * slots 5 to 8 its vtable holds: 0x58a0, FUN_01343880, 0x1af750 twice).
 * Its destructor is its key function (defined out of line,
 * leaf_00cf0c70.cpp): the deleting one FUN_00cf0e40 calls it. The
 * constructor is inlined in the creator after the root's (0xcb6310):
 * +0x28 and +0x30 cleared, the link at +0x38 (Base016d2068, the second
 * base: one 16-byte store of zero BEFORE the vptr, 0xceff68, as
 * Object00ced570's), the vptr, enable 1, flags and the array cleared, then
 * the object added to the snoopers (0xceff58..0xceffc4). */
class Object016b99b0 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016b99b0(const Name &name) : Object01343880(name), enable(1), flags(0)
    {
        FUN_00cf1d70(D_5938c40->snoopers, this);
    }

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
