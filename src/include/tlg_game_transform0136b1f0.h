/* derived names: the node transform FUN_0136b1f0 carries a vector through
 * (four rows, the last the translation) and the vector it reads (three
 * floats, as FUN_0136b1d0 reads them). */
#ifndef TLG_GAME_TRANSFORM0136B1F0_H
#define TLG_GAME_TRANSFORM0136B1F0_H

struct Vector0136b1d0 { /* derived name */
    float x;
    float y;
    float z;
};

struct Transform0136b1f0 { /* derived name */
    /* out set to v carried through the rows: the products of x and y
     * summed, then z's product with the translation */
    void apply(Vector0136b1d0 *out, const Vector0136b1d0 &v) const; /* derived name */

    float rows[4][4];
};

#endif
