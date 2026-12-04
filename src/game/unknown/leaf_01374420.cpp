/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_00903940 and FUN_00903c90 destroy (their
 * bodies not traced): two counted references another thread may replace
 * and an array of values with no destructor (its elements not traced) */
struct Record01374420 /* derived name */
{
    ~Record01374420();

    AtomicRef0045c470<Object016b9108> held0; /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    Array05943280<u32> unknown10;            /* +0x10 */
};

/* derived name: the two references emptied by exchange first, then the
 * members destroyed, last first */
Record01374420::~Record01374420()
{
    held0.clear();
    held8.clear();
}
