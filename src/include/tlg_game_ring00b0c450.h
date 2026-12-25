/* src/include/tlg_game_ring00b0c450.h: a character's history of its collider's penetrations (game
 * region; docs/TARGETS.md). Every name here is derived but the two the script function's message
 * gives ("state" and "hit_rb_name", FUN_007d8880, 0x15ab63a). */
#ifndef TLG_GAME_RING00B0C450_H
#define TLG_GAME_RING00B0C450_H

#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_types.h"

/* derived names: the object whose name the record keeps, at +0xc */
struct Owner00b0c450 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
};

/* derived names: one record of the ring, 0x50 bytes: three points, five
 * values and the owner's name */
struct Entry00b0c450 { /* derived name */
    Vector4 a;         /* +0x0 */
    Vector4 b;         /* +0x10 */
    Vector4 c;         /* +0x20 */
    int unknown30;     /* +0x30 */
    int unknown34;     /* +0x34 */
    int unknown38;     /* +0x38 */
    int unknown3c;     /* +0x3c */
    int used40;        /* +0x40: 1 once written */
    int state;         /* +0x44: "state", one of the proxy states' names (0x7d8b4d) */
    Name hitRbName;    /* +0x48: "hit_rb_name" (0x7d8b62) */
};

/* derived names: a ring of 60 records (FUN_00b07b90 passes the one at +0x9360
 * of its object) and the index of the next one written */
struct Ring00b0c450 {          /* derived name */
    Entry00b0c450 entries[60]; /* +0x0 */
    unsigned next;             /* +0x12c0 */

    void FUN_01368950(); /* derived name: the ring emptied (0x723ed2) */

    void add(const Vector4 &a, const Vector4 &b, const Vector4 &c, int p, int q, int r, int s,
             int t, const Owner00b0c450 *owner);

    /* the place written ahead of one, the last ahead of the first (FUN_007d8880, twice: from the
     * next one, 0x7d89ad to 0x7d89b2, and from each in turn, 0x7d8b9d to 0x7d8ba4) */
    static unsigned before(unsigned index) /* derived name */
    {
        return index == 0 ? 59 : index - 1;
    }
};

#endif
