/* src/include/tlg_game_object016ae5f8.h: the class whose vtable is at 0x16ae5f8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE5F8_H
#define TLG_GAME_OBJECT016AE5F8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b87c8.h"

/* derived names: the 0xe0-byte records of Object016ae5f8 from +0x70
 * (twenty: its destructor walks them last first, `add rbx, -0xe0`): four
 * locked arrays of elements with no destructor, whose blocks it gives back;
 * the element types are not traced. The constructor clears the floats at
 * +0x70 and +0x90 and the two words at +0xcc and leaves the rest (0x812620
 * to 0x812716). */
struct Record016ae5f8 { /* derived name */

    Record016ae5f8()
        : unknown70(0.0f, 0.0f, 0.0f, 0.0f), unknown80(0.0f), unknown84(0.0f), unknown88(0.0f),
          unknown90(0.0f, 0.0f, 0.0f, 0.0f), unknowna0(0.0f), unknowna4(0.0f), unknowna8(0.0f),
          unknowncc(0), unknownd0(0)
    {
    }

    Array01343a80<u32> unknown0;  /* +0x0 */
    Array01343a80<u32> unknown18; /* +0x18 */
    Array01343a80<u32> unknown30; /* +0x30 */
    u8 unknown48[0x28];
    /* +0x70, +0x90: four floats each, not aligned to 16 bytes (the unaligned
     * stores at 0x8126d4 and 0x8126de) */
    Float4 unknown70;
    float unknown80; /* +0x80 */
    float unknown84; /* +0x84 */
    float unknown88; /* +0x88 */
    float unknown8c; /* +0x8c: not traced */
    Float4 unknown90;
    float unknowna0;              /* +0xa0 */
    float unknowna4;              /* +0xa4 */
    float unknowna8;              /* +0xa8 */
    float unknownac;              /* +0xac: not traced */
    Array01343a80<u32> unknownb0; /* +0xb0 */
    int unknownc8;                /* +0xc8: not traced */
    int unknowncc;                /* +0xcc */
    int unknownd0;                /* +0xd0 */
    u8 unknownd4[0xc];
};

static_assert(sizeof(Record016ae5f8) == 0xe0, "Record016ae5f8");

/* derived names: a time that runs up to a limit; FUN_00815930 starts it
 * again from zero with a new random limit (0x815b01 to 0x815b94, 0x815dba
 * to 0x815e33) */
struct Timer016ae5f8 { /* derived name */

    Timer016ae5f8() : elapsed(0.0f), limit(0.0f) {}

    float elapsed; /* +0x0 */
    float limit;   /* +0x4 */
};

/* derived name: the class of the three objects FUN_00812ec0 is given, one
 * over the references' (`cmp rsi, rbx` at 0x812ef4, the new pointer
 * first); not traced */
struct Object00812ec0 : Object016b9108 {};

/* derived names: the class whose vtable is at 0x16ae5f8
 * (config/vtables.derived.base.txt, stored by FUN_008125d0 FUN_00812ac0), 0x1240 bytes
 * (`mov edi, 0x1240` before operator new in its creator FUN_00812470),
 * derived from Object016b9108 (its constructor 0x8125d0 first calls 0xcb6310, that
 * class's constructor). Its fields are traced where its constructor
 * (leaf_00812ac0.cpp) fills them and where its destructor (FUN_00812ac0, the key function; FUN_00812ea0
 * the deleting one) tears them down. */
class Object016ae5f8 : public Object016b9108 /* derived name */
{
  public:
    Object016ae5f8(const Name &name); /* 0x8125d0, its row named after it (D15) */
    virtual ~Object016ae5f8();

    /* FUN_00812ec0, called by FUN_008178a0 */
    void setObjects(Object00812ec0 *first, Object00812ec0 *second,
                    Object00812ec0 *third); /* derived name */

  private:
    /* four times of their own, each tested in its own block of FUN_00815930
     * (0x815b01, 0x815b9a, 0x815c56) */
    Timer016ae5f8 timer24; /* +0x24 */
    Timer016ae5f8 timer2c; /* +0x2c */
    Timer016ae5f8 timer34; /* +0x34 */
    Timer016ae5f8 timer3c; /* +0x3c */
    u8 unknown44[0xc];
    Float4A unknown50; /* +0x50 */
    float angle60;     /* +0x60 */
    float angle64;     /* +0x64 */
    u8 unknown68[0x8];
    Record016ae5f8 records[20];                 /* +0x70 */
    AtomicRef0045c470<Object016b9108> held11f0; /* +0x11f0 */
    AtomicRef0045c470<Object016b9108> held11f8; /* +0x11f8 */
    AtomicRef0045c470<Object016b9108> held1200; /* +0x1200 */
    /* +0x1208: the five lights the constructor makes, each handed to
     * FUN_00c57220 by the destructor's body */
    RefArray0134f620<Object016b87c8> lights1208;
    Array01343a80<Timer016ae5f8> timers1220; /* +0x1220: one for each light */
    /* the rest of the 0x1240 bytes (registered "ElectricityEffect", size
     * 0x1240, at 0x1c326c) */
    u8 unknown1238[0x8];
};

#endif
