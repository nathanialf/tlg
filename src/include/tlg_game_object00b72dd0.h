/* src/include/tlg_game_object00b72dd0.h: the object FUN_00b72dd0 empties and
 * FUN_00b72c10 prepares (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00B72DD0_H
#define TLG_GAME_OBJECT00B72DD0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0139d500.h"

/* derived names: called beside FUN_00b753d0 (0xb73439, 0xb7365a), so most
 * likely a part of the subtitle system; the class is not traced. */
struct Object00b72dd0 { /* derived name */
    u8 unknown0[0x78];
    AtomicRef0045c470<Object016b9108> unknown78;          /* +0x78 */
    int unknown80;                                        /* +0x80 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown88; /* +0x88 */
    /* +0xa0: set to a new Object016d0108 by FUN_00b72c10 */
    AtomicRef0045c470<Object0139d500> unknowna0;
};

void FUN_00b72dd0(Object00b72dd0 *self); /* derived name */

#endif
