/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_001db8b0 and FUN_0020e690 reset (their bodies
 * not traced): an array of names, a pointer, four counted references and
 * from +0x40 six pointers and a count, all cleared */
struct Record013447a0 {                       /* derived name */
    Array05943280<Name> names0;               /* +0x0 */
    void *unknown18;                          /* +0x18 */
    AtomicRef0045c470<Object016b9108> held20; /* +0x20 */
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
    AtomicRef0045c470<Object016b9108> held30; /* +0x30 */
    AtomicRef0045c470<Object016b9108> held38; /* +0x38 */
    void *unknown40;                          /* +0x40 */
    void *unknown48;                          /* +0x48 */
    void *unknown50;                          /* +0x50 */
    void *unknown58;                          /* +0x58 */
    void *unknown60;                          /* +0x60 */
    void *unknown68;                          /* +0x68 */
    int unknown70;                            /* +0x70 */

    void reset(); /* derived name */
};

/* derived name: the names released with the block given back, the
 * references dropped, the rest cleared */
void Record013447a0::reset()
{
    names0.clear(0);
    unknown18 = 0;
    held20.clear();
    held28.clear();
    held30.clear();
    held38.clear();
    unknown40 = 0;
    unknown48 = 0;
    unknown50 = 0;
    unknown58 = 0;
    unknown60 = 0;
    unknown68 = 0;
    unknown70 = 0;
}
