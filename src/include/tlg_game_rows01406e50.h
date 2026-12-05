/* src/include/tlg_game_rows01406e50.h: a count and two arrays of values
 * filled from two rows of a table (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_ROWS01406E50_H
#define TLG_GAME_ROWS01406E50_H

#include "tlg_game_array01343a80.h"

/* derived names: a count and two locked arrays of that many values, made
 * with one value each (FUN_010b0530 and FUN_012bc3a0 construct them) and
 * filled from two rows of a table (FUN_010b3710 and FUN_012bf580, from rows
 * of 3, 4, 9 and 10). What the values mean is not traced. */
struct Rows01406e50 { /* derived name */
    Rows01406e50();

    unsigned count;              /* +0x0 */
    Array01343a80<float> first;  /* +0x8 */
    Array01343a80<float> second; /* +0x20 */

    /* derived name: both arrays made the row's length and the rows copied
     * in, the two arrays' values in turn */
    template <unsigned N> void set(const float (&rows)[2][N])
    {
        count = N;
        first.resize(N);
        second.resize(N);
        for (unsigned i = 0; i < N; ++i) {
            first[i] = rows[0][i];
            second[i] = rows[1][i];
        }
    }
};

#endif
