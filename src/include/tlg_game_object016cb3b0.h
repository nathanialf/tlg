/* src/include/tlg_game_object016cb3b0.h: the class whose vtable is at
 * 0x16cb3b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB3B0_H
#define TLG_GAME_OBJECT016CB3B0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the record of a spring's parameters, five times in
 * Object016cb3b0 (the registration, leaf_006233e0.cpp, names each part
 * "<name>Str", "<name>Range", "<name>Fric"); its constructor clears the
 * parameters and then sets the mode: the base stores each record's 3 after
 * its zeros (0x6232a9 after 0x623297 and 0x62329f) */
struct Spring016cb3b0 {
    Spring016cb3b0() : str(0.0f), range(), fric()
    {
        mode = 3;
    }

    int mode;       /* +0x0: 3 from the constructor */
    float str;      /* +0x4 */
    float range[2]; /* +0x8 */
    float fric[2];  /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16cb3b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00623110,
 * func_00640dc0.cpp, and its destructor FUN_0135fed0), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. 0x150 bytes: from the constructor: empty Names at +0x28, +0x30
 * and +0x34 among zeros from +0x24, a copy of func_00640dc0.cpp's VECTOR_W
 * (0x580f920) at +0x40, the registered floats and pairs from +0x50
 * (leaf_006233e0.cpp's records: the kind-4 records floats, the kind-5 ones
 * Float2), the pitch limits -90 and 90 at +0x7c, five records of a count (3, 3, 1, 3, 3) and
 * zeros from +0x84, the bounds again at +0x104, a locked array of Names
 * at +0x110, (30, 90, 0.1, 0.5) at +0x128, 0.25 at +0x138, an empty Name
 * at +0x13c and zeros after it; the other fields are not traced. The
 * destructor is implicit: the complete one, FUN_0135fec0, is a jump to
 * the base-object one, FUN_0135fed0 (the Name at +0x13c, the array of
 * Names and the Names at +0x34, +0x30 and +0x28, then the root's
 * destructor in line), and the deleting one, FUN_013600f0, calls it: its
 * cost is over the inline limit of 325 (the inline hint). The class has
 * no key function, so the creator's unit emits the vtable with them. */
class Object016cb3b0 : public Object016b9108 /* derived name */
{
  public:
    /* defined in func_00640dc0.cpp, the file whose VECTOR_W it reads */
    Object016cb3b0(const Name &name);

  private:
    int unknown24; /* +0x24: 0 from the constructor */
    Name name28;   /* +0x28 */
    int unknown2c; /* +0x2c: 0 from the constructor */
    Name name30;   /* +0x30 */
    Name name34;   /* +0x34 */
    int unknown38; /* +0x38: 0 from the constructor */
    u8 unknown3c[0x4];
    Float4 unknown40;             /* +0x40: a copy of VECTOR_W */
    int ofsType;                  /* +0x50: registered; 0 from the constructor */
    float strength;               /* +0x54: registered; 1 from the constructor */
    float ratio;                  /* +0x58: registered; 1 from the constructor */
    float gazeStr;                /* +0x5c: registered; 1 from the constructor */
    float rodLength;              /* +0x60: registered; 0 from the constructor */
    int rodLengthType;            /* +0x64: registered; 0 from the constructor */
    Float2 variableRange;         /* +0x68: registered (kind 5); (0, 5) from the constructor */
    float variableRatio;          /* +0x70: registered; 1 from the constructor */
    float variableGazeStr;        /* +0x74: registered; 1 from the constructor */
    float variableRodLength;      /* +0x78: registered; 0 from the constructor */
    Float2 variablePitchLimit;    /* +0x7c: registered (kind 5); FLOAT2_LIMITS_90 copied whole */
    Spring016cb3b0 variablePitch; /* +0x84: "variablePitch{Str,Range,Fric}" */
    Spring016cb3b0 variableYaw;   /* +0x9c: "variableYaw{Str,Range,Fric}" */
    int countb4;                  /* +0xb4: 1 from the constructor */
    int unknownb8[7];             /* +0xb8: "targetDelayPos{Str,Range,Fric}" from +0xb8 */
    Spring016cb3b0 pitch;         /* +0xd4: "pitch{Str,Range,Fric}" */
    Spring016cb3b0 yaw;           /* +0xec: "yaw{Str,Range,Fric}" */
    Float2 pitchLimit;            /* +0x104: registered (kind 5); (-90, 90) from the constructor */
    u8 unknown10c[0x4];
    Array01343a80<Name> names110; /* +0x110 */
    Float4 unknown128;            /* +0x128: (30, 90, 0.1, 0.5) from the constructor */
    float unknown138;             /* +0x138: 0.25 from the constructor */
    Name name13c;                 /* +0x13c */
    int unknown140;               /* +0x140: 0 from the constructor */
    int unknown144;               /* +0x144: 0 from the constructor */
    u8 unknown148[0x8];
};

#endif
