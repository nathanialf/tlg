/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"

/* derived names: the handlers' objects of the guide's conditions (their
 * files' own; the clears do not read them) */
struct Object00b100c0;
struct Object00b10180;

/* derived names: the clears of the flags of the guide's conditions, in
 * their own files (leaf_00b100a0.cpp, leaf_00b10160.cpp, leaf_00b10220.cpp,
 * leaf_00b10510.cpp, leaf_00b108b0.cpp), held in line at the link */
void FUN_00b100b0(Object00b100c0 *);
void FUN_00b10170(Object00b10180 *);
void clearFlag58325eb();
void clearFlags583260c();
void FUN_00b108c0();
void FUN_00b10c10();
void FUN_00b10d40();

/* derived name: not traced */
void FUN_00b0fbc0();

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
    self->entries.release();
    self->found10.clear();
    for (unsigned i = 0; i < self->arrays38.size(); ++i)
        self->arrays38.at(i).release();
    self->arrays38.release();
    FUN_00b100b0(0);
    FUN_00b10170(0);
    clearFlag58325eb();
    clearFlags583260c();
    FUN_00b108c0();
    FUN_00b10c10();
    FUN_00b10d40();
    FUN_00b0fbc0();
    D_58325e8 = false;
    self->fadeB8.active = 0;
    self->fadeB8.names.clear(0);
    self->fadeB8.ignored.clear(0);
}
