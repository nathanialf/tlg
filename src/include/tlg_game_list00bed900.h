/* src/include/tlg_game_list00bed900.h: the object at +0xb8 of the one at
 * 0x5938c40 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LIST00BED900_H
#define TLG_GAME_LIST00BED900_H

#include "tlg_types.h"
#include "tlg_game_object016b7e18.h"
#include "tlg_game_object016c8000.h"
#include "tlg_game_objectlist.h"
#include "tlg_sce_kernel.h"

/* derived names: the object at +0xb8 of the one at 0x5938c40, as far as
 * FUN_00bed710 and FUN_00bed900 read it: a mutex at +0x8 and a busy flag
 * at +0x10 held around the change (as the list of leaf_00d62e30.cpp), the
 * list of the Object016c8000 at +0x48 (its lock at +0x7c: 0xbed794) and the
 * list of the Object016b7e18 at +0x80, one after the other */
struct List00bed900 { /* derived name */
    u8 unknown0[0x8];
    pthread_mutex_t mutex; /* +0x8 */
    int busy;              /* +0x10 */
    u8 unknown14[0x34];
    ObjectList00ce2900<Object016c8000> objects48; /* +0x48 */
    ObjectList00ce2900<Object016b7e18> objects80; /* +0x80 */
};

#endif
