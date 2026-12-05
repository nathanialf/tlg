/* src/include/tlg_game_object016cb648.h: the class whose vtable is at 0x16cb648
 * (game region; docs/TARGETS.md). Every name here is derived but the four
 * registered words'. */
#ifndef TLG_GAME_OBJECT016CB648_H
#define TLG_GAME_OBJECT016CB648_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object of 0x31f00 bytes the class below makes and
 * holds at +0x28: its constructor 0xd25a10 builds its members in place (a
 * call to 0xd24b20 for each of the blocks from +0x5d0, 0xa60 bytes apart),
 * and FUN_00d273a0 is handed it with 0x4000 after it is built (0x69c178);
 * nothing else of it is traced here */
class Object00d25a10 /* derived name */
{
  public:
    Object00d25a10(); /* 0xd25a10, its row named after it (D15) */

  private:
    u8 unknown0[0x31f00];
};

void FUN_00d273a0(Object00d25a10 *object, unsigned size); /* derived name */

/* derived name: the counted objects the array at +0x70 of the class below
 * refers to: its destructor is held in line by the class's destructor (the
 * walk at 0x13607d4), where the arrays of Object016b9108 beside it call
 * 0x134f620 */
class Item016cb648 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16cb648
 * (config/vtables.derived.base.txt, stored by FUN_0069bed0 FUN_01360730), 0x148 bytes
 * (`mov edi, 0x148` before operator new in its creator FUN_0069bd70),
 * derived from Object016b9108 (its constructor 0x69bed0 first calls 0xcb6310, that
 * class's constructor). The four words from +0x134 are named by the type's
 * registration (kind 1 each; its field records, FUN_002033c0, built before
 * the FUN_00cbb0e0 call that stores the record D_5814530); nothing else of
 * the class is registered. */
class Object016cb648 : public Object016b9108 /* derived name */
{
  public:
    Object016cb648(const Name &name); /* 0x69bed0, its row named after it (D15) */

    /* the destructor is written in the class: the complete one, FUN_01360700,
     * is a jump to the base-object one, FUN_01360730 (the arrays last to
     * first, the names, then the root's destructor in line), and the deleting
     * one, FUN_01360710, calls it. The class has no key function, so the
     * constructor's unit (leaf_0069bed0.cpp) emits the vtable with them. The
     * object at +0x28 is not deleted. */
    virtual ~Object016cb648() {}

  private:
    Object00d25a10 *object28; /* +0x28: made by the constructor's body */
    Name name30;              /* +0x30: "DelayTickTarget" from the constructor */
    Name name34;              /* +0x34: "Attachable" from the constructor */
    /* +0x38 and +0x130: two creation locks (tlg_game_creation.h): the
     * function at 0x1337210 takes the one at +0x38 (the wait at 0x1337245),
     * hands the object at +0x28 to the system at 0x5938c40, then gives back
     * the one at +0x130 and the one at +0x38 (`lock cmpxchg` 1 to 0 at
     * 0x133731e and 0x133732c) */
    Lock059458a4 lock38;
    Array01343a80<Ref00503fb0<Object016b9108>> references40;  /* +0x40 */
    Array01343a80<Ref00503fb0<Object016b9108>> references58;  /* +0x58 */
    Array01343a80<Ref00503fb0<Item016cb648>> items70;         /* +0x70 */
    Array01343a80<Ref00503fb0<Object016b9108>> references88;  /* +0x88 */
    Array01343a80<Ref00503fb0<Object016b9108>> referencesa0;  /* +0xa0 */
    Array01343a80<Ref00503fb0<Object016b9108>> referencesb8;  /* +0xb8 */
    Array01343a80<Ref00503fb0<Object016b9108>> referencesd0;  /* +0xd0 */
    Array01343a80<Ref00503fb0<Object016b9108>> referencese8;  /* +0xe8 */
    Array01343a80<Ref00503fb0<Object016b9108>> references100; /* +0x100 */
    /* +0x118: elements with nothing to destroy (the destructor frees the
     * block alone); their type not traced */
    Array01343a80<u32> values118;
    Lock059458a4 lock130;
    u32 debugFlags;                       /* +0x134: kind 1; 0 */
    u32 sleepMsecForPrepareTick;          /* +0x138: kind 1; 0 */
    u32 sleepMsecForAnimationPostPhysics; /* +0x13c: kind 1; 0 */
    u32 sleepMsecForProxyPostPhysics;     /* +0x140: kind 1; 0 */
};

#endif
