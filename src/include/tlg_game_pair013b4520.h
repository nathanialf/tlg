/* src/include/tlg_game_pair013b4520.h: a pair of floats held in arrays and
 * compared member by member (game region; docs/TARGETS.md). Every name here
 * is derived: the executable is stripped and no string names them.
 * FUN_013b4520 searches an array of them with two `vucomiss` and copies one
 * as two 4-byte moves. */
#ifndef TLG_GAME_PAIR013B4520_H
#define TLG_GAME_PAIR013B4520_H

struct Pair013b4520 { /* derived name */
    float x;          /* +0x0 */
    float y;          /* +0x4 */

    Pair013b4520() {}

    Pair013b4520(const Pair013b4520 &o) : x(o.x), y(o.y) {}

    Pair013b4520 &operator=(const Pair013b4520 &o)
    {
        x = o.x;
        y = o.y;
        return *this;
    }

    bool operator==(const Pair013b4520 &o) const
    {
        return x == o.x && y == o.y;
    }
};

#endif
