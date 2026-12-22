/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01382e60.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: slot 5 of Object016cd6e0 (and of the vtables at 0x16b1850,
 * 0x16b1898 and 0x16b18e0, which hold the same body): slot 6's result for
 * the same arguments, turned round when the flag at +0x24 is set: the word
 * tested for zero and the two references exchanged. The class's key
 * function, so this unit emits its vtable. */
Object01382e60 Object016cd6e0::slot5(Object016b85e0 *node, void *second)
{
    Object01382e60 result = slot6(node, second);
    if (inverted)
        return Object01382e60(result.status == 0,
                              Ref00503fb0<Object016b9108>(result.unknown10.get()),
                              Ref00503fb0<Object016b9108>(result.unknown8.get()));
    return result;
}
