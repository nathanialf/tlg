/* src/include/tlg_game_object01362440.h: an int, two counted references and a
 * name reset as one (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01362440_H
#define TLG_GAME_OBJECT01362440_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a record put back to empty: the int at +0x0 cleared, the
 * two exchanged references behind it emptied and the name after them
 * released. The classes are not traced. */
struct Object01362440 {                          /* derived name */
    int unknown0;                                /* +0x0 */
    AtomicRef0045c470<Object016b9108> unknown8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> unknown10; /* +0x10 */
    Name unknown18;                              /* +0x18 */

    void reset(); /* derived name: FUN_01362440 (leaf_01362440.cpp) */
};

#endif
