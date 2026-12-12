/* src/include/tlg_game_object00bdb150.h: a compute pass of the renderer in
 * three dispatches and what FUN_00bdb150 reads to run it (game region;
 * docs/TARGETS.md). Every name here is derived: the executable is stripped
 * and no string names them. All offsets are read from FUN_00bdb150. */
#ifndef TLG_GAME_OBJECT00BDB150_H
#define TLG_GAME_OBJECT00BDB150_H

#include "tlg_types.h"
#include "tlg_math.h"

class JsBuffer;
class JsContext;
class JsShaderResourceView;
class JsUnorderedAccessView;

struct Matrix00bdb150 { /* derived name */
    Float4 rows[4];
};

struct Rows00bdb150 { /* derived name: three rows of four */
    float m[3][4];
};

/* the first three columns of a matrix's four rows as three rows of four */
inline Rows00bdb150 transposed(const Matrix00bdb150 &matrix) /* derived name */
{
    Rows00bdb150 rows;
    for (int j = 0; j < 4; ++j) {
        rows.m[0][j] = matrix.rows[j].x;
        rows.m[1][j] = matrix.rows[j].y;
        rows.m[2][j] = matrix.rows[j].z;
    }
    return rows;
}

struct Int4x00bdb150 { /* derived name: four ints */
    int x;             /* +0x0 */
    int y;             /* +0x4 */
    int z;             /* +0x8 */
    int w;             /* +0xc */

    Int4x00bdb150(int x_, int y_, int z_, int w_) : x(x_), y(y_), z(z_), w(w_) {}
};

/* the object the block names at +0x298: four ints from +0x1f0 */
struct Target00bdb150 { /* derived name */
    u8 unknown0[0x1f0];
    int unknown1f0; /* +0x1f0 */
    int unknown1f4; /* +0x1f4 */
    int unknown1f8; /* +0x1f8 */
    int unknown1fc; /* +0x1fc */
};

/* the block given on the stack */
struct Block00bdb150 {      /* derived name */
    Matrix00bdb150 matrix0; /* +0x0 */
    u8 unknown40[0x40];
    Matrix00bdb150 matrix80; /* +0x80 */
    u8 unknownc0[0x298 - 0xc0];
    const Target00bdb150 *target298; /* +0x298 */
};

/* the record given sixth: two ints */
struct Record00bdb150 { /* derived name */
    u8 unknown0[0x18];
    int unknown18; /* +0x18 */
    u8 unknown1c[0x40 - 0x1c];
    int unknown40; /* +0x40 */
};

/* the constant buffer's contents (0xb0 bytes) */
struct Constants00bdb150 {   /* derived name */
    Matrix00bdb150 matrix0;  /* +0x0 */
    Rows00bdb150 rows40;     /* +0x40 */
    Int4x00bdb150 unknown70; /* +0x70 */
    int size[4];             /* +0x80 */
    Float4 unknown90;        /* +0x90 */
    Int4x00bdb150 unknowna0; /* +0xa0: the record's two ints and two zeros */
};

class Object00bdb150 /* derived name */
{
  public:
    void FUN_00bdb150(JsContext *context, JsShaderResourceView *view0, JsShaderResourceView *view1,
                      JsShaderResourceView *view2, const Record00bdb150 *record,
                      const Block00bdb150 *block); /* derived name */

  private:
    int size[4]; /* +0x0: the groups across and down first */
    u8 unknown10[0x10];
    JsUnorderedAccessView *access20; /* +0x20 */
    u8 unknown28[0x20];
    JsUnorderedAccessView *access48; /* +0x48 */
    JsUnorderedAccessView *access50; /* +0x50 */
    u32 groups58;                    /* +0x58 */
    u8 unknown5c[0xc];
    JsShaderResourceView *view68;    /* +0x68 */
    JsUnorderedAccessView *access70; /* +0x70 */
    u8 unknown78[0x8];
    JsUnorderedAccessView *access80; /* +0x80 */
    u8 unknown88[0x10];
    JsUnorderedAccessView *access98; /* +0x98 */
    Constants00bdb150 constants;     /* +0xa0 */
    JsBuffer *buffer150;             /* +0x150 */
};

#endif
