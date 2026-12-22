/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bae90.h"

struct Object016b9958; /* derived name */

/* derived name: the type the class's own objects have (its creator leaves
 * the record at 0x5946900 for the root class's constructor); the node must be
 * a World (D_598a9f0) */
extern const Type00503fb0 *D_5946900;

/* derived names: slot 5 of the vtable at 0x16b9958 (a body of its own where the
 * base class's is FUN_000058a0, `mov eax, 1; ret`): 1 when the node is of the
 * type at 0x598a9f0 and holds no component of the class's own type, else 0. The
 * object itself is not read. */
int FUN_00cefda0(Object016b9958 *, Object016b85e0 *node) /* derived name */
{
    if (node->isKindOf(D_598a9f0) && !node->hasComponent(D_5946900))
        return 1;
    return 0;
}
