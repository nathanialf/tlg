/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c1cd0.h"
#include "tlg_game_object016c1d08.h"
#include "tlg_game_owner00f707b0.h"

/* derived name: the pair of tables of Object016c1cd0 (the first, the type its
 * creator FUN_011f72a0 takes) and of the class below (the second, FUN_011fc1c0's) */
extern Tables00c1ac70 D_5ad7588;

/* derived name: the complete destructor: every object of Object016c1cd0's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016c1d08::~Object016c1d08()
{
    Type00503fb0 *registry = D_5ad7588.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c1cd0 *object = static_cast<Object016c1cd0 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
