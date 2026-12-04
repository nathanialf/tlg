/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_0020e690 resets (its body not traced): four
 * counted references, two pointers and a count, a name and a last pointer */
struct Record01344af0 {                       /* derived name */
    AtomicRef0045c470<Object016b9108> held0;  /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    void *unknown20;                          /* +0x20 */
    void *unknown28;                          /* +0x28 */
    int count30;                              /* +0x30 */
    Name name34;                              /* +0x34 */
    void *unknown38;                          /* +0x38 */

    void reset(); /* derived name */
};

/* derived name: the references dropped, the rest emptied */
void Record01344af0::reset()
{
    held0.clear();
    held8.clear();
    held10.clear();
    held18.clear();
    unknown20 = 0;
    unknown28 = 0;
    count30 = 0;
    name34.release();
    unknown38 = 0;
}
