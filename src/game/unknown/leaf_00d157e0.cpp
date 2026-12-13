/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba058.h"

/* derived names: the holder the objects of the class are added to
 * (FUN_00d1da80, leaf_00d1da80.cpp) and taken out of (FUN_00d1dc40) */
struct Object00d1da80;

void FUN_00d1dc40(Object00d1da80 *holder, Object016b9108 *object); /* derived name */

/* The destructor is the class's key function, so this file emits the
 * vtable 0x16ba058; FUN_00d15890 (slot 1, the deleting one) holds this body
 * inline. */
Object016ba058::~Object016ba058()
{
    if (Object00d1da80 *holder = D_5938c40->holderc0)
        FUN_00d1dc40(holder, this);
}
