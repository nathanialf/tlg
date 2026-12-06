/* src/include/tlg_game_object016a88c8.h: the class whose vtable is at 0x16a88c8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A88C8_H
#define TLG_GAME_OBJECT016A88C8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_entry00c8b0d0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134d7b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"

/* derived names: the class whose vtable is at 0x16a88c8
 * (config/vtables.derived.base.txt, stored by FUN_00351be0 FUN_00351f60), 0x110 bytes
 * (`mov edi, 0x110` before operator new in its creator FUN_00351a80),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor; its destructor FUN_00351f60 stores 0x16b9118 after its
 * own members and drops the two names at +0x10 and +0xc). Its constructor
 * FUN_00351be0 is not written; the fields are typed from the destructor
 * (the arrays' allocator index and lock word stored by the constructor at
 * +0x10 and +0x14 of each). */
class Object016a88c8 : public Object016b9108 /* derived name */
{
  public:
    Object016a88c8(const Name &name); /* FUN_00351be0 */
    virtual ~Object016a88c8();        /* FUN_00351f60 */

    /* FUN_00352640: the two blocks of records from new[] at +0x68 and +0x70
     * destroyed and freed, each pointer cleared (called by the constructor,
     * the destructor and FUN_00352860, FUN_00356580, FUN_00358220) */
    void releaseEntries(); /* derived name */

  private:
    Name name24; /* +0x24 */
    u8 unknown28[0x8];
    /* +0x30: the object whose links the destructor takes out (unlinkAll) */
    AtomicRef0045c470<Object016bdb18> held30;
    Name name38; /* +0x38 */
    Name name3c; /* +0x3c */
    u8 unknown40[0x10];
    /* +0x50: the nodes; the destructor takes the links out once for each
     * node that has a component of the type at 0x5945fa0 */
    Array01343a80<Ref00503fb0<Object016b85e0>> nodes50;
    Entry00c8b0d0 *entries68;    /* +0x68 */
    Entry00c8b0d0 *entries70;    /* +0x70 */
    Array01343a80<Name> names78; /* +0x78 */
    u8 unknown90[0x8];
    Array01343a80<Entry00c8b0d0> entries98; /* +0x98 */
    u8 unknownb0[0x8];
    Array01343a80<Object0134d7b0> objectsb8; /* +0xb8 */
    Array01343a80<Name> namesd0;             /* +0xd0 */
    u8 unknowne8[0x28];
};

#endif
