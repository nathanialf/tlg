/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aaee8.h"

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
