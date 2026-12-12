/* src/include/tlg_game_object016abd48.h: the class whose vtable is at 0x16abd48
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ABD48_H
#define TLG_GAME_OBJECT016ABD48_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_table0134fb80.h"

/* derived names: three lists of names, two of them at +0x1080 of
 * Object016abd48 (an array: the second's address kept across the first's
 * destructor, `lea rbx, [r13+0x1080]` at 0x608949), destroyed by their own destructor (FUN_0135e4a0,
 * leaf_0135e4a0.cpp), the last list first */
struct Lists0135e4a0 { /* derived name */
    ~Lists0135e4a0();

    Array01343a80<Name> first;  /* +0x0 */
    Array01343a80<Name> second; /* +0x18 */
    Array01343a80<Name> third;  /* +0x30 */
};

/* derived names: a record of 0x88 bytes, four of them at +0x738 to +0x8e8
 * of Object016abd48, 0x90 apart (the reference after the last one is at
 * +0x970, released before it): a name, two lists of names and three names
 * more, destroyed by its own destructor (FUN_0135e8c0, leaf_0135e8c0.cpp),
 * the last member first */
struct Record0135e8c0 { /* derived name */
    ~Record0135e8c0();

    Name name;                  /* +0x0 */
    Array01343a80<Name> first;  /* +0x8 */
    Array01343a80<Name> second; /* +0x20 */
    u8 unknown38[0x1c];
    Name name54; /* +0x54 */
    Name name58; /* +0x58 */
    u8 unknown5c[0x4];
    Name name60; /* +0x60 */
    u8 unknown64[0x24];
};

/* derived names: the class of the objects the array at +0x1038 of
 * Object016abd48 holds, over the root (not traced): the destructor tears
 * that array down in line, an instantiation of its own, while the three
 * arrays of references to the root call theirs (0x134f620) */
class Item016abd48_1038 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16abd48
 * (config/vtables.derived.base.txt, stored by FUN_006071a0 FUN_00608580), 0x1230 bytes
 * (`mov edi, 0x1230` before operator new in its creator FUN_005f3810),
 * derived from Object016c81c0 (its complete destructor FUN_00608580 ends
 * `jmp 0xd687e0`). The fields are traced where that destructor tears them
 * down, the last first, after FUN_00609480 (the body); the rest is not
 * traced. FUN_0060a3c0, slot 1, is the deleting destructor. */
class Object016abd48 : public Object016c81c0 /* derived name */
{
  public:
    Object016abd48(const Name &name); /* FUN_006071a0 */
    virtual ~Object016abd48();

    void FUN_00609480(); /* derived name: not traced */

  private:
    Ref00503fb0<Object016b9108> reference98; /* +0x98 */
    Ref00503fb0<Object016b9108> referencea0; /* +0xa0 */
    u8 unknowna8[0xf8];
    Ref00503fb0<Object016b9108> references1a0[6]; /* +0x1a0 */
    OwnedBlock05943280 block1d0;                  /* +0x1d0 */
    u8 unknown1d8[0x58];
    Ref00503fb0<Object016b9108> reference230; /* +0x230 */
    u8 unknown238[0x30];
    Ref00503fb0<Object016b9108> reference268; /* +0x268 */
    u8 unknown270[0x28];
    Ref00503fb0<Object016b9108> reference298; /* +0x298 */
    Ref00503fb0<Object016b9108> reference2a0; /* +0x2a0 */
    u8 unknown2a8[0x8];
    Ref00503fb0<Object016b9108> reference2b0; /* +0x2b0 */
    u8 unknown2b8[0x8];
    Ref00503fb0<Object016b9108> reference2c0; /* +0x2c0 */
    u8 unknown2c8[0x28];
    Table01343090 table2f0; /* +0x2f0 */
    Name name710;           /* +0x710 */
    Name name714;           /* +0x714 */
    u8 unknown718[0x20];
    Record0135e8c0 record738; /* +0x738 */
    u8 unknown7c0[0x8];
    Record0135e8c0 record7c8; /* +0x7c8 */
    u8 unknown850[0x8];
    Record0135e8c0 record858; /* +0x858 */
    u8 unknown8e0[0x8];
    Record0135e8c0 record8e8;                                 /* +0x8e8 */
    Ref00503fb0<Object016b9108> reference970;                 /* +0x970 */
    Table0134fb80 table978;                                   /* +0x978 */
    Array05943280<Ref00503fb0<Object016b9108>> referencesd98; /* +0xd98 */
    Array05943280<Ref00503fb0<Object016b9108>> referencesdb0; /* +0xdb0 */
    u8 unknowndc8[0x38];
    Object016cb318 objecte00;                  /* +0xe00 */
    Ref00503fb0<Object016b9108> referenceff0;  /* +0xff0 */
    Ref00503fb0<Object016b9108> referenceff8;  /* +0xff8 */
    Ref00503fb0<Object016b9108> reference1000; /* +0x1000 */
    u8 unknown1008[0x18];
    Array05943280<Ref00503fb0<Object016b9108>> references1020; /* +0x1020 */
    Array05943280<Ref00503fb0<Item016abd48_1038>> items1038;   /* +0x1038 */
    Array05943280<Name> names1050;                             /* +0x1050 */
    Array05943280<Name> names1068;                             /* +0x1068 */
    Lists0135e4a0 lists1080[2];                                /* +0x1080 */
    u8 unknown1110[0x8];
    Ref00503fb0<Object016b9108> reference1118; /* +0x1118 */
    Ref00503fb0<Object016b9108> reference1120; /* +0x1120 */
    Ref00503fb0<Object016b9108> reference1128; /* +0x1128 */
    u8 unknown1130[0x10];
    Ref00503fb0<Object016b9108> reference1140; /* +0x1140 */
    Ref00503fb0<Object016b9108> reference1148; /* +0x1148 */
    u8 unknown1150[0xa8];
    Ref00503fb0<Object016b9108> reference11f8; /* +0x11f8 */
    u8 unknown1200[0x10];
    Array05943280<Name> names1210; /* +0x1210 */
    u8 unknown1228[0x8];
};

#endif
