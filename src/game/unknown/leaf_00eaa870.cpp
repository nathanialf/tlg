/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016be490.h"
#include "tlg_game_object016be610.h"

extern Object016be490 *D_5a8dbc0; /* the class's one object */

/* derived names: slot 16 of the vtable at 0x16be610: a body its remover hands
 * back. One of type 7 leaves the table of those first, under the physics
 * record's lock: the last body takes its place and its index (kept at +0x34,
 * where the other types keep the world's body id), and the entry given up is
 * cleared. Then the body is deleted. Called by FUN_00ea8520 too, for a body
 * it could not finish (0xeaa83c). */
void Object016be610::FUN_00eaa870(Object00cef230 *body)
{
    if (body->physicsType18 == 7) {
        Record00eb2af0 *record = D_5a8dbc0->unknown268;
        record->lock.lock();
        const u32 index = static_cast<Object00eb2af0 *>(body)->bodyIds[0].value;
        --bodyCount1050;
        if (bodyCount1050 != 0 && index != bodyCount1050) {
            bodies1048[index] = bodies1048[bodyCount1050];
            static_cast<Object00eb2af0 *>(bodies1048[index])->bodyIds[0].value = index;
        }
        bodies1048[bodyCount1050] = 0;
        record->lock.unlock();
    }
    delete body;
}
