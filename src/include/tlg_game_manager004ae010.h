/* src/include/tlg_game_manager004ae010.h: the manager at +0x88 of the holder of the soldiers
 * (tlg_game_soldiers00481ec0.h) (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MANAGER004AE010_H
#define TLG_GAME_MANAGER004AE010_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b3ae8.h"
#include "tlg_game_object016b9108.h"

struct Entry0046de30; /* tlg_game_target004ad600.h */

/* derived names: the record at +0x88 of the record at +0x900 of the record
 * at +0x38 of the object at 0x57c9390, the first argument of FUN_004ae010;
 * "Marker.fire.enter" (FUN_004ad190) hands it its own object at +0xa8 */
struct Manager004ae010 { /* derived name */
    /* +0x0: the entries, read under the array's lock at +0x14 (FUN_0046de30:
     * the count at +0x8, the block at +0x0 read again at each entry) */
    Array01343a80<Entry0046de30 *> entries;
    /* +0x18: the objects FUN_004ae010 and FUN_004ae230 make, appended under
     * the array's own lock (+0x2c) */
    Array01343a80<Object016b3ae8 *> objects18;
    u8 unknown30[0x48];
    /* +0x78 to +0xa0: five counted references another thread may replace,
     * cleared by FUN_004aebc0 when neither count at +0xc0 and +0xc4 is
     * above zero (leaf_004aebc0.cpp) */
    AtomicRef0045c470<Counted00c14bc0> held78; /* +0x78 */
    AtomicRef0045c470<Counted00c14bc0> held80; /* +0x80 */
    /* +0x88: a counted reference another thread may replace, cleared when
     * the count at +0xc8 runs out (Object016aec68's destructor,
     * leaf_00837640.cpp) */
    AtomicRef0045c470<Counted00c14bc0> held88;
    AtomicRef0045c470<Counted00c14bc0> held90; /* +0x90 */
    AtomicRef0045c470<Counted00c14bc0> held98; /* +0x98 */
    AtomicRef0045c470<Counted00c14bc0> heldA0; /* +0xa0 */
    /* +0xa8: the object "Marker.fire.enter" (FUN_004ad190) hands
     * FUN_004ae010, exchanged by FUN_004aeee0 */
    AtomicRef0045c470<Object016b9108> unknowna8;
    u8 unknownb0[0x10];
    int unknownC0;  /* +0xc0 */
    int unknownC4;  /* +0xc4 */
    int unknownC8;  /* +0xc8: lowered by Object016aec68's destructor */
    bool unknownCC; /* +0xcc: set, FUN_004ae010 and FUN_004ae230 make nothing */
};

#endif
