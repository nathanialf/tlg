/* src/include/tlg_game_object016a8e30.h: the class whose vtable is at 0x16a8e30
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8E30_H
#define TLG_GAME_OBJECT016A8E30_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00415bb0.h"

class Object016a8430; /* tlg_game_object016a8430.h: the condor ("CondorAi2Ext") */

/* derived names: the 0xb0-byte elements of the array at +0x3b10 of
 * Object016a8e30: four arrays of plain values, released the last first */
struct Element016a8e30_3b10 /* derived name */
{
    u8 unknown0[0x30];
    Array05943280<u32> values30; /* +0x30 */
    u8 unknown48[0x8];
    Array05943280<u32> values50; /* +0x50 */
    u8 unknown68[0x8];
    Array05943280<u32> values70; /* +0x70 */
    u8 unknown88[0x10];
    Array05943280<u32> values98; /* +0x98 */
};

/* derived names: the 0x40-byte elements of the array at +0x3a10 of
 * Object016a8e30: an array of plain values and a name at +0x34, the name
 * released first */
struct Element016a8e30_3a10 /* derived name */
{
    Array05943280<u32> values; /* +0x0 */
    u8 unknown18[0x1c];
    Name name; /* +0x34 */
    u8 unknown38[0x8];
};

/* derived names: the elements of the array at +0x39f8, of the same layout
 * but a type of their own: the base holds both arrays' teardowns in line,
 * which the link gives an array destructor with one caller (one
 * instantiation for both stays a call) */
struct Element016a8e30_39f8 /* derived name */
{
    Array05943280<u32> values; /* +0x0 */
    u8 unknown18[0x1c];
    Name name; /* +0x34 */
    u8 unknown38[0x8];
};

/* derived names: 64 records in place and their count at +0x2c00 (0x2c10
 * bytes with the padding to 16), which the
 * destructor clears before the records go (`mov dword [r13+0x34a0], 0`
 * ahead of the loop over all 64 at 0x3996e5) */
struct Records016a8e30 /* derived name */
{
    ~Records016a8e30()
    {
        count = 0;
    }

    Record00415bb0 records[64]; /* +0x0 */
    u32 count;                  /* +0x2c00 */
};

/* derived names: the class whose vtable is at 0x16a8e30
 * (config/vtables.derived.base.txt, stored by FUN_00396440 FUN_00398d90), 0x3c50 bytes
 * (`mov edi, 0x3c50` before operator new in its creator FUN_00387450),
 * derived from Object016b9108 (its complete destructor FUN_00398d90 ends
 * with that class's destructor in line and stores no other vptr). Its
 * constructor FUN_00396440 is not written; the fields are traced where the
 * complete destructor tears them down, the last first, after the records
 * at +0x3558 (made with new[]) are deleted. FUN_0039a4c0, slot 1, is the
 * deleting destructor. */
class Object016a8e30 : public Object016b9108 /* derived name */
{
  public:
    Object016a8e30(const Name &name); /* FUN_00396440 */
    virtual ~Object016a8e30();

    /* derived name: FUN_003a7c40 (func_003bd310.cpp), the condor's path
     * moved up or down to the navigation mesh when dynamicFitPath is set */
    void fitPath(Object016a8430 *condor);

  private:
    u8 unknown24[0x14];
    Array05943280<u32> values38; /* +0x38 */
    u8 unknown50[0x60];
    Array05943280<u32> valuesb0; /* +0xb0 */
    u8 unknownc8[0x8c];
    Name name154; /* +0x154 */
    u8 unknown158[0xf8];
    Array05943280<u32> values250; /* +0x250 */
    Array05943280<u32> values268; /* +0x268 */
    u8 unknown280[0x100];
    Array05943280<u32> values380;             /* +0x380 */
    Array05943280<u32> values398;             /* +0x398 */
    Ref00503fb0<Object016b9108> reference3b0; /* +0x3b0 */
    Ref00503fb0<Object016b9108> reference3b8; /* +0x3b8 */
    u8 unknown3c0[0x10];
    Ref00503fb0<Object016b9108> reference3d0; /* +0x3d0 */
    Ref00503fb0<Object016b9108> reference3d8; /* +0x3d8 */
    u8 unknown3e0[0x10];
    Ref00503fb0<Object016b9108> reference3f0; /* +0x3f0 */
    Ref00503fb0<Object016b9108> reference3f8; /* +0x3f8 */
    u8 unknown400[0x10];
    Ref00503fb0<Object016b9108> reference410; /* +0x410 */
    Ref00503fb0<Object016b9108> reference418; /* +0x418 */
    u8 unknown420[0xc0];
    Array05943280<u32> values4e0; /* +0x4e0 */
    Array05943280<u32> values4f8; /* +0x4f8 */
    Array05943280<u32> values510; /* +0x510 */
    Array05943280<u32> values528; /* +0x528 */
    Array05943280<u32> values540; /* +0x540 */
    Array05943280<u32> values558; /* +0x558 */
    Array05943280<u32> values570; /* +0x570 */
    Array05943280<u32> values588; /* +0x588 */
    u8 unknown5a0[0x10];
    int dynamicFitPath; /* +0x5b0: registered */
    u8 unknown5b4[0x84];
    Ref00503fb0<Object016b9108> reference638; /* +0x638 */
    Ref00503fb0<Object016b9108> reference640; /* +0x640 */
    u8 unknown648[0x78];
    Array05943280<Name> names6c0; /* +0x6c0 */
    u8 unknown6d8[0x8];
    Array05943280<Name> names6e0; /* +0x6e0 */
    Array05943280<Name> names6f8; /* +0x6f8 */
    Array05943280<u32> values710; /* +0x710 */
    u8 unknown728[0x40];
    Array05943280<u32> values768; /* +0x768 */
    Array05943280<u32> values780; /* +0x780 */
    u8 unknown798[0x78];
    Name name810; /* +0x810 */
    Name name814; /* +0x814 */
    u8 unknown818[0x58];
    Array05943280<u32> values870; /* +0x870 */
    Array05943280<u32> values888; /* +0x888 */
    Records016a8e30 records8a0;   /* +0x8a0 */
    u8 unknown34b0[0x10];
    Array05943280<u32> values34c0; /* +0x34c0 */
    Array05943280<u32> values34d8; /* +0x34d8 */
    u8 unknown34f0[0x68];
    Record00415bb0 *records3558;   /* +0x3558 */
    Array05943280<u32> values3560; /* +0x3560 */
    Array05943280<u32> values3578; /* +0x3578 */
    u8 unknown3590[0xe0];
    Name name3670; /* +0x3670 */
    u8 unknown3674[0x17c];
    Array05943280<u32> values37f0; /* +0x37f0 */
    u8 unknown3808[0x88];
    Array05943280<u32> values3890; /* +0x3890 */
    u8 unknown38a8[0x88];
    Array05943280<u32> values3930; /* +0x3930 */
    u8 unknown3948[0x88];
    Array05943280<u32> values39d0; /* +0x39d0 */
    u8 unknown39e8[0x10];
    Array05943280<Element016a8e30_39f8> elements39f8; /* +0x39f8 */
    Array05943280<Element016a8e30_3a10> elements3a10; /* +0x3a10 */
    u8 unknown3a28[0x88];
    Array05943280<u32> values3ab0; /* +0x3ab0 */
    u8 unknown3ac8[0x8];
    Array05943280<u32> values3ad0; /* +0x3ad0 */
    u8 unknown3ae8[0x8];
    Array05943280<u32> values3af0; /* +0x3af0 */
    u8 unknown3b08[0x8];
    Array05943280<Element016a8e30_3b10> elements3b10; /* +0x3b10 */
    u8 unknown3b28[0x8];
    Array05943280<u32> values3b30; /* +0x3b30 */
    u8 unknown3b48[0x38];
    Array05943280<u32> values3b80; /* +0x3b80 */
    u8 unknown3b98[0x38];
    Array05943280<u32> values3bd0; /* +0x3bd0 */
    Array05943280<u32> values3be8; /* +0x3be8 */
    u8 unknown3c00[0x8];
    Array05943280<u32> values3c08; /* +0x3c08 */
    Array05943280<u32> values3c20; /* +0x3c20 */
    Array05943280<u32> values3c38; /* +0x3c38 */
};

#endif
