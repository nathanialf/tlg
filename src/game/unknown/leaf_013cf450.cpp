/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_simd.h"

/* derived names: a value of the block below with the value it had before,
 * the previous first */
template <class T> struct Param013cf450 { /* derived name */
    T previous;                           /* +0x0 */
    T current;                            /* derived name */
};

/* derived names: a float of the block and 8 bytes not traced */
struct FloatParam013cf450 { /* derived name */
    Param013cf450<float> value;
    u8 unknown8[0x8];
};

/* derived names: the block of values FUN_013cf450 writes: seven floats from
 * +0x50, two vectors at +0xc0 and +0x100 (the one at +0xe0 not written
 * here) and eight floats from +0x128 */
struct Block013cf450 { /* derived name */
    u8 unknown0[0x50];
    FloatParam013cf450 floats50[7]; /* +0x50 */
    Param013cf450<Vec4> vectorc0;   /* +0xc0 */
    Param013cf450<Vec4> vectore0;   /* +0xe0: not written here */
    Param013cf450<Vec4> vector100;  /* +0x100 */
    u8 unknown120[0x8];
    FloatParam013cf450 floats128[8]; /* +0x128 */
};

/* derived names: the writer of a block (FUN_00f48270 passes the object at
 * +0x278 of its own): the block through a pointer at +0x8 and a flag at
 * +0x10 set by every write */
struct Writer013cf450 { /* derived name */
    u8 unknown0[0x8];
    Block013cf450 **block; /* +0x8 */
    int changed;           /* +0x10 */

    /* the block, marked changed */
    Block013cf450 &edit() /* derived name */
    {
        changed = 1;
        return **block;
    }
};

/* derived name: how the values are written: 0 and 1 both the value and the
 * previous one, 2 the previous one kept up with the value, others nothing
 * (one `cmp [rdx+4], 2`: `jae`, then `jne`) */
struct Mode013cf450 { /* derived name */
    u8 unknown0[0x4];
    unsigned kind; /* +0x4 */
};

/* derived names: a float, passed by value */
inline void write013cf450(Param013cf450<float> &param, const Mode013cf450 *mode,
                          float value) /* derived name */
{
    switch (mode->kind) {
    case 0:
    case 1:
        param.current = value;
        param.previous = value;
        break;
    case 2:
        param.previous = param.current;
        break;
    }
}

/* derived names: a vector, passed by reference (read again for the
 * previous value, `vmovaps xmm0, [rax]` twice) */
inline void write013cf450(Param013cf450<Vec4> &param, const Mode013cf450 *mode,
                          const Vec4 &value) /* derived name */
{
    switch (mode->kind) {
    case 0:
    case 1:
        param.current = value;
        param.previous = value;
        break;
    case 2:
        param.previous = param.current;
        break;
    }
}

/* derived names: a float of the settings and 4 bytes not traced */
struct Setting013cf450 { /* derived name */
    float value;         /* +0x0 */
    u8 unknown4[0x4];
};

/* derived names: the settings FUN_00f48270 and FUN_0120b200 pass on to a
 * block: seven floats from +0x28, two vectors at +0x60 and +0x80 and eight
 * floats from +0x94, each written to its value of the block */
struct Settings013cf450 { /* derived name */
    u8 unknown0[0x28];
    Setting013cf450 floats28[7]; /* +0x28 */
    Vec4 vector60;               /* +0x60 */
    u8 unknown70[0x10];
    Vec4 vector80; /* +0x80 */
    u8 unknown90[0x4];
    Setting013cf450 floats94[8]; /* +0x94 */

    void apply(Writer013cf450 *writer, const Mode013cf450 *mode) const; /* derived name */
};

// NONMATCHING: 795 bytes for the base's 804: the floats are equal; at the two vectors the base keeps the
// previous value's address (`lea r8, [rcx+0xc0]` before `jae`, the shared `vmovaps [r8], xmm0`) and the
// setting's (`lea rax, [rdi+0x60]` in the 0-1 arm) in registers, where this build folds both into the moves
void Settings013cf450::apply(Writer013cf450 *writer, const Mode013cf450 *mode) const
{
    write013cf450(writer->edit().floats50[0].value, mode, floats28[0].value);
    write013cf450(writer->edit().floats50[1].value, mode, floats28[1].value);
    write013cf450(writer->edit().floats50[2].value, mode, floats28[2].value);
    write013cf450(writer->edit().floats50[3].value, mode, floats28[3].value);
    write013cf450(writer->edit().floats50[4].value, mode, floats28[4].value);
    write013cf450(writer->edit().floats50[5].value, mode, floats28[5].value);
    write013cf450(writer->edit().floats50[6].value, mode, floats28[6].value);
    write013cf450(writer->edit().vectorc0, mode, vector60);
    write013cf450(writer->edit().vector100, mode, vector80);
    write013cf450(writer->edit().floats128[0].value, mode, floats94[0].value);
    write013cf450(writer->edit().floats128[1].value, mode, floats94[1].value);
    write013cf450(writer->edit().floats128[2].value, mode, floats94[2].value);
    write013cf450(writer->edit().floats128[3].value, mode, floats94[3].value);
    write013cf450(writer->edit().floats128[4].value, mode, floats94[4].value);
    write013cf450(writer->edit().floats128[5].value, mode, floats94[5].value);
    write013cf450(writer->edit().floats128[6].value, mode, floats94[6].value);
    write013cf450(writer->edit().floats128[7].value, mode, floats94[7].value);
}
