/* src/include/tlg_game_object013f7ea0.h: the record whose destructor is
 * 0x13f7ea0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013F7EA0_H
#define TLG_GAME_OBJECT013F7EA0_H

#include "tlg_game_node.h"

/* derived names: the destructor of a record without a vtable: its members
 * are destroyed from the last to the first, each a counted reference
 * dropped with its pointer cleared first. The callers show a destructor
 * (0x13f7ea0 runs where a member, a local or an array's element is
 * destroyed: the part at +0x300 of Member0129f5b0, tlg_game_object016d6730.h,
 * and the member at +0x5590 of Object016c1520). The record's other fields
 * and the referenced objects' classes are not traced. */
struct Object013f7ea0 /* derived name */
{
    ~Object013f7ea0();

    u8 unknown0[0x18];
    Ref00503fb0<Object016b9108> unknown18; /* +0x18 */
    u8 unknown20[0xa8];
    Ref00503fb0<Object016b9108> unknownc8; /* +0xc8 */
};

#endif
