/* src/include/tlg_game_object016a8110.h: the class whose vtable is at 0x16a8110
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8110_H
#define TLG_GAME_OBJECT016A8110_H

#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016c7cb8.h"

/* derived names: the counted objects the arrays of references of the class
 * below refer to, one class each (+0x160, +0x250, +0x268, +0x280); nothing of them
 * is traced but their base (each array's destructor is held in line, one
 * call site of its own) */
class Item016a8110a : public Object016b9108 /* derived name */
{
};

class Item016a8110b : public Object016b9108 /* derived name */
{
};

class Item016a8110c : public Object016b9108 /* derived name */
{
};

class Item016a8110d : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a8110
 * (config/vtables.derived.base.txt, stored by FUN_002c0ad0 FUN_002c1720), 0x3d0 bytes
 * (`mov edi, 0x3d0` before operator new in its creator FUN_002c0970),
 * derived from Object016c7cb8 (its destructor ends in a jump to that class's,
 * FUN_00ab92c0). Its constructor FUN_002c0ad0 is not written; its fields are
 * traced where the destructor (leaf_002c1720.cpp, the class's key function,
 * so that unit emits the vtable) tears them down: arrays of values with no
 * destructor (their elements not traced) and arrays of counted references,
 * two references, three names and the object at +0x180. */
class Object016a8110 : public Object016c7cb8 /* derived name */
{
  public:
    Object016a8110(const Name &name); /* FUN_002c0ad0 */
    virtual ~Object016a8110();

    /* slots 6 to 9 in place of the base's, slot 10 its own: not traced */
    virtual void slot6(void *argument);                       /* derived name; FUN_002c5b40 */
    virtual void slot7(void *argument, Object016b9108 *item); /* derived name; FUN_002d4390 */
    virtual void slot8(Object003319f0 *object, void *argument,
                       Object016a7ea8 *volume); /* derived name; FUN_002c4300 */
    virtual void slot9(Object003319f0 *object, void *argument,
                       Object016a7ea8 *volume);                  /* derived name; FUN_002c4710 */
    virtual void slot10(Object003319f0 *object, void *argument); /* derived name; FUN_002c5880 */

    /* +0x60: set, slot 8's volumes are marked 0x200 (FUN_002c5880) */
    int unknown60;

  private:
    /* called first by the destructor with the object (0x2c173b); not
     * traced */
    void FUN_002c1f50(); /* derived name */

    Name name64; /* +0x64 */
    Name name68; /* +0x68 */
    Name name6c; /* +0x6c */
    u8 unknown70[0x68];
    Array01343a80<Ref00503fb0<Object016b9108>> referencesd8; /* +0xd8 */
    Array01343a80<u32> valuesf0;                             /* +0xf0 */
    Ref00503fb0<Object016b9108> held108;                     /* +0x108 */
    Ref00503fb0<Object016b9108> held110;                     /* +0x110 */
    u8 unknown118[0x28];
    Array01343a80<Ref00503fb0<Object016b9108>> references140; /* +0x140 */
    u8 unknown158[0x8];
    Array01343a80<Ref00503fb0<Item016a8110a>> references160; /* +0x160 */
    u8 unknown178[0x8];
    Object0134a810 object180; /* +0x180 */
    u8 unknown210[0x40];
    Array01343a80<Ref00503fb0<Item016a8110b>> references250;  /* +0x250 */
    Array01343a80<Ref00503fb0<Item016a8110c>> references268;  /* +0x268 */
    Array01343a80<Ref00503fb0<Item016a8110d>> references280;  /* +0x280 */
    Array01343a80<Ref00503fb0<Object016b9108>> references298; /* +0x298 */
    Array01343a80<Ref00503fb0<Object016b9108>> references2b0; /* +0x2b0 */
    Array01343a80<Ref00503fb0<Object016b9108>> references2c8; /* +0x2c8 */
    Array01343a80<Ref00503fb0<Object016b9108>> references2e0; /* +0x2e0 */
    Array01343a80<u32> values2f8;                             /* +0x2f8 */
    Array01343a80<u32> values310;                             /* +0x310 */
    Array01343a80<Ref00503fb0<Object016b9108>> references328; /* +0x328 */
    Array01343a80<Ref00503fb0<Object016b9108>> references340; /* +0x340 */
    Array01343a80<Ref00503fb0<Object016b9108>> references358; /* +0x358 */
    Array01343a80<Ref00503fb0<Object016b9108>> references370; /* +0x370 */
    Array01343a80<u32> values388;                             /* +0x388 */
    Array01343a80<u32> values3a0;                             /* +0x3a0 */
    Array01343a80<u32> values3b8;                             /* +0x3b8 */
};

#endif
