/* src/include/tlg_game_markerevent00ad3090.h: the event a marker's handler
 * is called with (game region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_MARKEREVENT00AD3090_H
#define TLG_GAME_MARKEREVENT00AD3090_H

#include "tlg_game_name.h"

/* the event a marker's handler is called with: FUN_00ad3090 builds two
 * tables of handlers, each entry a name and the address of the function
 * called with the event (the first of 45 entries at 0x582c7c0, the second
 * of 17 at 0x582ca90, leaf_00ad11a0.cpp). Every handler takes the event,
 * those that do not read it included (FUN_00ad0a70, FUN_00ad2020). */
struct MarkerEvent00ad3090 { /* derived name */
    u8 unknown0[0xc];
    Name unknownc;  /* +0xc: the first of the three names FUN_00ad4580 takes (FUN_00ad06b0) */
    Name unknown10; /* +0x10: the object the event is about */
    Name
        unknown14; /* +0x14: a second name (0xad06d0 adds it to the component's, through FUN_01344a20) */
};

/* a marker's handler, as the tables hold it */
typedef void (*MarkerHandler00ad3090)(MarkerEvent00ad3090 *event); /* derived name */

/* an entry of the tables, 16 bytes: the event's name and its handler, null
 * for an event that has none; each table ends with the empty name (the array
 * destructors FUN_00ad4a80 and FUN_00ad4af0 release the names, 16 bytes
 * apart). FUN_0047e690 reads both tables. */
struct MarkerHandlerEntry00ad3090 { /* derived name */
    Name name;                      /* +0x0 */
    MarkerHandler00ad3090 handler;  /* +0x8 */
};

extern MarkerHandlerEntry00ad3090 D_582c7c0[45];
extern MarkerHandlerEntry00ad3090 D_582ca90[17];

/* called by FUN_00ad06b0 and FUN_00ad1ca0 with the event's fields at +0xc,
 * +0x10 and +0x14; by FUN_00ad1ec0, FUN_00ad1ed0 and FUN_00ad1ee0 with the
 * event and two 32-bit flags */
void FUN_00ad4580(Name *first, Name *second, Name *third); /* derived name */
void FUN_00ad47b0(MarkerEvent00ad3090 *event, int, int);   /* derived name */

#endif
