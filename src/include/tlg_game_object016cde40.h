/* src/include/tlg_game_object016cde40.h: the class whose vtable is at
 * 0x16cde40 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CDE40_H
#define TLG_GAME_OBJECT016CDE40_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the objects the class holds (the record
 * FUN_009b4db0 leaves for Object016cdb20's construction) */
extern Type00503fb0 *D_58223d8;

/* derived names: the class whose vtable is at 0x16cde40
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b4f70 and
 * its destructor FUN_01383ff0), derived from Object016b9108. 0x38 bytes
 * (`mov edi, 0x38` before operator new in the creator). Two counted
 * references another thread may replace, at +0x28 and +0x30, each set in
 * the constructor's body to an object of the type at 0x58223d8 the registry
 * makes. Object016b3da0 (leaf_00ae7c90.cpp) has the same fields and the
 * same destructor body. */
class Object016cde40 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the
     * references empty (one 16-byte store from +0x28), then each set */
    Object016cde40(const Name &name) : Object016b9108(name)
    {
        held28.set(D_5945a38->object(Name(), D_58223d8));
        held30.set(D_5945a38->object(Name(), D_58223d8));
    }

    /* the destructor is written in the class: it empties the references by
     * compare-and-swap, the first first, before the members' own
     * destructors and the root's run; the complete one, FUN_01383fe0, is a
     * jump to the base-object one, FUN_01383ff0, and the deleting one,
     * FUN_013842c0, calls it. The class has no key function, so the
     * creator's unit emits the vtable with them. */
    virtual ~Object016cde40()
    {
        held28.clear();
        held30.clear();
    }

  private:
    u8 unknown24[0x4];
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
    AtomicRef0045c470<Object016b9108> held30; /* +0x30 */
};

#endif
