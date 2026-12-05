/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00aa3b20: whole module 4469 bytes against 3388: the build inlines NameTable<Entry0138e430, 64>::clear (twice) and NameTable<Entry01347f20, 256>::clear into the tables' destructors where the base calls FUN_0138e430 and FUN_01347f20 (the residual of leaf_00293bf0.cpp's draft); the rest not yet compared. */
#include "tlg_game_object016b2d80.h"

/* derived name: the complete destructor: the records at +0xf0 deleted
 * first and the pointer cleared, then the members released, last first, then
 * Object016b9108's destructor in line (its two names). FUN_00aa4860 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b2d80::~Object016b2d80()
{
    if (membersf0) {
        delete[] membersf0;
        membersf0 = 0;
    }
}
