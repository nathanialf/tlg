/* src/include/tlg_game_object016a7978.h: the class whose vtable is at 0x16a7978
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7978_H
#define TLG_GAME_OBJECT016A7978_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: one 0xe0-byte entry of the array at +0x558 of the object:
 * a name at +0x0, a reference another thread may replace at +0x8 (a node
 * FUN_00c57220 takes) and a counted reference at +0xb8. Its destructor is a
 * function of its own (0x1347ab0, leaf_00231020.cpp): the reference at
 * +0xb8 released, then the one at +0x8, then the name. The rest is not
 * traced. */
struct Entry00231020 {                      /* derived name */
    Name name;                              /* +0x0 */
    AtomicRef0045c470<Object016b85e0> node; /* +0x8 */
    u8 unknown10[0xa8];
    Ref00503fb0<Object016b9108> unknownb8; /* +0xb8 */
    u8 unknownc0[0x20];
};

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016a7978 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a7978
 * (config/vtables.derived.base.txt, stored by FUN_0022f260 FUN_0022fd60), 0x670 bytes
 * (`mov edi, 0x670` before operator new in its creator FUN_00228d90),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor; its destructor FUN_0022fd60 ends in the root's body).
 * Its constructor FUN_0022f260 is not written; the fields are typed from
 * the destructor and from FUN_00231020, which reads the entries. */
class Object016a7978 : public Object016b9108 /* derived name */
{
  public:
    Object016a7978(const Name &name); /* FUN_0022f260 */
    virtual ~Object016a7978();        /* FUN_0022fd60 */

    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
    u8 unknown30[0xa8];
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
    u8 unknowne0[0x10];
    Ref00503fb0<Object016b9108> heldf0; /* +0xf0 */
    u8 unknownf8[0x8];
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    Ref00503fb0<Object016b9108> held108; /* +0x108 */
    u8 unknown110[0x420];
    Ref00503fb0<Object016b9108> held530; /* +0x530 */
    Ref00503fb0<Object016b9108> held538; /* +0x538 */
    Ref00503fb0<Object016b9108> held540; /* +0x540 */
    u8 unknown548[0x10];
    Array05943280<Entry00231020> entries; /* +0x558 */
    u8 unknown570[0x8];
    Ref00503fb0<Object016b9108> held578; /* +0x578 */
    Ref00503fb0<Object016b9108> held580; /* +0x580 */
    Ref00503fb0<Object016b9108> held588; /* +0x588 */
    u8 unknown590[0x10];
    Object0134f620 refs5a0;              /* +0x5a0 */
    Object0134f620 refs5b8;              /* +0x5b8 */
    Ref00503fb0<Object016b9108> held5d0; /* +0x5d0 */
    Ref00503fb0<Object016b9108> held5d8; /* +0x5d8 */
    u8 unknown5e0[0x80];
    PoolRef01343090<Pool016a7978> pool660; /* +0x660 */
    u8 unknown668[0x8];
};

#endif
