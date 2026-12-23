/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8688.h"

extern const char D_15cb414[7];
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */
extern const Type00503fb0 *D_5814678; /* derived name */

/* derived name: the references filled when empty: the node the string at
 * 0x15cb414 names (findNamed with the node's type, the name dropped after
 * the exchange), then, when a node is held, its first component of the
 * type D_5814678 points to (nextComponent from the first on: the drop's
 * address folded, `lock dec dword [r14+0x30]`; the cursor, a local handed
 * to a function of another unit, is why the last release is a call at
 * 0x332fbf and no jump) */
void Object016a8688::FUN_00332d10()
{
    if (!held28.get())
        held28.set(findNamed<Object016b85e0>(Name(D_15cb414), D_5939080));
    if (Object016b85e0 *node = held28.get()) {
        if (!held30.get()) {
            unsigned next = 0;
            held30.set(node->nextComponent(D_5814678, next));
        }
    }
}
