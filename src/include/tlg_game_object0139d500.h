/* src/include/tlg_game_object0139d500.h: the class whose vtable is at
 * 0x16d0158 and the two classes over it (game region; docs/TARGETS.md).
 * Every name here is derived. The destructors are in leaf_0139d500.cpp. */
#ifndef TLG_GAME_OBJECT0139D500_H
#define TLG_GAME_OBJECT0139D500_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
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
    Object0139d500() : unknown10(0), unknown18(0), unknown1c(0) {}

    virtual ~Object0139d500();

    /* +0xc: the subtitle's name, assigned after the object is made
     * (0xb73be0, 0xb73830). derived name */
    Name name;
    /* +0x10: what FUN_00e96620 hands back for the name (`mov [r13+0x10],
     * rax` at 0xb73de5, `mov [rcx+0x10], rax` at 0xb73883); its type is not
     * traced */
    void *unknown10;

    u32 unknown18; /* +0x18: cleared with the rest by FUN_0139d240 */
    /* +0x1c: set when the request's answer is for the subtitle's own name
     * (FUN_00b74790, `mov byte [rbx+0x1c], 1` at 0xb748a2) */
    u8 unknown1c;
};

/* derived name: the subtitles waiting, an array with its lock built by
 * FUN_00b74520 (func_00b74520.cpp: 0x18 bytes, the lock's word at
 * 0x58354d4), filled by FUN_00b746b0 and emptied by FUN_00b728c0 */
extern Array01343a80<Ref00503fb0<Object0139d500>> D_58354c0;

/* appends a reference to the subtitles waiting at 0x58354c0
 * (leaf_00b746b0.cpp): FUN_00b73b40 hands it a new Object016d0130 and
 * FUN_00b73700 the Object016d0108 at +0xa0 of the subtitles, so the
 * elements are of the base class */
void FUN_00b746b0(const Ref00503fb0<Object0139d500> &value); /* derived name */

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

  public:
    /* +0x20: the object the request answered with, when it is a subtitle
     * (FUN_00b74cf0's exchange at 0xb74fa6) */
    Ref00503fb0<Object016b9108> unknown20;
};

/* made by FUN_00b72c10: the two bytes after the base's fields cleared after
 * the vtable is stored (0xb72d30, 0xb72d34) */
class Object016d0108 : public Object0139d500 /* derived name */
{
  public:
    Object016d0108() : unknown1d(0), requested(0) {}

    ~Object016d0108();

    /* put back to empty: the two bytes at +0x1d and +0x1e cleared (one
     * 16-bit store), the reference at +0x20 emptied, the name released, then
     * the base's fields cleared (leaf_0139d240.cpp) */
    void FUN_0139d240(); /* derived name */

    u8 unknown1d; /* +0x1d */
    /* +0x1e: set when the subtitle is requested (FUN_00b73700) */
    u8 requested;

    /* +0x20: the object the request answered with, when it is a node
     * (FUN_00b74790's exchange at 0xb74c26) */
    Ref00503fb0<Object016b9108> unknown20;
};

#endif
