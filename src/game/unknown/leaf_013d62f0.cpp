/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016beeb0.h"
#include "tlg_game_selector013d3ca0.h"
#include <functional>

/* derived names: a speed's rate set from the period a selection holds for a
 * key, or from the speed's own period when the selection holds none.
 * FUN_00f602f0 holds it twice, inlined (0xf60ba5 to 0xf60c47 and 0xf60c47 to
 * 0xf60ce9: the selections at +0x5f0 and +0x640 of its object, the speeds at
 * +0x288 and +0x2c0 of the object's owner, one key), and both copies store the
 * same two vtables (0x16d3a40 at 0xf60bac and 0xf60c4e, 0x16d3a90 at 0xf60bcc
 * and 0xf60c66): the two function objects are written once. Their copies are
 * FUN_013d62f0 and FUN_013d6360, their calls FUN_013d6330 and FUN_013d63a0.
 * FUN_00f320c0's run (leaf_00f33190.cpp) makes the same pair of its own. */
void selectPeriod(Selector013d3ca0<float> &selector, int key,
                  Speed00f320c0 *speed) /* derived name */
{
    selector.select(
        key, [speed](float period) { speed->setPeriod(period); },
        [speed]() { speed->setPeriod(speed->period2c); });
}
