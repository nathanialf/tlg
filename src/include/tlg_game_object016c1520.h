/* src/include/tlg_game_object016c1520.h: the class whose vtable is at
 * 0x016c1520 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1520_H
#define TLG_GAME_OBJECT016C1520_H

#include "tlg_game_base016b4560.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_bounds01406110.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013f7ea0.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_math.h"
#include "tlg_simd.h"

class Object016c1558;

/* derived names: the base of the member at +0x260 of Object016c1520, whose
 * vtable is at 0x16d59b0 (config/vtables.derived.base.txt; slots
 * FUN_013e8390, FUN_013e84b0, FUN_001af750, FUN_01411860, the sine fade of
 * tlg_game_fade013e7030.h): the owner and the control, a vector cleared, one
 * from the unit's VECTOR_W, two more cleared, then the fade's value, time,
 * length (0.75) and restart (FUN_010d9730's stores from +0x268 to +0x2cc).
 * Its constructor is defined in func_010ef520.cpp, the unit of the
 * VECTOR_W it reads. The slots are not written. */
class Object016d59b0 /* derived name */
{
  public:
    Object016d59b0();

    virtual void FUN_013e8390(); /* slot 0, not written */
    virtual void FUN_013e84b0(); /* slot 1, not written */
    virtual void FUN_001af750(); /* slot 2, not written */
    virtual void FUN_01411860(); /* slot 3, not written here (leaf_01411860.cpp) */

  protected:
    void *owner;                  /* +0x8 */
    FadeControl013e7030 *control; /* +0x10 */
    int unknown18;                /* +0x18 */
    Vec4 unknown20;               /* +0x20: cleared */
    Vec4 unknown30;               /* +0x30: VECTOR_W */
    Vec4 unknown40;               /* +0x40: cleared */
    Vec4 unknown50;               /* +0x50: cleared */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 */
    int restarted;                /* +0x6c */
};

/* derived name: four rows, the identity from the unit's axes when built
 * (func_010ef520.cpp), set lane by lane from sixteen floats */
struct Matrix016d59e0 { /* derived name */
    Matrix016d59e0();

    /* the rows by value: the sixteen lanes are read, as eight 64-bit words,
     * ahead of the first store (0x10d9ca3 to 0x10d9d56, 0x10d9d9d to
     * 0x10d9e41) */
    void set(Rows0134b9f0 m)
    {
        rows[0] = m.rows[0];
        rows[1] = m.rows[1];
        rows[2] = m.rows[2];
        rows[3] = m.rows[3];
    }

    /* the rows of a rotation. The rows FUN_0134b9f0 fills are a local of this
     * function's own: its two uses have one slot between them, whose address
     * is formed anew for each (0x10d9c97 and 0x10d9d32) where the turn's is
     * kept over both calls (0x10d9c46) */
    void setRotation(const Float4Data &rotation) /* derived name */
    {
        Rows0134b9f0 m;
        FUN_0134b9f0(&m, rotation);
        set(m);
    }

    Float4A rows[4];
};

/* derived names: the member at +0xb0 of Object016d59e0: the boxes with a
 * direction, a length, the half turn from -y to the direction and its inverse,
 * and an array. The direction is taken by value: VECTOR_Y is read ahead of the
 * member's first store (0x10d9a4b, 0x10d9a59), and the registers it was read
 * into go to the direction's own store (0x10d9b5b) and, behind the last
 * array's, to the turn's arguments (0x10d9c4a, 0x10d9c4f, 0x10d9c6e): the
 * constructor's body. Inferred: the class's end */
struct Reach016d59e0 : Bounds01406110 { /* derived name */

    Reach016d59e0(Float4 direction);

    u8 unknown78[0x8];
    void *unknown80; /* +0x80: set by FUN_010ddf10 (0x10e0cb0) */
    u8 unknown88[0x8];
    Float4 axis;           /* +0x90: VECTOR_Y */
    float length;          /* +0xa0: 7.5 */
    Matrix016d59e0 turnb0; /* +0xb0: the inverse half turn */
    Matrix016d59e0 turnf0; /* +0xf0: the half turn */
    u8 unknown130[0x8];
    Array01343a80<u32> array138; /* +0x138: elements not traced */
};

/* derived names: a place and its up axis, the member at +0x80 of
 * Object016d59e0: built as the origin, no turn and the unit's VECTOR_Y
 * (0x10d9a05 to 0x10d9a45), and set the same way by FUN_010ddf10: a position,
 * a rotation, then the rotation's y axis from FUN_013533f0, its four lanes
 * read ahead of their stores both times (0x10de310 to 0x10de364). Inferred:
 * the class's span */
struct Place016d59e0 { /* derived name */
    Place016d59e0();

    Vec4 position; /* +0x0 */
    Vec4 rotation; /* +0x10 */
    Float4 up;     /* +0x20 */
};

/* derived names: the class over it whose vtable is at 0x16d59e0 (four
 * slots; stored by FUN_010d9730 and FUN_010db160), the member at +0x260 of
 * Object016c1520, which holds its destructor inlined (the vtable stored, the
 * blocks at +0x1e8 and +0x110 released, then `lea rdi, [r14+0x330]; call
 * 0x134f620` and `lea rdi, [r14+0x318]; call 0x1347230`: the arrays at
 * +0xd0 and +0xb8). No destructor of its own in the executable. Its
 * constructor (func_010ef520.cpp) turns the two rows from the half turn
 * about the unit's VECTOR_Y (0x208b90 from -y to y) and its inverse. The
 * two floats behind the last array are its own: they are set behind
 * everything else of the member and stay two stores of four bytes ahead of the
 * clear at the holder's +0x470 (0x10d9e52, 0x10d9e5c), as two fields inside a
 * member do and two of the holder's own do not; the holder's +0x468, never
 * set, is this class's end, 16-byte aligned. Inferred, with that padding
 * for its one witness: no function from 0x10d5000 to 0x10f6000 reads the two,
 * at the holder's +0x460 and +0x464 or at +0x200 and +0x204 from a pointer to
 * this class (0x10ea8cb and 0x10ea8d9 take the holder's own +0x200 and
 * +0x204). The slots are not read. */
class Object016d59e0 : public Object016d59b0 /* derived name */
{
  public:
    Object016d59e0();

    virtual void FUN_0140ef50(); /* slot 1, not written */
    virtual void FUN_0140ecd0(); /* slot 3, not written */

  private:
    void *unknown70; /* +0x70 */
    u8 unknown78[0x8];
    Place016d59e0 place80; /* +0x80 */
    Reach016d59e0 reachb0; /* +0xb0 */
    float unknown200;      /* +0x200: 0.3 */
    float unknown204;      /* +0x204: 1/0.3 */
};

/* derived names: the members at +0x5b70 and +0x5ca0 of Object016c1520: a
 * class over Object016d5a70 that adds no slot (its vtable 0x16d5a70's
 * constant, merged): every frame set three frames long (FUN_010ef6e0), three
 * records, a pointer cleared (Track016d6010's form,
 * tlg_game_object016c1740.h) */
class Track016d5a70 : public Object016d5a70 /* derived name */
{
  public:
    Track016d5a70() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_010ef6e0(reinterpret_cast<FramePoser013fccf0 *>(this));
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x10daf4f, 0x10dafa5) */
        recordsc8.resize(3);
    }

  private:
    u8 unknown120[0x8];
    void *unknown128; /* +0x128 */
};

/* derived names: the members at +0x5dd0 and +0x5f00 of Object016c1520: the
 * same over Object016d5ac0 (its vtable 0x16d5ac0's constant, merged), three
 * frame entries */
class Track016d5ac0 : public Object016d5ac0 /* derived name */
{
  public:
    Track016d5ac0() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_010ef6e0(reinterpret_cast<FramePoser013fccf0 *>(this));
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x10db002, 0x10db058) */
        entries.resize(3);
    }

  private:
    u8 unknown11c[0xc];
    void *unknown128; /* +0x128 */
};

/* derived names: a frame set of func_010ef520.cpp made four frames long
 * (FUN_0140d2b0) and two frames after it, at +0x5670 and +0x56d0 of
 * Object016c1520 (half of Rig01078df0, tlg_game_object016c1280.h) */
struct Rig010ef520 {           /* derived name */
    FrameSet010ef520 set;      /* +0x0 */
    Frame016c1128 frames20[2]; /* +0x20 */
};

/* derived names: a position and a rotation, built as the origin and no
 * turn (the position cleared, the rotation the unit's VECTOR_W) */
struct Pose016c1520 { /* derived name */
    Pose016c1520();

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
};

/* derived names: the poses from +0x4b0 of Object016c1520: a vector
 * cleared, six poses, the fourth set to the unit's VECTOR_W in both and
 * copied to the sixth, fifth and third, then three ints, two halves and a
 * word of flags (FUN_010d9730's stores from +0x4b0 to +0x594) */
struct Poses016c1520 { /* derived name */
    Poses016c1520();

    Vec4 unknown0;           /* +0x0: cleared */
    Pose016c1520 poses10[6]; /* +0x10 */
    int unknownd0;           /* +0xd0 */
    int unknownd4;           /* +0xd4 */
    int unknownd8;           /* +0xd8 */
    float unknowndc;         /* +0xdc: 0.5 */
    float unknowne0;         /* +0xe0: 0.5 */
    /* +0xe4: one word of flags: FUN_010eab40 reads it whole and tests bits 0
     * and 1 (0x10eaeb3 to 0x10eaebe) */
    int flagse4; /* derived name */
};

/* derived names: 0x20 bytes, the points of a Chain016c1520, not built:
 * a position FUN_010f1cb0 sets on a sphere, then 0x10 bytes not traced */
struct Point016c1520 { /* derived name */
    Float4A position;  /* +0x0 */
    u8 unknown10[0x10];
};

/* derived names: 0x30 bytes, cleared, then set by FUN_014119e0: three
 * rows of four floats */
struct Joint016c1520 { /* derived name */

    /* a joint clears itself: the second run's address is formed for its loop,
     * ahead of the one clear the two runs' loops become (0x10da0c2 ahead of
     * 0x10da0cc, 0x10da1a9 ahead of 0x10da1b6) */
    Joint016c1520() : rows() {}

    Float4Data rows[3]; /* +0x0 */
};

/* derived name: a run of joints spread over an arc of `degrees`, each set
 * from the sines and cosines of its start, middle and end
 * (func_010ef520.cpp) */
void FUN_014119e0(Joint016c1520 *joints, int count, float degrees);

/* derived names: the head of the chains at +0x5a0 and +0x1aa0 of
 * Object016c1520: a vector cleared, one from the unit's VECTOR_W, 5.5, the
 * two counts, the items held after it and an array (FUN_010d9730's stores
 * at +0x5a0 and +0x1aa0) */
class ChainBase016c1520 /* derived name */
{
  public:
    ChainBase016c1520(int count, int count2, Point016c1520 *points);

    /* derived name: the points laid on a sphere of the radius, count
     * columns over 300 degrees by count2 rows over 180 */
    void FUN_010f1cb0();

  private:
    Vec4 unknown0;  /* +0x0: cleared */
    Vec4 unknown10; /* +0x10: VECTOR_W */
    u8 unknown20[0x8];
    float radius; /* +0x28: 5.5; derived name */
    int count;    /* +0x2c */
    int count2;   /* +0x30 */
    u8 unknown34[0x4];
    Point016c1520 *points; /* +0x38: count * count2 of them */
    u8 unknown40[0x8];
    Array01343a80<u32> array48; /* +0x48: elements not traced */
};

/* derived names: the chain with its own Count * 10 points, Count joints and ten
 * more, each run of joints cleared then set (300 and 180), then
 * FUN_010f1cb0 */
template <int Count> class Chain016c1520 : public ChainBase016c1520 /* derived name */
{
  public:
    Chain016c1520() : ChainBase016c1520(Count, 10, points60), unknownA(300.0f), unknownB(180.0f)
    {
        FUN_014119e0(joints, Count, 300.0f);
        FUN_014119e0(joints2, 10, 180.0f);
        FUN_010f1cb0();
    }

  private:
    Point016c1520 points60[Count * 10]; /* +0x60 */
    Joint016c1520 joints[Count];
    Joint016c1520 joints2[10];
    float unknownA; /* 300 */
    float unknownB; /* 180 */
};

/* derived names: the two arrays at +0x5500 of Object016c1520, each made
 * five long */
struct Pair5500016c1520 { /* derived name */

    Pair5500016c1520()
    {
        /* the test of the block's tag kept (ownerOfBlock(), tlg_game_block.h): 0x10da2b9, 0x10da347 */
        array0.resize(5);
        array18.resize(5);
    }

    Array01343a80<u32> array0;  /* +0x0 */
    Array01343a80<u32> array18; /* +0x18 */
};

/* derived names: the fields at +0x5530 of Object016c1520: eleven ints
 * cleared, a pointer, then two points from the unit's VECTOR_W */
struct Points5530016c1520 { /* derived name */
    Points5530016c1520();

    int unknown0[11]; /* +0x0 */
    u8 unknown2c[0x4];
    void *unknown30; /* +0x30 */
    u8 unknown38[0x8];
    Float4 point40; /* +0x40 */
    Float4 point50; /* +0x50 */
};

/* derived names: 0x40 bytes: an index, then a vector cleared, one from the
 * unit's VECTOR_W and one cleared (Frame016c1128 and a vector) */
struct Bone016c1520 { /* derived name */
    Bone016c1520();

    int index;      /* +0x0 */
    Vec4 unknown10; /* +0x10: cleared */
    Vec4 unknown20; /* +0x20: VECTOR_W */
    Vec4 unknown30; /* +0x30: cleared */
};

/* derived names: the member at +0x5730 of Object016c1520: a class over
 * Object016d5a10 that adds no slot (FUN_010d9730 stores 0x16d5a20 twice,
 * 0x10da4d8 and 0x10da7bc): the fields cleared, four bones indexed 0, 2, 4
 * and 6, then the two ints made 0 and 2 (Track016d5b90's form,
 * tlg_game_object016c15c0.h) */
class Track016d5a10 : public Object016d5a10 /* derived name */
{
  public:
    Track016d5a10() : unknown128(), unknown138(0)
    {
        unknowna0 = 2;
        unknown9c = 0;
        bones[0].index = 0;
        bones[1].index = 2;
        bones[2].index = 4;
        bones[3].index = 6;
        /* behind the indices (0x10da8b3, then 0x10da8bd and 0x10da8c5) */
        for (int i = 0; i < 5; ++i)
            unknown240[i] = 0;
    }

  private:
    void *unknown128[2];   /* +0x128 */
    int unknown138;        /* +0x138 */
    Bone016c1520 bones[4]; /* +0x140 */
    void *unknown240[5];   /* +0x240 */
};

/* derived names: the member at +0x59a0 of Object016c1520: a class over
 * Part016d5a48 (FUN_010d9730 stores 0x16d5a58 a second time) with a
 * pointer cleared and a frame (Track016d5bc8's form,
 * tlg_game_object016c15c0.h) */
class Track016d5a48 : public Part016d5a48 /* derived name */
{
  public:
    Track016d5a48() : unknown198(0) {}

  private:
    void *unknown198; /* +0x198: null from the constructor (0x10daed5); read at 0x10e63ce */
    void *unknown1a0; /* +0x1a0: not set by the constructor; read at 0x10e6249 */
    u8 unknown1a8[0x8];
    Frame016c1128 frame1b0; /* +0x1b0 */
};

/* derived names: 0x20 bytes, 16-byte aligned: a vector cleared through its
 * subscript, as BoundingVolume's are, and a pointer. One 24-byte clear made in
 * the constructor's own function: it stands ahead of the clear of the array
 * after it (0x10d9e66, 0x10d9e6e, then 0x10d9e79), and its first store is not
 * an aligned one. Inferred: the class; the eight bytes ahead of it (+0x468)
 * and its last eight are never set */
struct Cleared016c1520 { /* derived name */

    Cleared016c1520() : unknown0(0.0f), unknown10(0) {}

    Float4A unknown0; /* +0x0 */
    void *unknown10;  /* +0x10 */
};

/* derived names: the class whose vtable is at 0x016c1520
 * (config/vtables.derived.base.txt, stored by FUN_010d9730), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010db160 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010d55c0 takes the
 * first type of the pair at 0x5ad1ef8. The fields are traced where
 * FUN_010ea4b0 reads them and where the destructor releases them: the shape
 * of FUN_010c7430 (leaf_010c7430.cpp) with this class's offsets, a member at
 * +0x260 and six track members from +0x5730 (tlg_game_object0140dc00.h). */
class Object016c1520 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_010d9730 (func_010ef520.cpp): the two bases, the tuning values,
     * the members built in member order, then the flags, the Name from a
     * string and the pointers after it */
    Object016c1520(const Name &name);
    virtual ~Object016c1520();

    /* the owner's rate under the object's name read (0x10e9f9b) */
    void readRate() /* derived name */
    {
        rate1b0 = owner28->rateOf(name210)->values.state;
        rate1b4 = owner28->rateOf(name210)->values.direction;
    }

    void FUN_010dbbd0(); /* derived name: called once the slots are made; not traced */
    void FUN_010ddf10(); /* derived name: called first in pass 1; not traced */

    /* the fields from +0x194 to +0x260 as the run of the maker's slot 5
     * (func_010ef520.cpp, inlined in FUN_010e9860) reads and sets them */
    u8 unknown194[0x18]; /* +0x194: in the tail padding of Object013cd320; not traced */
    int unknown1ac;      /* +0x1ac: set, the run waits on the owner's signal instead */
    int rate1b0;         /* +0x1b0 */
    int rate1b4;         /* +0x1b4 */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

    int unknown1c0[5]; /* +0x1c0: cleared */
    int unknown1d4;    /* +0x1d4 */
    int unknown1d8;    /* +0x1d8: -1 */
    int unknown1dc;    /* +0x1dc: -1 */
    float unknown1e0;  /* +0x1e0: 0.2 */
    float unknown1e4;  /* +0x1e4: 0.24 */
    float unknown1e8;  /* +0x1e8: 0.462 */
    int unknown1ec;    /* +0x1ec */
    float unknown1f0;  /* +0x1f0: 1.35 */
    float unknown1f4;  /* +0x1f4: 5.4 */
    float unknown1f8;  /* +0x1f8: 0.75 */
    float unknown1fc;  /* +0x1fc: 3 */
    float unknown200;  /* +0x200: 0.7 */
    float unknown204;  /* +0x204: 3 */
    float unknown208;  /* +0x208: 1 */
    float unknown20c;  /* +0x20c: 3.4 */
    Name name210;      /* +0x210: released by the destructor */
    bool done214;      /* +0x214: set, the run stops after the slots */
    u8 unknown215[0x3];
    int unknown218; /* +0x218: -1 from the constructor */
    int unknown21c; /* +0x21c: -1 from the constructor */
    int active220; /* +0x220: cleared by the destructor where it is set; set once the slots are made */
    int bound224; /* +0x224: set after the first pass 2 */

    Registry00f516f0 *registry; /* +0x228: the array this object is entered in, or null */
    Object016c1558 *maker;      /* +0x230: the object that made it */
    AtomicRef0045c470<Object016b9108> held; /* +0x238: a counted reference */

    Object016b85e0 *node240;   /* +0x240: the context's node */
    void *unknown248;          /* +0x248: the owner's pointer at +0xb8 */
    Owner00f707b0 *owner250;   /* +0x250 */
    Waiter010e9860 *waiter258; /* +0x258: the owner's at +0x188 */

  private:
    Object016d59e0 part260;      /* +0x260 */
    Cleared016c1520 unknown470;  /* +0x470 */
    Array01343a80<u32> array490; /* +0x490: elements not traced */
    u8 unknown4a8[0x8];
    Poses016c1520 poses4b0;        /* +0x4b0 */
    Chain016c1520<13> chain5a0;    /* +0x5a0 */
    Chain016c1520<39> chain1aa0;   /* +0x1aa0 */
    Pair5500016c1520 pair5500;     /* +0x5500 */
    Points5530016c1520 points5530; /* +0x5530 */
    Object013f7ea0 list5590;       /* +0x5590 */
    Rig010ef520 rig5670;           /* +0x5670 */
    Rig010ef520 rig56d0;           /* +0x56d0 */
    Track016d5a10 track5730;       /* +0x5730 */
    Track016d5a48 track59a0;       /* +0x59a0 */
    Track016d5a70 track5b70;       /* +0x5b70: destroyed by FUN_0140dc00 */
    Track016d5a70 track5ca0;       /* +0x5ca0: destroyed by FUN_0140dc00 */
    Track016d5ac0 track5dd0;       /* +0x5dd0: destroyed by FUN_0140d9d0 */
    Track016d5ac0 track5f00;       /* +0x5f00: destroyed by FUN_0140d9d0 */
    u8 unknown6030[0x10]; /* to the registered 0x6040 bytes ("condorA_avoidWall_Instance") */
};

/* derived name: the pair of tables of Object016c1520 (the first, the type its
 * creator FUN_010d55c0 takes) and of the class below (the second, FUN_010e9700's) */
extern Tables00c1ac70 D_5ad1ef8;

/* derived names: the class whose vtable is at 0x16c1558
 * (config/vtables.derived.base.txt, stored by FUN_010e9700 FUN_010ea4b0), over
 * Base016b4560 (its creator FUN_010e9700 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_010ea7e0, slot 1, is the deleting destructor; its destructor
 * is in leaf_010ea4b0.cpp, its slot 5 in func_010ef520.cpp, the unit whose
 * VECTOR_W the run's slots read. */
class Object016c1558 : public Base016b4560 /* derived name */
{
  public:
    Object016c1558(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1558();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_010e9860 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
