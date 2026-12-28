/* src/include/tlg_game_object016ab238.h: the class whose vtable is at 0x16ab238
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB238_H
#define TLG_GAME_OBJECT016AB238_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016c8000.h"

/* derived names: the member at +0x46a0 of Object016ab238, 0x710 bytes, made
 * by FUN_01354fe0 and torn down by its destructor 0x1356520 (its row named
 * for it, D15), which empties tables of 32 buckets (tlg_game_entry01388db0.h).
 * The reference at +0x408 is emptied by compare-and-swap in its owner's
 * destructor body before this destructor drops it the plain way. The locked
 * array of counted references at +0x368 (the destructor's `lea rdi,
 * [r15+0x368]; call 0x134f620` at 0x1356ac2; the constructor's zero store of
 * its own to the lock at +0x37c after the owner's index, 0x13556eb) holds
 * the markers its owner's slot 15 compares with its own (FUN_0052bd30); the
 * rest is not traced. */
class Member01354fe0 /* derived name */
{
  public:
    ~Member01354fe0();
    void FUN_01356e90(); /* 3,563 bytes, not written: called by FUN_005267a0 and FUN_01357c80 */
    /* leaf_01357c80.cpp: that, then the three arrays of names emptied, their blocks kept */
    void FUN_01357c80();

    u8 unknown0[0x368];
    Array01343a80<Ref00503fb0<Object016b9108>> markers368; /* +0x368 */
    u8 unknown380[0x408 - 0x380];
    AtomicRef0045c470<Object016b9108> reference408; /* +0x408 */
    Array05943280<Name> names410;                   /* +0x410 */
    Array05943280<Name> names428;                   /* +0x428 */
    Array05943280<Name> names440;                   /* +0x440 */
    u8 unknown458[0x710 - 0x458];
};

/* derived names: an element of the array at +0x4de8 of Object016ab238, 16
 * bytes: two names (the one at +0x4 dropped first) and 8 bytes not traced */
struct Names00526520 { /* derived name */
    Name name0;        /* +0x0 */
    Name name4;        /* +0x4 */
    u8 unknown8[0x8];
};

/* derived names: the class whose vtable is at 0x16ab238
 * (config/vtables.derived.base.txt, stored by FUN_00525530 FUN_00526520), 0x4e40 bytes
 * (`mov edi, 0x4e40` before operator new in its creator FUN_00522f20),
 * derived from Object016c8000 (its constructor first calls FUN_00be6da0, its
 * destructor tail-calls 0xbe79b0). Its constructor FUN_00525530 is not
 * written: it zeroes the 0xc00 bytes at +0x3aa0 and makes the members below.
 * Its complete destructor FUN_00526520 calls FUN_005267a0, empties the
 * reference at +0x4aa8 (the member's +0x408) by compare-and-swap, then runs
 * the members' destructors, last first; FUN_00526780, slot 1, is the
 * deleting one. The destructor is the class's key function, so its file
 * (leaf_00526520.cpp) emits the vtable. */
class Object016ab238 : public Object016c8000 /* derived name */
{
  public:
    Object016ab238(const Name &name); /* FUN_00525530 */
    virtual ~Object016ab238();
    /* slot 15 (0x16ab2c0), FUN_0052bd30 */
    virtual void slot15(); /* derived name */

    friend void FUN_005267a0(Object016ab238 *object);

  private:
    u8 unknown3aa0[0xc00];
    Member01354fe0 member46a0; /* +0x46a0 */
    /* +0x4db0: the transforms FUN_00be8770 makes (0x528090), and whether FUN_005267a0 gives their
     * block back (0x528089) */
    Transforms00beee10 *transforms4db0; /* derived name */
    int unknown4db8;                    /* +0x4db8 */
    u8 unknown4dbc[0x4];
    /* +0x4dc0: the markers last posted, with their lock at +0x4dd4 (taken
     * by slot 15 around the copy from the member's at 0x52c38f) */
    Array01343a80<Ref00503fb0<Object016b9108>> references4dc0;
    Ref00503fb0<Object016b9108> reference4dd8; /* +0x4dd8 */
    u32 unknown4de0;
    Array05943280<Names00526520> names4de8; /* +0x4de8 */
    int isSoundMarkerOff;                   /* +0x4e00: "isSoundMarkerOff" (record kind 0) */
    u8 unknown4e04[0x3c];
};

/* called first by Object016ab238's destructor (leaf_005267a0.cpp) */
void FUN_005267a0(Object016ab238 *object);

#endif
