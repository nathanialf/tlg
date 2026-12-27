/* derived names: the node transform FUN_0136b1f0 carries a vector through
 * (four rows, the last the translation) and the vector it reads (three
 * floats, as FUN_0136b1d0 reads them). */
#ifndef TLG_GAME_TRANSFORM0136B1F0_H
#define TLG_GAME_TRANSFORM0136B1F0_H

#include "tlg_game_matrix01343890.h"

struct Vector0136b1d0 { /* derived name */

    Vector0136b1d0() {}

    Vector0136b1d0(float x, float y, float z);

    float x;
    float y;
    float z;
};

/* derived name: out set to v carried through the matrix's rows, the last the translation
 * (FUN_0136b1f0, FUN_0079f570) */
void transformVector(Vector0136b1d0 *out, const Matrix01343890 &matrix, const Vector0136b1d0 &v);

#endif
