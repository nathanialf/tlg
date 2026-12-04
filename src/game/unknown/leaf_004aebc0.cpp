/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: the object at +0x88 of FUN_004aafd0's object, which
 * lowers the count at +0xc4 before it calls FUN_004aebc0: five counted
 * references another thread may replace, and two counts that keep them
 * (signed: `jg`) */
struct Object004aebc0 { /* derived name */
    u8 unknown0[0x78];
    AtomicRef0045c470<Counted00c14bc0> held78; /* +0x78 */
    AtomicRef0045c470<Counted00c14bc0> held80; /* +0x80 */
    u8 unknown88[0x8];
    AtomicRef0045c470<Counted00c14bc0> held90; /* +0x90 */
    AtomicRef0045c470<Counted00c14bc0> held98; /* +0x98 */
    AtomicRef0045c470<Counted00c14bc0> heldA0; /* +0xa0 */
    u8 unknownA8[0x18];
    int unknownC0; /* +0xc0 */
    int unknownC4; /* +0xc4 */
};

/* derived name: with neither count above zero, the references cleared,
 * the one at +0x80 last */
void FUN_004aebc0(Object004aebc0 *object) /* derived name */
{
    if (object->unknownC0 > 0 || object->unknownC4 > 0)
        return;
    object->held78.clear();
    object->held90.clear();
    object->held98.clear();
    object->heldA0.clear();
    object->held80.clear();
}
