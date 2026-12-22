/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016bf378.h"
#include "tlg_game_object016bf3b0.h"
#include "tlg_game_owner00f707b0.h"

/* derived name: the pair of tables of Object016bf378 (the first, the type its
 * creator FUN_00f54ce0 takes) and of the class below (the second, FUN_00f642f0's) */
extern Tables00c1ac70 D_5ace8d0;

/* derived name: the complete destructor: every object of Object016bf378's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016bf3b0::~Object016bf3b0()
{
    Type00503fb0 *registry = D_5ace8d0.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016bf378 *object = static_cast<Object016bf378 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
