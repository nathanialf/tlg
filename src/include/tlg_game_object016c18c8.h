/* src/include/tlg_game_object016c18c8.h: the class whose vtable is at
 * 0x016c18c8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C18C8_H
#define TLG_GAME_OBJECT016C18C8_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0143e060.h"

/* derived names: what the two tracks' contexts point to at +0x8 and that at
 * +0x220: one flag read (0x144f31b..0x144f326) */
struct Rig0144f1b0 { /* derived name */
    u8 unknown0[0x71b0];
    int unknown71b0; /* +0x71b0 */
};

struct Owner0144f1b0 { /* derived name */
    u8 unknown0[0x220];
    Rig0144f1b0 *unknown220; /* +0x220 */
};

/* derived names: what a track points to at +0x128: the frame its own is
 * taken into, the direction its x axis is leant away from (0x144bf83) and
 * how far it follows (FUN_0144f1b0) */
struct Context0144bdb0 { /* derived name */
    u8 unknown0[0x8];
    Owner0144f1b0 *owner; /* +0x8 */
    u8 unknown10[0x10];
    Frame016c1128 frame20; /* +0x20 */
    u8 unknown40[0x10];
    Float4A unknown50; /* +0x50 */
    u8 unknown60[0xc];
    int unknown6c; /* +0x6c */
    u8 unknown70[0x28];
    int unknown98;   /* +0x98 */
    float unknown9c; /* +0x9c: 0 to 1 */
};

/* derived names: the members at +0x1430 and +0x15e0 of Object016c18c8: a
 * class over Object016d6298 that adds no slot (its vtable 0x16d6298's
 * constant, merged): every frame set four frames long (FUN_01449480), three
 * records, then the fields after the part, 0x1b0 bytes (Track016d5d70's
 * form, tlg_game_object016c1640.h, with this family's callees and fields;
 * the stores from +0x128 before the frame sets are made: 0x1176af5 to
 * 0x1176b61, those from +0x190 not written) */
class Track016d6298 : public Object016d6298 /* derived name */
{
  public:
    Track016d6298() : context(0), unknown150(0), unknown154(0), held(0), unknown1a8(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_01449480(reinterpret_cast<FramePoser013fccf0 *>(this), 4);
        unknowne8 = 2;
        unknowne0 = 3;
        recordsc8.resize(3);
        unknown184 = 0.6403787f;
    }

    /* FUN_0144ef80 (leaf_0144ef80.cpp; FUN_01184060 calls it for both
     * members, 0x11901f7 and 0x1190507): the bend's limits raised */
    void FUN_0144ef80();

    /* FUN_0144bdb0 (leaf_0144bdb0.cpp; FUN_01184060 calls it for each of the
     * two): the frame at +0xa0 leant in its parent's space */
    void FUN_0144bdb0(const Frame016c1128 &parent, float rate, float blend); /* derived name */

    /* FUN_0144f1b0 (func_011908c0.cpp; FUN_01184060 calls it for each of the
     * two): the frame at +0xa0 held back to the kept one */
    void FUN_0144f1b0(); /* derived name */

  private:
    /* +0x120, +0x124: an angle in degrees and one 5 above it, raised by
     * FUN_0144ef80 when the fifth joint turns further */
    float unknown120;
    float unknown124;
    Context0144bdb0 *context; /* +0x128 */
    Frame016c1128 frame130;   /* +0x130 */
    int unknown150;           /* +0x150: 0 from the constructor */
    int unknown154;           /* +0x154: 0 from the constructor */
    Frame016c1128 kept;       /* +0x160: in the context's frame (FUN_0144f1b0) */
    int held;                 /* +0x180: 0 from the constructor; the kept frame is blended in */
    float unknown184;         /* +0x184: 0x3f23efdc from the constructor */
    u8 unknown188[0x20];
    void *unknown1a8; /* +0x1a8: null from the constructor */
};

/* derived names: the class whose vtable is at 0x16d6200 (twelve slots,
 * Object016d62e8's but for slot 7, 0x1456da0 for 0x1455350; stored by
 * FUN_01175460 after the part's constructor FUN_01449710 stored 0x16d62e8),
 * over Object016d62e8: the members at +0x1790 and +0x1960 of Object016c18c8,
 * four frames, four frame entries, 0x1d0 bytes (the stores from +0x128
 * before the frame sets are made, 0x1176cee to 0x1176d44: those from +0x170
 * are not all written) */
class Object016d6200 : public Object016d62e8 /* derived name */
{
  public:
    Object016d6200()
        : context(0), unknown130(0), unknown134(0), held(0), unknown164(0), unknown180(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_01449480(reinterpret_cast<FramePoser013fccf0 *>(this), 4);
        unknowne8 = 3;
        unknowne0 = 4;
        entries.resize(4);
    }

    virtual void slot7(); /* derived name; 0x1456da0, not traced */

    /* FUN_01450960 (func_011908c0.cpp): Track016d6298's FUN_0144f1b0 with
     * this class's fields and limit */
    void FUN_01450960(); /* derived name */

  private:
    u8 unknown11c[0xc];
    Context0144bdb0 *context; /* +0x128 */
    int unknown130;           /* +0x130: 0 from the constructor */
    int unknown134;           /* +0x134: 0 from the constructor */
    Frame016c1128 kept;       /* +0x140: in the context's frame (FUN_01450960) */
    int held;                 /* +0x160: 0 from the constructor; the kept frame is blended in */
    int unknown164;           /* +0x164: 0 from the constructor */
    u8 unknown168[0x18];
    void *unknown180; /* +0x180: null from the constructor */
    u8 unknown188[0x48];
};

/* derived names: a frame set of func_011908c0.cpp made four frames long
 * (FUN_01449170) and two frames after it, four of them from +0x3a0 of
 * Object016c18c8 (Rig010ef520's form, tlg_game_object016c1520.h) */
struct Rig011908c0 {           /* derived name */
    FrameSet011908c0 set;      /* +0x0 */
    Frame016c1128 frames20[2]; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x016c18c8
 * (config/vtables.derived.base.txt, stored by FUN_01175460), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01177b40 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01175300 takes the
 * first type of the pair at 0x5ad4c68. The fields are traced where
 * FUN_01181010 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, a member at
 * +0x5b0 and five track members from +0x1430 (tlg_game_object0143e060.h). */
class Object016c18c8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01175460 (func_011908c0.cpp): the two bases, the tuning values,
     * the members built in member order, then the flags, the Name from a
     * string and the pointers after it */
    Object016c18c8(const Name &name);
    virtual ~Object016c18c8();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x18];
    Name
        name1d8; /* +0x1d8: released by the destructor; "condorA_movementControl" from the constructor */
    bool done1dc; /* +0x1dc: false from the constructor */
    u8 unknown1dd[0x3];
    int unknown1e0; /* +0x1e0: -1 from the constructor */
    int unknown1e4; /* +0x1e4: -1 from the constructor */
    int active1e8;  /* +0x1e8: cleared by the destructor where it is set; 0 from the constructor */
    int unknown1ec; /* +0x1ec: 0 from the constructor */
    Registry00f516f0 *registry; /* +0x1f0: the array this object is entered in, or null */
    void *unknown1f8;           /* +0x1f8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x200: a counted reference */
    void *unknown208;                       /* +0x208: null from the constructor */
    void *unknown210;                       /* +0x210: null from the constructor */
    u8 unknown218[0x168];
    OwnedBlock05943280 block380; /* +0x380 */
    u8 unknown388[0x18];
    Rig011908c0 rigs3a0[4]; /* +0x3a0 */
    u8 unknown520[0x8];
    OwnedBlock05943280 block528; /* +0x528 */
    u8 unknown530[0x10];
    OwnedBlock05943280 block540; /* +0x540 */
    u8 unknown548[0x38];
    OwnedBlock05943280 block580; /* +0x580 */
    u8 unknown588[0x10];
    OwnedBlock05943280 block598; /* +0x598 */
    u8 unknown5a0[0x10];
    Object016d6358 track5b0; /* +0x5b0 */
    u8 unknown690[0xda0];
    Track016d6298 track1430;  /* +0x1430: destroyed by FUN_01449c70 */
    Track016d6298 track15e0;  /* +0x15e0: destroyed by FUN_01449c70 */
    Object016d6200 track1790; /* +0x1790: destroyed by FUN_01449a40 */
    Object016d6200 track1960; /* +0x1960: destroyed by FUN_01449a40 */
    Whole016d6270 track1b30;  /* +0x1b30 */
};

#endif
