/* src/include/tlg_game_triple00d0da20.h: three floats kept in an array
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRIPLE00D0DA20_H
#define TLG_GAME_TRIPLE00D0DA20_H

/* derived names: three 4-byte values copied one by one (FUN_013cb600
 * clears a local of it, the first by a 4-byte store and the other two by
 * one 8-byte store, has FUN_00c8e050 fill it and appends it at 0x13cb90e);
 * the block aligned 4. Compared as floats, x, y, then z (FUN_013b4990's
 * searches: `vucomiss xmm0, [rdi]; jne`, then +4 and +8), and assigned one
 * field at a time (its case 0: three 4-byte moves, where a whole copy of
 * the 12 bytes would be one 8-byte and one 4-byte move) */
struct Triple00d0da20 { /* derived name */
    float x;            /* +0x0 */
    float y;            /* +0x4 */
    float z;            /* +0x8 */

    Triple00d0da20() {}

    Triple00d0da20(const Triple00d0da20 &o) : x(o.x), y(o.y), z(o.z) {}

    Triple00d0da20 &operator=(const Triple00d0da20 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }

    bool operator==(const Triple00d0da20 &o) const
    {
        return x == o.x && y == o.y && z == o.z;
    }
};

#endif
