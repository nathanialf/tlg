/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: the class of the references of Holder004b6a80, one no
 * other array holds: their array's clear(unsigned) is in line in reset()
 * with its 64 (cookbook 6801) */
struct Element004b6a80 : Object016b9108 {};

/* derived name: the array of references with an int of its own in the
 * array's tail padding at +0x14 (the references follow at +0x18; as
 * Array002e2940 of tlg_game_object016a8228.h) */
struct Objects004b6a80 : Array05943280<Ref00503fb0<Element004b6a80>> { /* derived name */
    int unknown14;                                                     /* +0x14 */
};

/* derived names: the object FUN_0047e690 makes and keeps at +0x50 of its
 * owner (an array of counted references, an int, two references another
 * thread may replace: the constructor clears +0x14 to +0x28 in line before
 * it calls reset()); FUN_0047f7e0 resets it again before it drops it */
struct Holder004b6a80 { /* derived name */
    void reset();       /* derived name: FUN_004b6a80 */

    Objects004b6a80 objects;                  /* +0x0, its int at +0x14 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    AtomicRef0045c470<Object016b9108> held20; /* +0x20 */
};

/* derived name: the array emptied with room for 64 references (clear(64),
 * in line), then the two references emptied by compare-and-swap */
void Holder004b6a80::reset()
{
    objects.clear(64);
    held18.clear();
    held20.clear();
}
