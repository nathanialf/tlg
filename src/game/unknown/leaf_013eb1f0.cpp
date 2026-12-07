/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016ae740.h"

/* derived names: calls FUN_009f0260 with its second argument and its third and
 * fourth (32-bit) as a tail call and returns its result, 0 when the second
 * argument is null; the object is unused; slot 8 of the vtable at 0x16d4e10
 * (its pointer at 0x16d4e60); slot 8 of the vtable at 0x16d4e70 (its pointer
 * at 0x16d4ec0); and 10 more pointers. The second argument is a node
 * (FUN_009f0260's, tlg_game_object016ae740.h). Class and method unknown. */
struct Object013eb1f0; /* derived name */

Record016ae740 *FUN_013eb1f0(Object013eb1f0 *, Object016b85e0 *node, int kind,
                             int id) /* derived name */
{
    if (node) {
        return FUN_009f0260(node, kind, id);
    }
    return 0;
}
