/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1928.h"

/* derived name: slot 6 of Object016b1928: each child's slot 5 asked in
 * turn, the first result whose word is not zero returned as it is (made in
 * the caller's slot, 0x9f37e2: `cmp dword [r13], 0; jne`), the others
 * destroyed (FUN_01382e60), the array's bounds read once (`mov ebx, [rsi+0x30]`
 * before the walk); with none, a result over the reference at +0x40 */
Object01382e60 Object016b1928::slot6(Object016b85e0 *node, void *second)
{
    for (Ref00503fb0<Object016b1928> &child : children) {
        Object01382e60 result = child.get()->slot5(node, second);
        if (result.status)
            return result;
    }
    Ref00503fb0<Object016b9108> otherwise(held40); /* derived name */
    return Object01382e60(0, otherwise.get());
}
