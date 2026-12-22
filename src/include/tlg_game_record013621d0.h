/* src/include/tlg_game_record013621d0.h: an int, a counted reference and two
 * names reset as one (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD013621D0_H
#define TLG_GAME_RECORD013621D0_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a record put back to empty: the int at +0x0 cleared, the
 * counted reference at +0x8 emptied by compare-and-swap and the names at
 * +0x10 and +0x14 released. The record's class is not traced. */
struct Record013621d0 {                         /* derived name */
    int unknown0;                               /* +0x0 */
    AtomicRef0045c470<Object016b9108> unknown8; /* +0x8 */
    Name unknown10;                             /* +0x10 */
    Name unknown14;                             /* +0x14 */

    void reset(); /* derived name: FUN_013621d0 (leaf_013621d0.cpp) */
};

#endif
