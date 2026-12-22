/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: slot 5 of the vtables at 0x16b19f0 (FUN_009f6bc0) and at
 * 0x16b1a48 (FUN_009f8a90), one body: true when the node has a component of
 * neither the type the pointer at 0x5823928 holds nor the one at 0x5823930
 * (or of one derived from either), each searched under the node's reader
 * count. The object itself is not read; each is a free function here, as
 * the classes' other slots are (leaf_009f6ca0.cpp). The 0 has a block of
 * its own that both searches reach (0x9f6c87), the 1 is each way's own
 * (0x9f6c79, 0x9f6c8f): the test for both absences returns 1 first. */
class Object016b19f0;
class Object016b1a48;

extern const Type00503fb0 *D_5823928; /* derived name */
extern const Type00503fb0 *D_5823930; /* derived name */

int FUN_009f6bc0(Object016b19f0 *, Object016b85e0 *node) /* derived name */
{
    if (!node->component(D_5823928) && !node->hasComponent(D_5823930))
        return 1;
    return 0;
}

/* FUN_009f8a90: the same body */
int FUN_009f8a90(Object016b1a48 *, Object016b85e0 *node) /* derived name */
{
    if (!node->component(D_5823928) && !node->hasComponent(D_5823930))
        return 1;
    return 0;
}

AttachingProjectileExt *findAttachingProjectile(Object016b85e0 *node,
                                                bool *attached) /* derived name */
{
    AttachingProjectileExt *projectile =
        static_cast<AttachingProjectileExt *>(node->component(D_5823930));
    if (projectile)
        *attached = projectile->attached7c != 0;
    return projectile;
}
