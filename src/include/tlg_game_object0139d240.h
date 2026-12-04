/* src/include/tlg_game_object0139d240.h: the object FUN_0139d240 puts back
 * to empty (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0139D240_H
#define TLG_GAME_OBJECT0139D240_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a name, a pointer, an int, a byte (set while the object
 * holds a request: FUN_00b75570 tests it) and two more bytes, and a counted
 * reference another thread may replace. The owner is not traced. */
struct Object0139d240 { /* derived name */
    u8 unknown0[0xc];
    Name name;                                   /* +0xc */
    void *unknown10;                             /* +0x10 */
    int unknown18;                               /* +0x18 */
    u8 unknown1c;                                /* +0x1c */
    u8 unknown1d;                                /* +0x1d */
    u8 unknown1e;                                /* +0x1e */
    AtomicRef0045c470<Object016b9108> unknown20; /* +0x20 */
};

void FUN_0139d240(Object0139d240 *self); /* derived name */

#endif
