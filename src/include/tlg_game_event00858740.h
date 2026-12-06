/* src/include/tlg_game_event00858740.h: the event the handler table filled
 * by the function at 0x851260 hands its callbacks (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_EVENT00858740_H
#define TLG_GAME_EVENT00858740_H

#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: two names at +0x10 and +0x14; FUN_008585f0 joins the part
 * of the first after its last slash and the second as "<a>/<b>"
 * (0x85861f, 0x85863a), FUN_00858740 takes the second alone (0x858764) */
struct Event00858740 { /* derived name */
    u8 unknown0[0x10];
    Name path; /* +0x10: derived name */
    Name name; /* +0x14 */
};

#endif
