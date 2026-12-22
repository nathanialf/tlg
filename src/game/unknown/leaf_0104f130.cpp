/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c0f78.h"
#include "tlg_game_object016c0fb0.h"
#include "tlg_game_owner00f707b0.h"

/* derived name: the pair of tables of Object016c0f78 (the first, the type its
 * creator FUN_01047c50 takes) and of the class below (the second, FUN_0104c7a0's) */
extern Tables00c1ac70 D_5ad05d8;

/* derived name: the complete destructor: every object of Object016c0f78's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016c0fb0::~Object016c0fb0()
{
    Type00503fb0 *registry = D_5ad05d8.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c0f78 *object = static_cast<Object016c0f78 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
