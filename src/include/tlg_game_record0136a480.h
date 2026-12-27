/* src/include/tlg_game_record0136a480.h: the request a body's mover queues
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0136A480_H
#define TLG_GAME_RECORD0136A480_H

#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the element of an array appended to by FUN_007204d0,
 * FUN_00728510, FUN_00728ac0, FUN_00774950 and more (Object0136b6f0's at
 * +0xb0): an 8-byte word (the component FUN_00774950 found), a rotation, a
 * point and an offset, 16-byte aligned and copied lane by lane, then two
 * ints (one 8-byte move in the append's copy, FUN_0136a480) */
struct Record0136a480 { /* derived name */
    void *unknown0;     /* +0x0 */
    Float4A unknown10;  /* +0x10: a rotation */
    Float4A unknown20;  /* +0x20: a point */
    Float4A unknown30;  /* +0x30: an offset */
    int unknown40;      /* +0x40 */
    int unknown44;      /* +0x44 */
};

/* derived names: the requests' list, Object0136b6f0's at +0xb0. Its add() is a function of its own
 * (FUN_0136a480), not the array's instance: it returns the new element's index (`mov eax, r14d`,
 * 0x136a58c) though no read of it was found behind its ten calls, where the link drops an unread
 * return from an instance it has made local (FUN_00d0da20) */
struct RequestList0136a480 : Array05943280<Record0136a480> { /* derived name */
    unsigned add(const Record0136a480 &request);             /* FUN_0136a480 */
};

#endif
