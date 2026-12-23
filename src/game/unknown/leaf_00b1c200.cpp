/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_entry008e3780.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_target004ad600.h"

/* derived names: the class whose vtable is at 0x16b4e70
 * (config/vtables.derived.base.txt, stored by FUN_00b1bff0 FUN_00b1c200):
 * "EntityGeneratorExt" (FUN_008c25c0 0x8cf7d4: 0xb8 bytes, parent
 * EntityExt, Object01343880), its registered fields named as registered.
 * Its destructor FUN_00b1c200 releases the members, last first, and ends
 * with Object016b9108's (the vtable 0x16b9108 stored, the Names at +0x10 and
 * +0xc released). Slots 7 (0xb1d970) and 8 (0xb1dc60) are its own, slot 9
 * (0xb1c600) is new here; the last two's bodies are not written. */
class Object016b4e70 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator (0xb1c108 to 0xb1c1b7): EntityExt's fields,
     * the vptr, the zeros and the two arrays (each taking the thread's heap,
     * fs-relative at 0xb1c128 and 0xb1c15b), then slot 7 called through the
     * vtable */
    Object016b4e70(const Name &name)
        : Object01343880(name), unknown34(0), unknown38(0), signal(0), skip(0), suspend(0),
          gen_type(0), unknowna0(0)
    {
        FUN_001af750();
    }

    virtual ~Object016b4e70();
    virtual void FUN_001af750();
    virtual void slot8();

  private:
    /* +0x34: 1 once slot 7 has entered the object in the manager's
     * generators */
    int unknown34;
    int unknown38;                                        /* +0x38 */
    int signal;                                           /* +0x3c */
    int skip;                                             /* +0x40 */
    int suspend;                                          /* +0x44 */
    int gen_type;                                         /* +0x48 */
    Name gen_func;                                        /* +0x4c */
    Name gen_path;                                        /* +0x50 */
    Array01343a80<Name> gen_param_str;                    /* +0x58 */
    Array01343a80<int> gen_param_val;                     /* +0x70 */
    AtomicRef0045c470<Object016b9108> EntityGeneratorLog; /* +0x88 */
    AtomicRef0045c470<Object016b9108> held90;             /* +0x90: a counted reference */
    AtomicRef0045c470<Object016b9108> GameObjectExt;      /* +0x98 */
    int unknowna0;                                        /* +0xa0 */
    AtomicRef0045c470<Object016b9108> helda8;             /* +0xa8: a counted reference */
    /* +0xb0: taken by slots 9 and 8 (`lock cmpxchg [rdi+0xb0]` at 0xb1c631,
     * 0xb1dc8a); made free here, after the zeros (0xb1c1aa) */
    Lock059458a4 lockb0;
};

/* derived name: the complete destructor: nothing of its own; the members
 * are released, last first, then the base's. FUN_00b1c5e0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b4e70::~Object016b4e70() {}

/* derived name: the type of Object016b4e70 (EntityGeneratorExt) */
extern Type00503fb0 *D_5832a88;

/* derived name: the creator of Object016b4e70 (EntityGeneratorExt), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0xb8 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor and the object constructed in place:
 * Object016b9108's constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00b1bff0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b4e70));
    D_59458a4.lock();
    D_59458a8 = D_5832a88;
    return new (memory) Object016b4e70(name);
}

/* derived name: slot 7: an object not registered yet, while the record at
 * +0x80 of the object at 0x57c9390 exists, is entered in the record's
 * generators once (the record's registerGenerator) and marked registered
 * (the twin of Object016aff88's, leaf_008b5da0.cpp) */
void Object016b4e70::FUN_001af750()
{
    if (unknown34)
        return;
    Manager008e1020 *manager = D_57c9390->breakables80;
    if (!manager)
        return;
    manager->registerGenerator(this);
    unknown34 = 1;
}
