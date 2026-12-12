/* src/include/tlg_game_list00d62e30.h: the object at +0x100 of the one at
 * 0x5938c40, as far as its list adds read it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LIST00D62E30_H
#define TLG_GAME_LIST00D62E30_H

#include "tlg_types.h"
#include "tlg_game_objectlist.h"
#include "tlg_sce_kernel.h"

class Object016ba7c0; /* tlg_game_object016ba7c0.h */
class Object016ba7f8; /* tlg_game_object016ba7f8.h */
class Object016ba888; /* tlg_game_object016ba888.h */

/* derived names: a mutex at +0x8 and a busy flag at +0x10 held around a
 * change (as the list of leaf_00a08bb0.cpp), the list of the Object016ba888
 * at +0x18 (FUN_00d62af0), the list of the Object016ba7f8 at +0x50
 * (FUN_00d62c90) and the list of the Object016ba7c0 at +0xc0
 * (FUN_00d62e30) */
struct List00d62e30 { /* derived name */
    u8 unknown0[0x8];
    pthread_mutex_t mutex; /* +0x8 */
    int busy;              /* +0x10 */
    u8 unknown14[0x4];
    ObjectList00ce2900<Object016ba888> objects18; /* +0x18 */
    ObjectList00ce2900<Object016ba7f8> objects50; /* +0x50 */
    u8 unknown88[0x38];
    ObjectList00ce2900<Object016ba7c0> objectsc0; /* +0xc0 */
};

#endif
