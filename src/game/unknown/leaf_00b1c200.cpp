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
#include "tlg_game_object016b4e70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_target004ad600.h"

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
