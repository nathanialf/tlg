/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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

/* FUN_0140b710: no count yet, one value in each array */
Rows01406e50::Rows01406e50() : count(0)
{
    first.resize(1);
    second.resize(1);
}

/* FUN_01406e50, FUN_01406f80, FUN_014072a0 and FUN_014070d0 */
template void Rows01406e50::set<3>(const float (&rows)[2][3]);
template void Rows01406e50::set<4>(const float (&rows)[2][4]);
template void Rows01406e50::set<9>(const float (&rows)[2][9]);
template void Rows01406e50::set<10>(const float (&rows)[2][10]);
