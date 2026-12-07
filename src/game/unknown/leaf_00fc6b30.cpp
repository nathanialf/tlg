/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c0180.h"

/* derived names: the record FUN_00fc5d70 (the code after FUN_00fbecb0's, its
 * two callers in it) is given: floats at +0x4 to +0xc and two counts at
 * +0x64 and +0x68 it reads, 21 weights from +0x10 this function writes */
struct Record00fc6b30 { /* derived name */
    int unknown0;
    float unknown4;    /* +0x4 */
    float unknown8;    /* +0x8 */
    float unknownC;    /* +0xc */
    float weights[21]; /* +0x10 */
    int count64;       /* +0x64 */
    int count68;       /* +0x68 */
};

/* derived names: the record's 21 weights, the first 21 floats of the array
 * of `kind` (1 to 3 the arrays at +0x2b8, +0x2d0, +0x2e8, any other the one
 * at +0x2a0) times `scale`; the array's block is read again at each one (no
 * strict aliasing) */
// NONMATCHING: 73/77, same size (1 compile): the selection's compare order only. The base
// tests 3, 2, then 1 (`cmp edx, 3; je`), the build 1, 2, 3: SimplifyCFG makes the chain one
// switch and lowerWorkItem (SelectionDAGBuilder.cpp:7932) orders its cases by weight, equal
// here, so by value; the base's order needs case weights 3 > 2 > 1 or a chain left unmerged.
void Object016c0180::FUN_00fc6b30(Record00fc6b30 *record, int kind, float scale)
{
    Array01343a80<float> *values;
    if (kind == 3)
        values = &array2e8;
    else if (kind == 2)
        values = &array2d0;
    else if (kind == 1)
        values = &array2b8;
    else
        values = &array2a0;
    for (unsigned i = 0; i < 21; ++i)
        record->weights[i] = (*values)[i] * scale;
}
