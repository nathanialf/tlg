/* src/include/tlg_game_pair01364660.h: two ints set together (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PAIR01364660_H
#define TLG_GAME_PAIR01364660_H

/* derived name: two ints set together (one 8-byte store of the pair) */
struct Pair01364660 { /* derived name */

    /* left as they are until set (FUN_01360fd0 writes neither pair of its
     * first record before the reset) */
    Pair01364660() {}

    Pair01364660(int first, int second) : first(first), second(second) {}

    int first;  /* +0x0 */
    int second; /* +0x4 */
};

#endif
