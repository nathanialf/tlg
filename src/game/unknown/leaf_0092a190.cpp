/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_member057c9390_a8.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016c79e0.h"
#include "tlg_game_objects057c9390.h"

/* derived name: the complete destructor: the value at +0x284 cleared, the
 * node taken out of the registry's list of its name (the list's entry
 * removed with it once empty), then the members released, last first, and
 * Object016b85e0's destructor (`jmp 0xc55550`). FUN_0092ac10 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016c79e0::~Object016c79e0()
{
    unknown284 = 0;
    if (Member057c9390_a8 *registry = D_57c9390->unknowna8) {
        const unsigned key = name270.index;
        if (Entry0092a190 *entry = registry->nodes.find(key)) {
            Array05943280<Object016c79e0 *> *nodes = entry->nodes;
            const int index = nodes->indexOf(this);
            if (index >= 0) {
                nodes->removeAt(index);
                if (nodes->size() == 0)
                    registry->nodes.remove(key);
            }
        }
    }
}
