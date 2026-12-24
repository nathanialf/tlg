/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ai2volumeentity.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_57cb848; /* derived name: the type looked up (leaf_002c4210.cpp) */

/* derived names: the position of the first entry of kind 1 in the first
 * list of the volume whose mode is 2 and whose name at +0x320 is `name`,
 * among the volumes of the volume entity the component's node has as a
 * child; whether one was found. The component is the condor at 0x3355df. */
int FUN_002d9720(const Name &name, Object01343880 *object, Float4A *position) /* derived name */
{
    if (!object || !object->node)
        return 0;
    Ai2VolumeEntity *entity =
        static_cast<Ai2VolumeEntity *>(FUN_00c57870(object->node, D_57cb848, 0));
    if (!entity || name == Name())
        return 0;
    unsigned count = entity->FUN_002c0420();
    for (unsigned i = 0; i < count; ++i) {
        Object016a7ea8 *volume = static_cast<Object016a7ea8 *>(entity->FUN_002c0550(i));
        if (volume && volume->mode280 == 2 && volume->requestName == name) {
            if (volume->arrays328.size() == 0)
                return 0;
            const Array05943280<Object016a7ea8::PathPoint> &list = volume->arrays328[0];
            for (unsigned j = 0; j < list.size(); ++j) {
                if (list.at(j).kind == 1) {
                    *position = list.at(j).position;
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
