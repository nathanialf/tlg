/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01343880.h"
#include "tlg_game_node.h"
#include "tlg_game_block.h"
#include "tlg_game_object016a7c38.h"

/* derived name: the constructor (0x2a2460): the members empty, then the
 * search put back to its start (reset()), the object's own name kept, the
 * references and names let go */
Object016a7c38::Object016a7c38(const Name &name_) : Object01343880(name_)
{
    flags16 |= 1;
    reset();
    name34 = name;
    held38.clear();
    name40 = Name();
    name44 = Name();
    name60 = Name("jt_Neck");
    unknown64 = 4.0f;
    held68.clear();
    unknown70 = 2.5f;
    unknownd4 = 0;
    unknowne8 = 0.2f;
    held100.clear();
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_002a2d90, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a7c38::~Object016a7c38() {}
