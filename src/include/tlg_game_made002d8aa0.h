/* src/include/tlg_game_made002d8aa0.h: what FUN_002d8aa0 makes for the
 * condor's controller from two paths' points (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_MADE002D8AA0_H
#define TLG_GAME_MADE002D8AA0_H

#include "tlg_game_object016a8430.h"
#include "tlg_game_record002db4b0.h"

/* derived names: what FUN_002d8aa0 makes, its flags at +0x289 */
struct Made002d8aa0 /* derived name */
{
    u8 unknown0[0x289];
    u8 flags; /* +0x289 */
};

Made002d8aa0 *FUN_002d8aa0(const char *name, const char *kind, Object016a8430 *object,
                           Array05943280<Record002db4b0> *forward,
                           Array05943280<Record002db4b0> *backward, int mode); /* derived name */

#endif
