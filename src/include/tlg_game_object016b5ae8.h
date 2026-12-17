/* The class whose vtable is at 0x16b5ae8 (stored by FUN_00b3f8e0;
 * config/vtables.derived.base.txt names it), laid out as
 * tlg_game_object016cf9f8.h's: secondary vtables at offsets to top -0x10
 * (the thunk 0x1396cb0 of FUN_01397400, FUN_01396d00, FUN_01396d20), -0x28
 * (FUN_00953720, FUN_00953820), -0x38 (FUN_01396d40), -0x40 (FUN_01396e80),
 * -0x48 (the thunk 0xb3f410 of the primary slot 8, FUN_00b3ee00), -0x50 (the
 * thunk 0xb3f4e0 of the primary slot 9, FUN_00b3f420, the body inlined) and
 * -0x58 (the thunks 0xb3f650 and 0xb3f8d0 of the primary slots 13 and 12,
 * FUN_00b3f5a0 and FUN_00b3f660). The bases' sizes between their vptrs are
 * those offsets. All names derived. */
#ifndef TLG_GAME_OBJECT016B5AE8_H
#define TLG_GAME_OBJECT016B5AE8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_object016cf9f8.h"
#include "tlg_math.h"

/* Three floats copied one by one (FUN_00b3f420: `mov edx, [rbx+rax+0x18]`
 * to `+0x20` between the block moves of the words around them). */
struct Vector016b5ae8 { /* derived name */
    float x;
    float y;
    float z;

    Vector016b5ae8 &operator=(const Vector016b5ae8 &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

/* A 44-byte entry of the table at +0x30 (FUN_013984d0, slot 4, returns 44):
 * FUN_00b3f420 copies the words before the vector and after it as blocks
 * (`vmovups` of +0x0, the quad at +0x10, the quad at +0x24), the vector
 * member by member; FUN_00b3f5a0 reads the short at +0x0 sign-extended.
 * The fields' meaning is not traced. */
struct Entry016b5ae8 /* derived name */
{
    short unknown0;
    float unknown4;  /* +0x4: drawn by FUN_01397000 */
    float unknown8;  /* +0x8: drawn by FUN_01397000 */
    float unknownc;  /* +0xc: the magnitude of the rate at +0x14 when it is drawn (FUN_00b3ee00) */
    float unknown10; /* +0x10: counted down by FUN_00b3ee00, a hold drawn again at zero */
    float unknown14; /* +0x14: a rate, its sign the direction (FUN_00b3ee00) */
    Vector016b5ae8 position; /* +0x18: a point, w 0 in the vertex */
    float unknown24;         /* +0x24: the short at +0x0 over a draw (FUN_01397000) */
    float unknown28;         /* +0x28: the object's count over a draw (FUN_01397000) */
};

/* The object at +0x30 (the base at +0x28's +0x8). */
struct Table016b5ae8 /* derived name */
{
    u8 unknown0[0x10];
    /* +0x10: the entries FUN_00b3f420 copies from (FUN_01397000 sets them) */
    Entry016b5ae8 *source;
    Entry016b5ae8 *entries; /* +0x18 */
};

/* A 48-byte element of the output's array at +0x18 (FUN_00b3f5a0). */
struct Vertex016b5ae8 /* derived name */
{
    Float4 position; /* +0x0: the entry's point, w 0 */
    float unknown10;
    float unknown14;
    float unknown18;
    int unknown1c;
    float unknown20;
    float unknown24;
    float unknown28;
    u8 unknown2c[4];
};

/* The first argument of slot 0 of the base at +0x58. */
struct Output016b5ae8 /* derived name */
{
    u8 unknown0[0x18];
    Vertex016b5ae8 *vertices; /* +0x18 */
};

class Base016b5ae8_0 /* derived name */
{
  public:
    /* Slots 0 and 1: FUN_01397490, FUN_013974a0. */
    virtual ~Base016b5ae8_0();

    u8 unknown8[8];
};

class Base016b5ae8_10 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; the thunk of FUN_01397400 (leaf_01397400.cpp) */
    virtual void slot1(); /* derived name; FUN_01396d00, not traced */
    virtual void slot2(); /* derived name; FUN_01396d20, not traced */

    u8 unknown8[8];
    Records016cf9f8 *records; /* +0x10 (+0x20 of the class) */
};

class Base016b5ae8_28 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; FUN_00953720, not traced */
    virtual void slot1(); /* derived name; FUN_00953820, not traced */

    Table016b5ae8 *table; /* +0x8 (+0x30 of the class) */
};

/* The 0x50 bytes FUN_01396e90 sets at +0x160 of the constants: four ints, a
 * vector, then three quads of the object's floats and zeros (+0xb0 to +0xbc
 * are drawn as floats by FUN_01397000; the quads are copied in GPRs, as a
 * float copy is). */
struct Quad01396e90 { /* derived name */
    float x;
    float y;
    float z;
    float w;

    Quad01396e90(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

struct Values01396e90 { /* derived name */
    unsigned count;
    int frames;
    int index;
    int unknownc;
    Float4A vector;        /* +0x10 */
    Quad01396e90 quads[3]; /* +0x20 */
};

struct Constants01396e90 { /* derived name */
    u8 unknown0[0x160];
    Values01396e90 values; /* +0x160 */
    u8 unknown1b0[0x5c];
    int dirty; /* +0x20c: set to 1 with the values */
};

struct Record01396e90 { /* derived name */
    u8 unknown0[0xf0];
    Float4 scale; /* +0xf0 */
    u8 unknown100[0x4b0];
    Constants01396e90 *constants; /* +0x5b0 */
};

struct Context01396e90 { /* derived name */
    u8 unknown0[0x10];
    Record01396e90 *record; /* +0x10: may be null */
};

class Base016b5ae8_38 /* derived name */
{
  public:
    /* overridden by FUN_01396e90 (its thunk FUN_01396d40, the body inlined) */
    virtual int FUN_01396e90(Context01396e90 *context) = 0; /* derived name */
};

class Base016b5ae8_40 /* derived name */
{
  public:
    /* overridden by FUN_01397000 (slot 11 of the primary vtable): its thunk
     * FUN_01396e80 (`add rdi, -0x40; jmp 0x1397000`) is slot 0 of this
     * base's vtable in the class's (0x16b5bf0) */
    virtual void FUN_01397000() = 0; /* derived name */
};

class Base016b5ae8_48 /* derived name */
{
  public:
    /* overridden by FUN_00b3ee00 (slot 8 of the primary vtable), its thunk
     * 0xb3f410 */
    virtual void simulate(float dt); /* derived name */
};

class Base016b5ae8_50 /* derived name */
{
  public:
    virtual void FUN_00b3f420() = 0; /* derived name */
};

class Base016b5ae8_58 /* derived name */
{
  public:
    /* the second argument is not read */
    virtual void FUN_00b3f5a0(Output016b5ae8 *output, int, int record) = 0; /* derived name */
    /* the second argument is not read */
    virtual void FUN_00b3f660(float *output, int, int record) = 0; /* derived name */
};

class Object016b5ae8 /* derived name */
    : public Base016b5ae8_0,
      public Base016b5ae8_10,
      public Base016b5ae8_28,
      public Base016b5ae8_38,
      public Base016b5ae8_40,
      public Base016b5ae8_48,
      public Base016b5ae8_50,
      public Base016b5ae8_58
{
  public:
    /* Slot 9 of the primary vtable (its pointer at 0x16b5b40). */
    void FUN_00b3f420();
    /* Slot 13 of the primary vtable (its pointer at 0x16b5b60). */
    void FUN_00b3f5a0(Output016b5ae8 *output, int, int record);
    /* Slot 12 of the primary vtable (its pointer at 0x16b5b58; leaf_00b3f660.cpp). */
    void FUN_00b3f660(float *output, int, int record);
    /* Slot 7 of the primary vtable (its pointer at 0x16b5b30). */
    int FUN_01396e90(Context01396e90 *context);
    /* Slot 11 of the primary vtable (its pointer at 0x16b5b50). */
    void FUN_01397000();
    /* Slot 8 of the primary vtable (its pointer at 0x16b5b38). */
    void simulate(float dt); /* derived name */

  private:
    int active; /* +0x60: simulate does nothing while it is zero */

  public:
    unsigned unknown64; /* +0x64: where FUN_00b3f660 starts in its output, in floats */
    int unknown68;      /* +0x68: the floats between two of FUN_00b3f660's rows */

  private:
    /* +0x6c to +0x88: the ranges of the angles FUN_01397000 draws, in degrees
     * (the fields of Ranges013989c0, tlg_game_ranges013989c0.h) */
    float pitchCentre; /* +0x6c */
    float pitchExtent; /* +0x70 */
    float yawCentre;   /* +0x74 */
    float yawExtent;   /* +0x78 */

  public:
    float unknown7c; /* +0x7c */
    float unknown80; /* +0x80 */
    float rollLow;   /* +0x84 */
    float rollHigh;  /* +0x88 */
    float unknown8c; /* +0x8c */
    u8 unknown90[0x4];
    /* +0x94: 0 no angles drawn, 1 pitch and yaw, 2 or more roll too (FUN_01397000) */
    unsigned unknown94;
    u8 unknown98[0x8];
    int index;          /* +0xa0: into D_15cf210 */
    unsigned count;     /* +0xa4 */
    int unknowna8;      /* +0xa8: the short at +0x0 of an entry drawn below the count when set */
    int unknownac;      /* +0xac */
    float unknownb0[4]; /* +0xb0: two ranges, each a centre and a half extent (FUN_01397000) */
    Float4 unknownc0;   /* +0xc0: z and w a range, a centre and a half extent (FUN_01397000) */
    float unknownd0[2]; /* +0xd0 */
    float unknownd8[2]; /* +0xd8 */
};

#endif
