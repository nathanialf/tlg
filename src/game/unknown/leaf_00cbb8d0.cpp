/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"

/* derived names: FUN_00cbb8d0 takes the type of a name's index out of the
 * types by name: the entry is unlinked from its chain (the index's low nine
 * bits), destroyed in place (its type deleted, its name's reference
 * dropped), put on the free entries and the count of entries lowered.
 * Called with a type's id (its name's index, +0x20) by
 * the destructors of leaf_00e826f0.cpp and tlg_game_object012ada80.h. */
void FUN_00cbb8d0(Object05945a38 *self, int id)
{
    self->types.removeByHash(id);
}
