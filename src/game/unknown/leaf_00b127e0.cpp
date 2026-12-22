/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_guide00b10ec0.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_record01390030.h"

/* derived name: whether the guide catches no object (leaf_00875da0.cpp) */
extern bool D_58325e8;

/* derived name: the entries hidden (FUN_00b12fd0), the entry arrays
 * released (FUN_01392310, the release of an array of counted references:
 * the entries and each array of the array at +0x38, then that one in line),
 * the found entry emptied, the conditions' flags cleared, then FUN_00b0fbc0,
 * the catch flag and the fade's names */
void FUN_00b127e0(Object016b4ce0 *self, bool stopping)
{
    FUN_00b12fd0(self, stopping);
    self->entries.Array05943280<Ref00503fb0<Object016b9108>>::release();
    self->found10.clear();
    for (unsigned i = 0; i < self->arrays38.size(); ++i)
        self->arrays38.at(i).Array05943280<Ref00503fb0<Object016b9108>>::release();
    self->arrays38.release();
    clearFlag58325e9();
    clearFlag58325ea();
    clearFlag58325eb();
    clearFlags583260c();
    clearFlag583262c();
    clearFlags583265c();
    clearFlags583266d();
    FUN_00b0fbc0();
    D_58325e8 = false;
    self->fadeB8.active = 0;
    self->fadeB8.names.clear(0);
    self->fadeB8.ignored.clear(0);
}
