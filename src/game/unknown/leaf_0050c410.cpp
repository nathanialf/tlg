/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aaee8.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the objects the constructor makes (the record
 * read for each, `mov rsi, [0x57da740]`) */
extern Type00503fb0 *D_57da740;

/* derived name: the constructor (FUN_0050c1b0, called by the creator
 * FUN_0050bae0): the base Object016aeab0 built, its int at +0x258 zeroed,
 * then each reference set to a new object of the
 * type at 0x57da740 made under the empty name, the records and the two ints
 * cleared after them */
Object016aaee8::Object016aaee8(const Name &name) : Object016aeab0(name)
{
    unknown258 = 0;
    held260.set(FUN_00cbc5a0(D_5945a38, D_57da740, Name(), 0));
    held268.set(FUN_00cbc5a0(D_5945a38, D_57da740, Name(), 0));
    entries = 0;
    unknown270 = 0;
    unknown280 = 0;
}

/* derived names: the complete destructor of Object016aaee8
 * (tlg_game_object016aaee8.h): the records at +0x278 destroyed and freed
 * and the pointer cleared, then the members released, last first, and the
 * base's destructor (0x822440) runs. FUN_0050c640, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016aaee8::~Object016aaee8()
{
    if (entries) {
        delete[] entries;
        entries = 0;
    }
}
