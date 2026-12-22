/* src/include/tlg_game_sprite00b659c0.h: the animated cell of a sheet
 * (leaf_00b659c0.cpp), with its placement of two dimensions (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SPRITE00B659C0_H
#define TLG_GAME_SPRITE00B659C0_H

#include "tlg_types.h"
#include "tlg_lua_bindings.h"

/* derived names: the width and the height of one cell of a sheet of 16 by
 * 16 cells, in texture units: set by the static initializer FUN_00b66e00
 * (0xb66fac: D_5835490 times a constant; 0xb66fb4: 1/16) and read by the
 * frame functions of 0xa5fe00 and 0xb62600 */
extern float D_5835324;
extern float D_5835328;

/* derived names: a point of two floats, copied a float at a time */
struct Point0139c660 { /* derived name */

    Point0139c660() {}

    Point0139c660(float x, float y) : x(x), y(y) {}

    /* a float at a time (0xa5dd96 to 0xa5dda5, 0xa5dde4 to 0xa5ddf3: a
     * member made from the origin before the members after it) */
    Point0139c660(const Point0139c660 &other) : x(other.x), y(other.y) {}

    Point0139c660 &operator=(const Point0139c660 &other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }

    /* the origin, a guarded static of its own (guard 0x5834448) */
    static const Point0139c660 &zero() /* derived name */
    {
        static const Point0139c660 D_5834450(0.0f, 0.0f);
        return D_5834450;
    }

    float x; /* +0x0 */
    float y; /* +0x4 */
};

/* derived names: three rows of three floats */
struct Matrix0139c660 { /* derived name */

    Matrix0139c660() {}

    Matrix0139c660(float m00, float m01, float m02, float m10, float m11, float m12, float m20,
                   float m21, float m22)
    {
        m[0][0] = m00;
        m[0][1] = m01;
        m[0][2] = m02;
        m[1][0] = m10;
        m[1][1] = m11;
        m[1][2] = m12;
        m[2][0] = m20;
        m[2][1] = m21;
        m[2][2] = m22;
    }

    /* the identity, a guarded static of its own (guard 0x58352e8) */
    static const Matrix0139c660 &identity() /* derived name */
    {
        static const Matrix0139c660 D_5835300(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        return D_5835300;
    }

    /* derived name: the product of two placements of two dimensions,
     * a's rows times b's upper two by two (the third column 0, 0, 1) */
    void setProduct(const Matrix0139c660 &a, const Matrix0139c660 &b)
    {
        for (int i = 0; i < 3; ++i) {
            m[i][0] = a.m[i][0] * b.m[0][0] + a.m[i][1] * b.m[1][0];
            m[i][1] = a.m[i][0] * b.m[0][1] + a.m[i][1] * b.m[1][1];
            m[i][2] = 0.0f;
        }
        m[2][2] = 1.0f;
    }

    float m[3][3];
};

/* derived names: an animation of a sheet: its first cell (the row in the
 * high nibble) and its count of frames */
struct Animation00b659c0 { /* derived name */
    u8 firstCell;          /* +0x0 */
    u8 frameCount;         /* +0x1 */
};

/* derived name: the three animations of a kind of sprite, a row of the
 * table at 0x14f0eb0 indexed by the sprite's id (FUN_00b62340,
 * FUN_00b66bf0) */
struct AnimationSet00b659c0 { /* derived name */
    Animation00b659c0 animations[3];
};

/* derived names: an animated cell of a sheet and its placement of two
 * dimensions, the class whose vtable is at 0x16b6b50 (slot 0 0xb659b0; its
 * destructor 0xb65860 does nothing, 0xb65870 is the deleting one). Made with
 * no kind (0xa5dda8 to 0xa5de36: the vtable's pointer before the position, so
 * the placement's fields are the class's own), then set up by FUN_00b65880.
 * FUN_0139c660 makes the matrices from the flags at +0x1c, which say what
 * changed, all of it at first, the scale and the angle. */
struct Sprite00b659c0 { /* derived name */

    Sprite00b659c0()
        : id(-1), position(Point0139c660::zero()), angle(0.0f), scale(0.0f), changed(0),
          unknowncc(-1), rate(1.0f), timer(0.0f), frame(0), animation{0, 0}
    {
    }

    /* derived name; slot 0, FUN_00b659b0: the sprite given back (id -1) */
    virtual void release();
    virtual ~Sprite00b659c0(); /* 0xb65860 */

    /* 0xb65880 (FUN_00b62340 calls it on the sprites of a piece it takes):
     * the sprite set up as the first cell of a row (its kind), at the origin,
     * everything changed, the corners of the cell, nothing playing */
    void setup(int row); /* derived name */

    void FUN_0139c660(); /* derived name: the matrices made again */

    /* the scale changed (bit 0 of the flags) and the matrices made again
     * while anything is changed (0xb66d4b to 0xb66d90) */
    void setScale(float value) /* derived name */
    {
        if (value != scale) {
            scale = value;
            changed |= 1;
        }
        if (changed)
            FUN_0139c660();
    }

    void advance(float delta); /* derived name */

    /* the corners of the cell, numbered along the rows of 16 */
    void showCell(int cell) /* derived name */
    {
        left = (cell % 16) * D_5835324;
        right = left + D_5835324;
        top = (cell / 16) * D_5835328;
        bottom = top + D_5835328;
    }

    /* the animation `which` of the sprite's kind (the table at 0x14f0eb0
     * by the id) played from its first frame; defined beside the table
     * (leaf_00b65b10.cpp) */
    void play(int which, float playRate, bool loop); /* derived name */

    int id;                 /* +0x8: the kind; -1 for none */
    Point0139c660 position; /* +0xc */
    float angle;            /* +0x14 */
    float scale;            /* +0x18 */
    unsigned changed;       /* +0x1c */
    Matrix0139c660 scaling; /* +0x20: the scale on the diagonal (bit 0) */
    Matrix0139c660 matrix;  /* +0x44: the rotation by the angle (bit 1) */
    /* +0x68: the scaling times the rotation, the position in its third
     * row: the rows a point of the sprite is placed by (FUN_0139c970: x
     * times the first row plus y times the second plus the third) */
    Matrix0139c660 placement; /* derived name */
    u8 unknown8c[0x24];
    Color00c8abb0 colour; /* +0xb0: white at first (0xa5de12, 0xa5de1c) */
    float left;           /* +0xb8 */
    float top;            /* +0xbc */
    float right;          /* +0xc0 */
    float bottom;         /* +0xc4 */
    bool playing;         /* +0xc8 */
    bool looping;         /* +0xc9 */
    u8 unknownca[0x2];
    int unknowncc;               /* +0xcc: the animation played; -1 once it ends */
    float rate;                  /* +0xd0 */
    float timer;                 /* +0xd4: the time left of the frame shown */
    int frame;                   /* +0xd8 */
    Animation00b659c0 animation; /* +0xdc */
};

#endif
