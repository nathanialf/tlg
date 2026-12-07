/* src/include/tlg_game_track00c12650.h: an animation's track of markers
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRACK00C12650_H
#define TLG_GAME_TRACK00C12650_H

#include "tlg_game_object016b7c98.h"
#include "tlg_game_readlock.h"

/* derived names: FUN_00586470's track: its lock at +0x50 and its markers
 * at +0x70 (the count at +0x78), read under the lock by FUN_00c12650,
 * FUN_00c127a0 and FUN_00587d10 */
struct Track00c12650 { /* derived name */
    u8 unknown0[0x50];
    ReadLock01331c10 lock; /* +0x50 */
    u8 unknown54[0x1c];
    Object016b7c98 **keys; /* +0x70 */
    unsigned keyCount;     /* +0x78 */
};

#endif
