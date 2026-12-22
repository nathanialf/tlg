/* src/include/tlg_game_makebuffer.h: the maker of a StreamBuffer's object
 * (game region; docs/TARGETS.md). Defined out of line beside that object's
 * destructor (leaf_00b893e0.cpp); the link inlines it at every call and the
 * executable keeps no copy. A unit that calls it sees one call at its own
 * stage: FUN_00d243e0 and FUN_00d24510 read their +0x80 again only behind
 * it, where all its paths have met (0xd24496, 0xd245c6). Every name here is
 * derived. */
#ifndef TLG_GAME_MAKEBUFFER_H
#define TLG_GAME_MAKEBUFFER_H

#include "tlg_game_object016b7108.h"
#include "tlg_game_object016baa48.h"

/* derived names: the object of the element, made and filled from it with
 * the kind given when it has none yet (FUN_00b89580); null for no element
 * and when the filling fails, the object then deleted (0x8f4760 to
 * 0x8f47cd: `xor ebx, ebx` after the delete) */
Object016b7108 *makeBufferObject(Object016baa48 *element, int kind); /* derived name */

#endif
