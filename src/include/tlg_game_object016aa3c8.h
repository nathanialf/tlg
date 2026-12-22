/* src/include/tlg_game_object016aa3c8.h: the class whose vtable is at
 * 0x16aa3c8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA3C8_H
#define TLG_GAME_OBJECT016AA3C8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_frame.h"
#include "tlg_game_vector.h"

/* derived names: the part at +0x90 of the record below, 0x30 bytes: made
 * with its array and the unit's VECTOR_W, then set back, the array emptied
 * through the owner its block's header names (the constructor at 0x4bf950
 * stores +0xb0 before the two fields and the array's emptying, 0x4bf9a9:
 * `movzx ecx, byte [rsi-0x10]; xor edi, edi; cmp ecx, 0xa; jne`, and again
 * after them). Defined in func_004cd040.cpp, the unit whose VECTOR_W it
 * reads. */
struct Part01353240_90 { /* derived name */
    Part01353240_90();

    float unknown0; /* +0x0: a float or an int: the reset stores it apart from +0x4 */
    int unknown4;   /* +0x4 */
    Array01343a80<Vector4> vectors8; /* +0x8 */
    Vector4 unknown20;               /* +0x20: VECTOR_W */
};

/* derived names: a record of the class below, at its +0x260 (its
 * constructor builds the members, then calls reset); 0x140 bytes. The
 * registration names the member flyModeWork and its float at +0x7c
 * testRotDeg; the other fields' meanings are not traced. */
struct Record01353240 { /* derived name */

    /* the record made (its frames, its names, its part, its vectors cleared
     * and +0x110 VECTOR_W), then set back by its reset (called, 0x4bfa2b):
     * the link puts it in line, the unit does not (the zeros before it in
     * the class's constructor are one memset of their own, 0x4bf89a) */
    Record01353240() : unknown110(VECTOR_W)
    {
        reset();
    }

    void reset(); /* derived name */

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    float unknown60;       /* +0x60 */
    float unknown64;       /* +0x64 */
    float unknown68;       /* +0x68 */
    float unknown6c;       /* +0x6c */
    float unknown70;       /* +0x70 */
    float unknown74;       /* +0x74 */
    float unknown78;       /* +0x78 */
    float unknown7c;       /* +0x7c: 90 from reset */
    Name name80;           /* +0x80 */
    Name name84;           /* +0x84 */
    u8 unknown88[0x8];
    Part01353240_90 part90; /* +0x90 */
    Vector4 unknownc0[4];   /* +0xc0 */
    int unknown100;         /* +0x100 */
    Vector4 unknown110;     /* +0x110: VECTOR_W from reset */
    Vector4 unknown120;     /* +0x120 */
    bool unknown130;        /* +0x130 */
};

/* derived names: the two frames at +0x3a0 of the class below, made and
 * then set to the same values again (the constructor's eight stores from
 * 0x4bfa3f to 0x4bfa97, before the fields after them) */
struct Frames016aa3c8_3a0 { /* derived name */
    Frames016aa3c8_3a0();

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16aa3c8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004bf730 and its
 * destructor FUN_004bfb50), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced) and names. The destructor is the class's key function
 * (leaf_004bfb50.cpp), so that unit emits the vtable and the destructors. */
class Object016aa3c8 : public Object016aaa40 /* derived name */
{
  public:
    /* FUN_004bf730, func_004cd040.cpp */
    Object016aa3c8(const Name &name);
    virtual ~Object016aa3c8();
    /* slot 7 (its pointer at 0x16aa410): FUN_004c0160 (func_004cd040.cpp) */
    virtual void FUN_001af750();
    /* slot 8 (its pointer at 0x16aa418): FUN_004c0560 (leaf_004c0560.cpp) */
    virtual void slot8(); /* derived name */

    /* slot 27 (its pointer at 0x16aa4b0): FUN_004cc900 (func_004cd040.cpp): the volume of
     * the class's sensors made on the head joint */
    virtual void slot27(); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held1a0;     /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Name> names1f0;            /* +0x1f0 */
    Array01343a80<Entry016aaa40> entries208; /* +0x208 */
    Name name220;                            /* +0x220 */
    Name name224;                            /* +0x224 */
    u8 unknown228[0x8];
    /* +0x230, +0x240: the root joint's ("jt_Origin") offset at the end of
     * the clips of the states "BAT_fly_start" and "BAT_fly_end" (slot 7),
     * cleared by the constructor */
    Vec4 flyStartOrigin;          /* derived name */
    Vec4 flyEndOrigin;            /* derived name */
    bool originsRead;             /* +0x250: set by slot 7; derived name */
    Record01353240 record260;     /* +0x260 */
    Frames016aa3c8_3a0 frames3a0; /* +0x3a0 */
    int unknown3e0;               /* +0x3e0 */
    int unknown3e4;               /* +0x3e4 */
    u8 unknown3e8;                /* +0x3e8 */
    Vec4 unknown3f0;              /* +0x3f0 */
    u64 unknown400;               /* +0x400 */
    u8 unknown408;                /* +0x408 */
    Vec4 unknown410;              /* +0x410 */
    int unknown420;               /* +0x420 */
    float unknown424[4];          /* +0x424: (1, 1, 1, 4) */
    float unknown434;             /* +0x434: 0.1 */
    int unknown438;               /* +0x438 */
    float unknown43c[4];          /* +0x43c: (10, 40, 10, 30) */
    float unknown44c;             /* +0x44c: 1.7 */
    float unknown450;             /* +0x450: 5 */
    Name name454;                 /* +0x454 */
    Name name458;                 /* +0x458 */
};

#endif
