/* src/include/tlg_game_object0139d500.h: the class whose vtable is at
 * 0x16d0158 and the two classes over it (game region; docs/TARGETS.md).
 * Every name here is derived. The destructors are in leaf_0139d500.cpp. */
#ifndef TLG_GAME_OBJECT0139D500_H
#define TLG_GAME_OBJECT0139D500_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a counted object (its vtable keeps the counted base's
 * release, 0x69a0, in slot 2; FUN_00b72c10 gives one to a counted
 * reference, the count at +0x8): its complete destructor 0x139d500 stores
 * the vtable and destroys the Name at +0xc (the reference released, the
 * index cleared); the deleting one 0x139d550 is the compiler's (the cleared
 * index is a dead store before operator delete there). The destructor is
 * the class's key function, so leaf_0139d500.cpp emits the vtable. The
 * constructor zeroes the fields to +0x1c, whose stores the count's and the
 * name's join in one fill of +0x8 to +0x1d (0xb72d20: a 16-byte store and an
 * 8-byte one over its tail); the derived classes' first members follow in
 * its tail (the bytes at +0x1d and +0x1e, 0xb72d30). The fields' widths and
 * meaning are not traced. */
class Object0139d500 : public Counted00c14bc0 /* derived name */
{
  public:
    Object0139d500() : unknown10(0), unknown14(0), unknown18(0), unknown1c(0) {}

    virtual ~Object0139d500();

  private:
    Name unknownc; /* +0xc */
    u32 unknown10; /* +0x10 */
    u32 unknown14; /* +0x14 */
    u32 unknown18; /* +0x18 */
    u8 unknown1c;  /* +0x1c */
};

/* derived names: the two classes over Object0139d500 whose vtables are at
 * 0x16d0130 and 0x16d0108 (config/vtables.derived.base.txt; stored by their
 * constructors 0xb73b40 and 0xb72c10): each a counted reference at +0x20,
 * dropped by the destructor before the base's (0x139d340 and 0x139d5a0, the
 * deleting ones 0x139d420 and 0x139d680). The other members are not
 * traced. */
class Object016d0130 : public Object0139d500 /* derived name */
{
  public:
    ~Object016d0130();

  private:
    u8 unknown1d[0x3];
    Ref00503fb0<Object016b9108> unknown20; /* +0x20 */
};

/* made by FUN_00b72c10: the two bytes after the base's fields cleared after
 * the vtable is stored (0xb72d30, 0xb72d34) */
class Object016d0108 : public Object0139d500 /* derived name */
{
  public:
    Object016d0108() : unknown1d(0), unknown1e(0) {}

    ~Object016d0108();

  private:
    u8 unknown1d;                          /* +0x1d */
    u8 unknown1e;                          /* +0x1e */
    Ref00503fb0<Object016b9108> unknown20; /* +0x20 */
};

#endif
