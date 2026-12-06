/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae630.h"

/* FUN_00814e10, the complete destructor (tlg_game_object016ae630.h): the
 * shutdown, the mutex destroyed, then the list's nodes deleted first to
 * last, each reference emptied by compare-and-swap first; the members'
 * destructors and the base's follow */
Object016ae630::~Object016ae630()
{
    FUN_00815210(this);
    mutex.destroy();
    for (Node00814e10 *node = head; node;) {
        Node00814e10 *next = node->next;
        node->reference.clear();
        delete node;
        node = next;
    }
}
