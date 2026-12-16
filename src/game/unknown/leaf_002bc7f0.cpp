/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7ff8.h"

/* derived names: the sensor stopped: a sensor that is set up (+0x24 is 1,
 * `cmp dword [r14+0x24], 1` at 0x2bc801) flags its node back (bit 2 set,
 * bit 1 cleared, the name at +0x298 emptied), then the ints cleared, the
 * objects at +0x30 released with the block kept (`mov dword [r14+0x38], 0`
 * at 0x2bc952 and no reallocation), the held object let go, the two
 * numbers and the name emptied and the node forgotten */
void FUN_002bc7f0(Object016a7ff8 *sensor) /* derived name */
{
    if (sensor->unknown24 != 1)
        return;
    if (sensor->node80) {
        sensor->node80->flags288 |= 4;
        sensor->node80->flags288 &= ~2;
        sensor->node80->name298 = Name();
    }
    sensor->unknown24 = 0;
    sensor->unknown28 = 0;
    sensor->unknown2c = 0;
    sensor->array30.removeAll();
    sensor->held48.clear();
    sensor->unknown50 = 0;
    sensor->unknown54 = 0;
    sensor->name58 = Name();
    sensor->node80 = 0;
}
