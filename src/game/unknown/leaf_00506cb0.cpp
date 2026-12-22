/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016a7650.h"

/* derived names: slot 8 of the vtable at 0x16aac80 (Object016aac80): the int
 * at +0x24c made 1 when 0, then a reference to the object appended to the
 * points of the manager at +0xc8 of the object at 0x57c9390, under the
 * array's lock (addPoint; the manager read before the lock is taken,
 * 0x506ce7, the reference raised after it is held, 0x506deb) */
void Object016aac80::slot8()
{
    if (!unknown24c)
        unknown24c = 1;
    D_57c9390->smallAnimals()->addPoint(this);
}
