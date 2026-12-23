/* src/include/tlg_game_query01345900.h: a query of the world built on the
 * stack, and the batch of them the world's worker runs (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUERY01345900_H
#define TLG_GAME_QUERY01345900_H

#include "tlg_game_object01345900.h"
#include "tlg_game_object01388080.h"
#include "tlg_types.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_state0134b090.h"
#include "tlg_game_readlock.h"

/* derived names: a batch of queries handed to the world's worker (a
 * callback whose address the requester stores at 0x58235b0 beside the
 * batch, or called directly): the array and its count, and two ints set
 * in every query (+0x10 at the query's +0x0, +0xc at its +0x4) */
struct View010ef7f0 {     /* derived name */
    Member013455b0 *data; /* +0x0 */
    unsigned count;       /* +0x8 */
    int unknownc;         /* +0xc */
    int unknown10;        /* +0x10 */
};

#endif
