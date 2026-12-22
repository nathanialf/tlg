/* src/include/tlg_game_edge013e9b40.h: the edges of nodes in reach of a lift's
 * hands (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_EDGE013E9B40_H
#define TLG_GAME_EDGE013E9B40_H

#include "tlg_game_array.h"
#include "tlg_game_contact00ff5660.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_types.h"

/* derived names: an edge of a node, in the node's space: 64 bytes, its two
 * ends (each copied whole, `vmovaps` at 0xff3619 and 0xff3696), its normal and
 * the node, a reference at +0x30 (0x13e9b40: `shl rax, 6; mov r15,
 * [rcx+rax+0x30]`), its class the node's own (each lane of its position read
 * at the node's own address, 0xff31f6, 0xff3215, 0xff324a) */
struct Entry013e9b40 /* derived name */
{
    Contact00ff5660 contact;          /* +0x0 */
    Ref00503fb0<Object016b85e0> node; /* +0x30 */
    u8 unknown38[0x8];
};

/* the array: its destructor is a function of its own in the executable
 * (0x13e9b40), as those of tlg_game_object0139b6b0.h */
typedef Array05943280<Entry013e9b40> Object013e9b40; /* derived name */

#endif
