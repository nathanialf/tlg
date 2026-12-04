/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner002d9ae0.h"

/* FUN_002d9ae0: a referenced object, its +0x30 cleared, then added unless
 * the array holds it (the elements compared first, the count read once,
 * then the count raised from it, the block grown when it is full and the
 * reference copied: its count raised unless the object is released) */
void Owner002d9ae0::add(const Ref00503fb0<Value002d9ae0> &value)
{
    if (Value002d9ae0 *object = value.get()) {
        object->unknown30 = 0;
        if (!values.contains(value))
            values.push(value);
    }
}
