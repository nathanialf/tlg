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
#include "tlg_game_constants01376390.h"
#include "tlg_game_object01397620.h"
#include "tlg_game_object016cc6c0.h"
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

/* A 44-byte entry of the session held at +0x30 (FUN_013984d0, slot 4, returns 44):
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

class Base016b5ae8_38 /* derived name */
{
  public:
    /* overridden by FUN_01396e90 (its thunk FUN_01396d40, the body inlined) */
    virtual int FUN_01396e90(Context013984e0 *context) = 0; /* derived name */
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

/* derived name: what FUN_00b3f8e0 is given: Object016cc6c0's request, a second object and one more pointer */
struct Request016b5ae8 : Request016cc6c0 {
    Object016b9108 *second; /* +0x10 */
    void *unknown18;        /* +0x18: not traced */
};

/* derived name: the bases of the class, 0x6c bytes: Object016c7ae8 (slots 2, 5 and 6 of its vtable, 0x69a0,
 * 0x9531c0 and 0x953730, are this class's too), then those from +0x38 on */
class Body016b5ae8 : public Object016c7ae8,
                     public Base016b5ae8_38,
                     public Base016b5ae8_40,
                     public Base016b5ae8_48,
                     public Base016b5ae8_50,
                     public Base016b5ae8_58
{
  protected:
    explicit Body016b5ae8(const Request016cc6c0 &request)
        : Object016c7ae8(0, request), unknown64(0), unknown68(0)
    {
    }

    /* the object at +0x20 as its own class */
    Records016cf9f8 *records() const /* derived name */
    {
        return static_cast<Records016cf9f8 *>(unknown20.get());
    }

    /* the block of the session held at +0x30: the entries FUN_00b3f420 copies from (FUN_01397000 sets them) */
    Entry016b5ae8 *sources() const /* derived name */
    {
        return reinterpret_cast<Entry016b5ae8 *>(held.get()->block);
    }

    /* its second place: the entries drawn */
    Entry016b5ae8 *drawn() const /* derived name */
    {
        return reinterpret_cast<Entry016b5ae8 *>(held.get()->back);
    }

    int active; /* +0x60: simulate does nothing while it is zero */

  public:
    unsigned unknown64; /* +0x64: where FUN_00b3f660 starts in its output, in floats */
    int unknown68;      /* +0x68: the floats between two of FUN_00b3f660's rows */
};

/* derived name: made ahead of Body016b5ae8 (0xb3fb0c to 0xb3fb16, before 0xb3fb20) and laid behind it at +0x6c: a
 * first base that is not polymorphic. The ranges of the angles FUN_01397000 draws, in degrees (the fields of
 * Ranges013989c0, tlg_game_ranges013989c0.h) */
struct Angles016b5ae8 {
    Angles016b5ae8()
        : pitchCentre(0.0f), pitchExtent(0.0f), yawCentre(0.0f), yawExtent(0.0f), unknown7c(1.0f),
          unknown80(1.0f), rollLow(0.0f), rollHigh(0.0f), unknown8c(-1.0f)
    {
    }

    float pitchCentre; /* +0x6c */
    float pitchExtent; /* +0x70 */
    float yawCentre;   /* +0x74 */
    float yawExtent;   /* +0x78 */
    float unknown7c;   /* +0x7c */
    float unknown80;   /* +0x80 */
    float rollLow;     /* +0x84 */
    float rollHigh;    /* +0x88 */
    float unknown8c;   /* +0x8c */
};

/* derived name: 0xa0 bytes */
class Drawn016b5ae8 : public Angles016b5ae8, public Body016b5ae8
{
  protected:
    explicit Drawn016b5ae8(const Request016cc6c0 &request)
        : Body016b5ae8(request), unknown90(0), unknown94(0), unknown98(false), unknown9c(0)
    {
    }

  public:
    int unknown90; /* +0x90 */
    /* +0x94: 0 no angles drawn, 1 pitch and yaw, 2 or more roll too (FUN_01397000) */
    unsigned unknown94;
    bool unknown98; /* +0x98 */
    int unknown9c;  /* +0x9c */
};

/* derived name: made first (0xb3fa7f to 0xb3faef) and laid at +0xa0, as Held00b40050 (tlg_game_object00b40050.h): the
 * maker's fields and the maker itself, counted */
struct Held016b5ae8 : Params016b5a40 {
    explicit Held016b5ae8(Object016b5a40 *maker) : Params016b5a40(*maker), maker(maker) {}

    Ref00503fb0<Object016b5a40> maker; /* +0x108 */
};

class Object016b5ae8 /* derived name */ : public Held016b5ae8, public Drawn016b5ae8
{
  public:
    Object016b5ae8(Object016b5a40 *maker, const Request016b5ae8 &request)
        : Held016b5ae8(maker), Drawn016b5ae8(request), unknown110(request.unknown18)
    {
    }

    /* Slot 7 of the primary vtable (its pointer at 0x16b5b30). */
    int FUN_01396e90(Context013984e0 *context);
    /* Slot 8 of the primary vtable (its pointer at 0x16b5b38). */
    void simulate(float dt); /* derived name */
    /* Slot 9 of the primary vtable (its pointer at 0x16b5b40). */
    void FUN_00b3f420();
    /* Slot 10 of the primary vtable (its pointer at 0x16b5b48): no base declares it. */
    virtual void FUN_01396ff0(); /* derived name */
    /* Slot 11 of the primary vtable (its pointer at 0x16b5b50). */
    void FUN_01397000();
    /* Slot 12 of the primary vtable (its pointer at 0x16b5b58; leaf_00b3f660.cpp). */
    void FUN_00b3f660(float *output, int, int record);
    /* Slot 13 of the primary vtable (its pointer at 0x16b5b60). */
    void FUN_00b3f5a0(Output016b5ae8 *output, int, int record);
    /* Slots 14 to 16 of the primary vtable (0x1397400, 0x1397450, 0x1397470). */
    int FUN_0137ba60();
    void FUN_0137ba50();
    void FUN_0137ba70(int bits);
    /* Slots 3 and 4, Object016c7ae8's pure pair (0x365d0; 0x13984d0, an entry's 44 bytes). */
    unsigned slot3(); /* derived name */
    unsigned slot4(); /* derived name */

  private:
    void *unknown110; /* +0x110: the request's +0x18 (0xb3fc01) */
};

/* derived name: 0xb3fc40, called with the object and its maker (0xb3fc0c, 0x1396ff0); not written */
void FUN_00b3fc40(Object016b5ae8 *object, Object016b5a40 *maker);

#endif
