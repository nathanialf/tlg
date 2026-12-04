/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a change from one object to another over time: the object
 * left at +0x0, the one taken at +0x8 (counted references exchanged), the
 * time at +0x10 and a state at +0x18; the rest not traced */
struct Blend01367c70 {                       /* derived name */
    AtomicRef0045c470<Object016b9108> from0; /* +0x0 */
    AtomicRef0045c470<Object016b9108> to8;   /* +0x8 */
    float time10;                            /* +0x10 */
    u8 unknown14[0x4];
    int state18; /* +0x18: 1 once a new object is taken, 0 otherwise */
};

/* derived name: `target` taken over `duration` (called from FUN_00719c40 and
 * FUN_00b02470): a new target moves the current one to +0x0 and restarts
 * the time; the same one only adds the duration */
void FUN_01367c70(Blend01367c70 *blend, Object016b9108 *target, float duration)
{
    blend->state18 = 0;
    if (blend->to8.get() != target) {
        blend->from0.set(blend->to8.get());
        blend->to8.set(target);
        blend->state18 = 1;
        blend->time10 = 0;
    }
    blend->time10 += duration;
}
