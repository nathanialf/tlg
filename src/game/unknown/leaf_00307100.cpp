/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_record057cb848.h"

extern Type00503fb0 *D_57caf68; /* derived name: Object016a7be0's type, "Ai2SurfaceAbstractExt" */
extern const Name D_57cdfd4;    /* derived name: the asset name of the surface looked for */

/* the record's entry of a name (leaf_002c06a0.cpp) */
Entry057cb848 *FUN_002c06a0(Record057cb848 *self, const char *string); /* derived name */

/* derived names: slot 20 of the vtable at 0x16a8430, with the object's heap
 * as the thread's: the record's "turn" entry cleared, then set when the
 * surface of the node named D_57cdfd4 refers to a surface whose widths fall
 * under 5.4 before the distance the holder at +0x6d0 gives; then the base
 * class's slot 20 */
void Object016a8430::slot20(float step)
{
    ThreadHeapScope05943280 scope(heap.get());
    if (Record057cb848 *record = recordOf(static_cast<Object016b85e0 *>(unknown28))) {
        if (Entry057cb848 *turn = FUN_002c06a0(record, "turn")) {
            turn->blocked = 0;
            if (Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28)) {
                unsigned next = 0;
                while (Component00503fb0 *found = node->findComponent(D_57caf68, next)) {
                    Object016a7be0 *surface = static_cast<Object016a7be0 *>(found);
                    if (D_57cdfd4 == surface->assetName) {
                        if (Object016a7be0 *ahead = surface->Ai2SurfaceAbstractExt.get()) {
                            for (unsigned i = 0; i < ahead->levels1c0.size(); ++i) {
                                if (ahead->levels1c0.at(i) < 5.4f) {
                                    turn->blocked = 1;
                                    break;
                                }
                                if (i * ahead->length1f0 > CondorPathGen.get()->unknown8c)
                                    break;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    Object016b2930::slot20(step);
}
