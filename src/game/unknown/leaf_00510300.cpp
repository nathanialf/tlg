/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aaf60.h"

/* derived name: the constructor (FUN_00510130, called by the creator
 * FUN_0050bc40): the base's constructor inlined, then the three types set
 * in the body and the folder taken from a name made once (its guard at
 * 0x57daaa0, the name at 0x57daaa8, released at exit) */
Object016aaf60::Object016aaf60(const Name &name) : Object016c7948(name)
{
    graphType = D_57da758;
    nodeType = D_57da748;
    edgeType = D_57da750;
    static Name D_57daaa8("ai", false);
    folder = D_57daaa8;
}

/* derived name: the complete destructor: its own body empty, so the base
 * destructor 0x8227e0 runs as a tail call; slot 0 of the vtable at 0x16aaf60,
 * slot 1 (0x510310) the deleting destructor calling 0x8227e0 before operator
 * delete. The destructor is the class's key function, so this file emits
 * the vtable. */
Object016aaf60::~Object016aaf60() {}
