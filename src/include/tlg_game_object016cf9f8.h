/* The class whose vtable is at 0x16cf9f8 (stored by FUN_00b40f10;
 * config/vtables.derived.base.txt names it): secondary vtables at offsets to
 * top -0x10 (three slots: the thunk 0x1397ac0 of FUN_01398710, FUN_01397b10,
 * FUN_01397b30), -0x28 (FUN_00953720, FUN_00953820), -0x38, -0x40, -0x48,
 * -0x50 (one slot each) and -0x58 (the thunks 0x1398150 and 0x13981d0 of
 * the primary slots 15 and 16, FUN_01399e90 and FUN_01399f10). The bases'
 * sizes between their vptrs are those offsets. All names derived. */
#ifndef TLG_GAME_OBJECT016CF9F8_H
#define TLG_GAME_OBJECT016CF9F8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_constants01376390.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_libc.h"
#include "tlg_game_ranges013989c0.h"
#include "tlg_game_object016b9108.h"

class Counted00c14bc0;

/* derived names: the three words after a record's lists, a member of its own:
 * FUN_00b3d320 clears them last to first (0xb3d3f2 to 0xb3d402), no two of
 * the stores merged, as the parts of a nested member are not */
struct Cursor016cf9f8 {
    int unknown0;
    int unknown4;
    unsigned start; /* +0x8: where FUN_013939a0 starts in the other variant's list */
};

/* One of the 64-byte records the object at +0x20 keeps: the index lists of
 * its variants, the one at the holder's +0x10 chosen (FUN_01399e90: `lea
 * r8, [rcx+rcx*2]; mov ecx, [rdi+r8*8+8]`); how many and the rest not
 * traced. */
struct Record016cf9f8 /* derived name */
{
    /* the index list of a variant: the record is reached before the variant
     * is read (the base's order in the five readers of one given record,
     * FUN_01399e90, FUN_01399900, FUN_0139af80, FUN_00b3f5a0, FUN_0137c010;
     * the loops over every record, FUN_01399a00, FUN_0139a0c0, FUN_00b3f420,
     * read the variant first: `lists[variant]`) */
    const Array05943280<unsigned> &list(unsigned variant) const /* derived name */
    {
        return lists[variant];
    }

    Array05943280<unsigned> lists[2]; /* +0x0 */
    Cursor016cf9f8 cursor;            /* +0x30 */
    u8 unknown3c[4];
};

/* A direction: three floats and a fourth word copied with them
 * (FUN_013939a0). */
struct Direction0137c090 { /* derived name */

    /* this set to the other direction scaled to length 1, or to zero when
     * its squared length is not over the squared epsilon (0xaedbe6fe added,
     * cookbook 3381); its fourth word kept */
    void setNormalized(const Direction0137c090 &from) /* derived name */
    {
        const float epsilon = 1e-5f;
        float lengthSquared = from.x * from.x + from.y * from.y + from.z * from.z;
        float scale = lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        Direction0137c090 result = {scale * from.x, scale * from.y, scale * from.z, from.w};
        *this = result;
    }

    float x;
    float y;
    float z;
    float w;
};

/* A 0x360-byte element of the table at +0x18 of the object at +0x18 of the
 * records (FUN_0137c090: `imul rdi, rdi, 0x360`): a vector at +0x2f0 and
 * four words from +0x2e0 copied. The rest not traced. */
struct Entry0137c090 /* derived name */
{
    int next;       /* +0x0: the next free entry, -1 after the last (FUN_00b3d320 chains them) */
    float unknown4; /* +0x4: scales the roll step of FUN_00b3ee00 */
    u8 unknown8[8];
    /* +0x10 and +0x20: two points whose difference FUN_00b3f660 turns into
     * the camera's frame (x, y and z read) */
    Float4A position; /* derived name */
    Float4A previous; /* derived name */
    /* +0x30: added to the entry's two phases before their sines (FUN_0139b070
     * and FUN_01396060, which also divides it by its item's boot time) */
    float phase30;
    u8 unknown34[8];
    u32 flags3c; /* +0x3c: bit 2 leaves the entry out (FUN_01399900) */
    /* +0x40: a direction, normalised into its holder by FUN_013939a0 */
    Direction0137c090 direction;
    u8 unknown50[0x274];
    int unknown2c4; /* +0x2c4: set to 1 by FUN_013939a0 */
    u8 unknown2c8[8];
    /* +0x2d0, +0x2d4: either one set leaves the entry out of FUN_00b3ee00 */
    int unknown2d0;
    int unknown2d4;
    u8 unknown2d8[8];
    float unknown2e0;
    float unknown2e4;
    float unknown2e8;
    u8 unknown2ec[4];
    Vec4 unknown2f0; /* +0x2f0 */
    float unknown300;
    u8 unknown304[0x20];
    /* +0x324: scales the acceleration of the body of the same index
     * (FUN_00b420f0 and its copies: `imul rax, rax, 0x360; vmulss
     * 0x324(%r15,%rax)`) */
    float accelerationScale;
    u8 unknown328[0x38];
};

/* The object at +0x18 of the records. */
struct Table0137c090 /* derived name */
{
    u8 unknown0[0x10];
    Entry0137c090 *source;  /* +0x10: the elements FUN_013939a0 walks */
    Entry0137c090 *entries; /* +0x18 */
};

/* The object at +0x20 (the base at +0x10's +0x10), a counted object: also
 * the description Object016cf260 holds at +0x20 (tlg_game_object016cf260.h,
 * its slots 9 and 10, FUN_01395e80 and FUN_01396060). */
struct Records016cf9f8 : Counted00c14bc0 /* derived name */
{
    /* the list a record gives (FUN_01396630: the record reached, then the
     * variant read) */
    const Array05943280<unsigned> &list(int record) const /* derived name */
    {
        return records.at(record).list(variant);
    }

    /* the source entries cleared and chained into one free list, every
     * record's lists emptied (FUN_00b3d320) */
    void reset() /* derived name */
    {
        if (stride == 0)
            return;
        Entry0137c090 *entries = table->source;
        const unsigned size = stride * sizeof(Entry0137c090);
        memset(entries, 0, size);
        const unsigned last = stride - 1;
        for (unsigned i = 0; i < last; ++i)
            entries[i].next = i + 1;
        entries[last].next = -1;
        freeRecord = 0;
        const unsigned count = records.size();
        if (count == 0)
            return;
        for (unsigned i = 0; i < count; ++i) {
            Record016cf9f8 &record = records.at(i);
            record.lists[0].removeAll();
            record.lists[1].removeAll();
            record.cursor.unknown0 = record.cursor.unknown4 = record.cursor.start = 0;
        }
    }

    unsigned stride;      /* +0xc: the items of one level (FUN_01395e80, FUN_01396060) */
    unsigned variant;     /* +0x10: the list each record gives */
    unsigned freeRecord;  /* +0x14: the table's first free source entry (FUN_00b3d320) */
    Table0137c090 *table; /* +0x18 (FUN_0137c090) */
    Array05943280<Record016cf9f8> records; /* +0x20 (FUN_01399a00: the count at +0x28) */
};

/* An element of the table at +0x18 of the object at +0x30: 28 bytes, the
 * four floats from +0xc copied (moved as ints, `mov eax, [r9+rdi+0xc]`);
 * FUN_01399a00 copies the seven words one by one. */
struct Entry016cf9f8 /* derived name */
{
    float unknown0;
    float unknown4;
    float unknown8;
    float unknownc;
    float unknown10;
    float unknown14;
    float unknown18;
};

/* The object at +0x30 (the base at +0x28's +0x8). */
struct Table016cf9f8 /* derived name */
{
    u8 unknown0[0x10];
    Entry016cf9f8
        *source; /* +0x10: the entries FUN_01399a00 copies from, FUN_01399c60 draws into */
    Entry016cf9f8 *entries; /* +0x18 */
};

/* A 64-byte element of the output's array at +0x28. */
struct Vertex016cf9f8 /* derived name */
{
    float unknown0;
    float unknown4;
    u8 unknown8[8];
    float unknown10;
    float unknown14;
    u8 unknown18[0x28];
};

/* The first argument of slot 0 of the base at +0x58. */
struct Output016cf9f8 /* derived name */
{
    u8 unknown0[0x28];
    Vertex016cf9f8 *vertices; /* +0x28 */
};

class Base016cf9f8_0 /* derived name */
{
  public:
    /* Slots 0 and 1: FUN_0139b3a0, FUN_0139b3b0. */
    virtual ~Base016cf9f8_0();

    u8 unknown8[8];
};

class Base016cf9f8_10 /* derived name */
{
  public:
    virtual int FUN_01398710() = 0; /* derived name */
    virtual void slot1();           /* derived name; FUN_01397b10, not traced */
    virtual void slot2();           /* derived name; FUN_01397b30, not traced */

    u8 unknown8[8];
    Records016cf9f8 *records; /* +0x10 (+0x20 of the class) */
};

class Base016cf9f8_28 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; FUN_00953720, not traced */
    virtual void slot1(); /* derived name; FUN_00953820, not traced */

    Table016cf9f8 *table; /* +0x8 (+0x30 of the class) */
};

class Base016cf9f8_38 /* derived name */
{
  public:
    /* Overridden by slot 7 of Object016cf9f8's primary vtable
     * (FUN_013984e0), whose thunk 0x1397f30 holds the body inlined. */
    virtual int FUN_013984e0(Context013984e0 *context); /* derived name */
};

class Base016cf9f8_40 /* derived name */
{
  public:
    /* Overridden by slot 14 of the primary vtable (FUN_01399c60), its
     * thunk FUN_01398030. */
    virtual void scatter(); /* derived name */
};

class Base016cf9f8_48 /* derived name */
{
  public:
    /* Overridden by slot 8 of the primary vtables of Object016cf9f8 and
     * Object016cfb98 (FUN_013999c0, FUN_0139a080), whose thunks 0x1398040
     * and 0x1397eb0 hold the bodies inlined. */
    virtual void simulate(float dt); /* derived name */
};

class Base016cf9f8_50 /* derived name */
{
  public:
    /* Overridden by slot 9 of the primary vtable (FUN_01399a00), whose
     * thunk 0x1398090 holds the body inlined. */
    virtual void FUN_01399a00() = 0; /* derived name */
};

class Base016cf9f8_58 /* derived name */
{
  public:
    /* the third argument is not read */
    virtual void FUN_01398150(Output016cf9f8 *output, int, int record) = 0; /* derived name */
    /* the second argument is not read */
    virtual void FUN_013981d0(float *buffer, int, int record) = 0; /* derived name */
};

class Object016cf9f8 /* derived name */
    : public Base016cf9f8_0,
      public Base016cf9f8_10,
      public Base016cf9f8_28,
      public Base016cf9f8_38,
      public Base016cf9f8_40,
      public Base016cf9f8_48,
      public Base016cf9f8_50,
      public Base016cf9f8_58
{
  public:
    /* Slot 9 of the primary vtable (its pointer at 0x16cfa58). Declared
     * inline and defined below the class: its thunk 0x1398090 holds the
     * body, which costs more than an unhinted call site admits (cookbook
     * 17100), and the class's vtable goes with FUN_01398150's unit. */
    inline void FUN_01399a00();
    /* Slot 15 of the primary vtable (its pointer at 0x16cfa80). */
    void FUN_01398150(Output016cf9f8 *output, int, int record);
    /* Slot 16 of the primary vtable (its pointer at 0x16cfa88). */
    void FUN_013981d0(float *buffer, int, int record);
    /* Slot 8 of the primary vtable (its pointer at 0x16cfa48). */
    void simulate(float dt); /* derived name */
    /* One step of the bodies of one point by the kind at +0x94
     * (FUN_00b420f0, FUN_00b42220, FUN_00b42350, FUN_00b42480). */
    template <int Kind> void step(float dt, float steps); /* derived name */
    /* Slot 14 of the primary vtable (its pointer at 0x16cfa78). */
    void scatter(); /* derived name */
    /* Slot 7 of the primary vtable (its pointer at 0x16cfa40). */
    int FUN_013984e0(Context013984e0 *context);

  private:
    int active;      /* +0x60: simulate does nothing while it is zero */
    unsigned offset; /* +0x64: where the records FUN_013981d0 writes start, in floats */
    unsigned stride; /* +0x68: the floats from one record to the next */
    u8 unknown6c[0x28];
    unsigned kind;  /* +0x94: which copy of step simulate calls (0 to 3) */
    bool unknown98; /* +0x98: 1 when an int of the description is 1 (FUN_00b40f10, 0xb413df) */
    u8 unknown99[7];
    /* +0xa0: a counted reference, stored and raised by FUN_01398280 */
    Counted00c14bc0 *unknowna0;
    u8 unknowna8[0xc];
    Range013989c0 first; /* +0xb4: the range of the entries' first point (FUN_01399c60) */
    /* +0xc4: the range of their second point, the velocity; its centre is
     * the direction of the acceleration step adds */
    Range013989c0 second;
    Vector2013989c0 scale; /* +0xd4: the view's scale (FUN_013984e0) */
    float damping;         /* +0xdc: the velocity's factor per frame */
    float acceleration;    /* +0xe0: the strength along the second range's centre */
};

/* derived names: slot 9 of the vtable at 0x16cf9f8: when the table has its
 * entries, copies each entry that an index of a record's chosen list names
 * from the table's source entries, for every record. */
inline void Object016cf9f8::FUN_01399a00()
{
    Entry016cf9f8 *entries = table->entries;
    if (!entries)
        return;
    unsigned count = records->records.size();
    if (!count)
        return;
    const Entry016cf9f8 *source = table->source;
    for (unsigned i = 0; i < count; ++i) {
        const Array05943280<unsigned> &list = records->records.at(i).lists[records->variant];
        const unsigned *indices = list.begin();
        for (unsigned n = list.size(); n; --n) {
            const unsigned index = *indices++;
            entries[index].unknown0 = source[index].unknown0;
            entries[index].unknown4 = source[index].unknown4;
            entries[index].unknown8 = source[index].unknown8;
            entries[index].unknownc = source[index].unknownc;
            entries[index].unknown10 = source[index].unknown10;
            entries[index].unknown14 = source[index].unknown14;
            entries[index].unknown18 = source[index].unknown18;
        }
    }
}

/* The class whose vtable is at 0x16cfb98 (config/vtables.derived.base.txt,
 * stored by FUN_00b40f10): the bases of Object016cf9f8 at
 * the same offsets, with a table of 68-byte entries at +0x30. Its slots 9
 * and 15 (FUN_0139a0c0, FUN_0139af80) override the one slot of the base at
 * +0x50 and the first of the base at +0x58 (their thunks 0x1397f00 and
 * 0x1397f10); slot 16 (FUN_0139b070) the second of the base at +0x58 (its
 * thunk 0x1397f20). */
struct Entry016cfb98 { /* derived name */
    float unknown0;
    float unknown4;
    float unknown8;
    float unknownc;
    float unknown10;
    float unknown14;
    float unknown18;
    float unknown1c;
    float unknown20;
    float unknown24;
    float unknown28;
    float unknown2c;
    float unknown30;
    float unknown34;
    float unknown38;
    float unknown3c;
    float unknown40;
};

struct Table016cfb98 { /* derived name */
    u8 unknown0[0x10];
    Entry016cfb98 *source;  /* +0x10: the entries step moves */
    Entry016cfb98 *entries; /* +0x18 */
};

struct Vertex0139af80 { /* derived name */
    float unknown0;
    float unknown4;
    float unknown8;
    float unknownc;
    float unknown10;
    float unknown14;
    float unknown18;
    float unknown1c;
    float unknown20;
    float unknown24;
    float unknown28;
    float unknown2c;
    float unknown30;
    float unknown34;
    u8 unknown38[8];
};

struct Output0139af80 { /* derived name */
    u8 unknown0[0x28];
    Vertex0139af80 *vertices; /* +0x28 */
};

class Base016cfb98_28 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; FUN_00953720, not traced */
    virtual void slot1(); /* derived name; FUN_00953820, not traced */

    Table016cfb98 *table; /* +0x8 (+0x30 of the class) */
};

class Base016cfb98_50 /* derived name */
{
  public:
    virtual void FUN_0139a0c0() = 0; /* derived name */
};

class Base016cfb98_58 /* derived name */
{
  public:
    /* the third argument is not read */
    virtual void FUN_0139af80(Output0139af80 *output, int, int record) = 0; /* derived name */
    /* the second argument is not read */
    virtual void FUN_0139b070(float *buffer, int, int record) = 0; /* derived name */
};

class Object016cfb98 /* derived name */
    : public Base016cf9f8_0,
      public Base016cf9f8_10,
      public Base016cfb98_28,
      public Base016cf9f8_38,
      public Base016cf9f8_40,
      public Base016cf9f8_48,
      public Base016cfb98_50,
      public Base016cfb98_58
{
  public:
    /* Slot 9 of the primary vtable (its pointer at 0x16cfbf0). */
    void FUN_0139a0c0();
    /* Slot 15 of the primary vtable (its pointer at 0x16cfc20). */
    void FUN_0139af80(Output0139af80 *output, int, int record);
    /* Slot 16 of the primary vtable (its pointer at 0x16cfc28). */
    void FUN_0139b070(float *buffer, int, int record);
    /* Slot 8 of the primary vtable (its pointer at 0x16cfbe8). */
    void simulate(float dt); /* derived name */
    /* Slot 14 of the primary vtable (its pointer at 0x16cfc18): the entries
     * drawn anew by the kind at +0x94; the override of the one slot of the
     * base at +0x40 (its thunk 0x1397c00 holds this body inlined). */
    void scatter(); /* derived name */
    /* One step of the bodies of two points and a third velocity by the kind
     * at +0x94 (FUN_00b425b0, FUN_00b427d0, FUN_00b429f0, FUN_00b42c10). */
    template <int Kind> void step(float dt, float steps); /* derived name */

  private:
    /* derived name: a draw of one entry from the ranges (FUN_0139a520 and its
     * three copies) */
    typedef void (*Draw)(const Object016cfb98 *object, Entry016cfb98 *entry);

    /* every entry the other variant's list of each record names, from the
     * record's start on, given to the draw (leaf_0139a520.cpp, in line in
     * scatter() and its thunk) */
    void scatterEach(Draw draw); /* derived name */

    int active;      /* +0x60: simulate does nothing while it is zero */
    unsigned offset; /* +0x64: where the records FUN_0139b070 writes start, in floats */
    unsigned stride; /* +0x68: the floats from one record to the next */
    u8 unknown6c[0x28];
    unsigned kind; /* +0x94: which copy of step simulate calls (0 to 3) */
    u8 unknown98[8];
    /* +0xa0: a counted reference, stored and raised by FUN_01398280 */
    Counted00c14bc0 *unknowna0;
    u8 unknowna8[0xc];
    Range013989c0 first; /* +0xb4 */
    /* +0xc4: the range of the first point's velocity; its centre is the
     * direction of that point's acceleration */
    Range013989c0 second;
    u8 unknownd4[8];
    float damping;      /* +0xdc: the first point's velocity factor per frame */
    float acceleration; /* +0xe0: its strength along the second range's centre */
    u8 unknowne4[4];
    Range013989c0 third;  /* +0xe8 */
    Range013989c0 fourth; /* +0xf8: as the second, for the second point */
    u8 unknown108[8];
    float damping2;      /* +0x110 */
    float acceleration2; /* +0x114: along the fourth range's centre */
    Range013989c0 fifth; /* +0x118 */
    Range013989c0 sixth; /* +0x128 */
    float damping3;      /* +0x138: the third velocity's factor per frame */
};

#endif
