/* src/include/tlg_game_holder013678f0.h: the object whose reset is FUN_013678f0
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_HOLDER013678F0_H
#define TLG_GAME_HOLDER013678F0_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object0136b4f0.h"
#include "tlg_game_record013625c0.h"

struct Group00773aa0; /* tlg_game_object00774560.h */

/* derived names: an object with two arrays (counted references at +0x10,
 * plain pointers at +0x28) and two of Record013625c0 at +0x220 and +0x2c0 */
struct Holder013678f0 { /* derived name */
    /* +0x0: the sensor's flags: what the character's step leaves of its sensorAvailableFlags
     * (FUN_00719c40, 0x71be7b) */
    int unknown0;
    u8 unknown4[0xc];
    Array05943280<Ref00503fb0<Counted00c14bc0>> references; /* +0x10 */
    Array05943280<Group00773aa0 *>
        pointers; /* +0x28: FUN_00773aa0 and FUN_007720f0 read its members as groups */
    u8 unknown40[0x40];
    Object0136b4f0
        object80; /* +0x80: read by FUN_0136b4f0 where FUN_00773aa0 asks it (derived name) */
    u8 unknown200[0x20];
    Record013625c0 record220; /* +0x220 */
    Record013625c0 record2c0; /* +0x2c0 */

    void reset(); /* derived name */
};

static_assert(sizeof(Holder013678f0) == 0x360, "two records of 0xa0 bytes behind +0x220");

#endif
