/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_source004afdb0.h"
#include "tlg_game_soldierkind.h"

/* derived names: the object FUN_004b7xxx (0x4b78d6) hands a source to:
 * the source's object and the source held at +0x28 and +0x30, and an int
 * at +0x38 */
struct Object004afdb0 /* derived name */
{
    /* 0x4afdb0: the source's object and the source held; a negative value
     * is the table's value for the source's kind, when the table has one */
    void take(Source004afdb0 *source, int value); /* derived name */

    u8 unknown0[0x28];
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
    AtomicRef0045c470<Object016b9108> held30; /* +0x30 */
    int unknown38;                            /* +0x38 */
};

void Object004afdb0::take(Source004afdb0 *source, int value)
{
    held28.set(source->held28.get());
    held30.set(source);
    if (value < 0)
        value = valueOfKind(source->kind58);
    unknown38 = value;
}
