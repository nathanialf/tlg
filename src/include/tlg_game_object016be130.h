/* src/include/tlg_game_object016be130.h: the class whose vtable is at 0x16be130
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE130_H
#define TLG_GAME_OBJECT016BE130_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: the component at +0x320 of Object016be130: over
 * Object01343880 (the scene node that holds it at +0x28), flags at +0x38 */
class Child00e87a90 : public Object01343880 /* derived name */
{
  public:
    u8 unknown34[0x4];
    u8 flags38; /* +0x38 */
};

/* derived name: the counted object at +0x318 that FUN_00e87db0 stops (not
 * traced) */
class Target00e87db0 : public Object016b9108 /* derived name */
{
};

void FUN_00e87db0(Target00e87db0 *target); /* derived name */
void FUN_00d24260(Child00e87a90 *child);   /* derived name */

/* derived names: the class whose vtable is at 0x16be130
 * (config/vtables.derived.base.txt, stored by FUN_00e871f0 and
 * FUN_00e875b0), 0x330 bytes (the factory FUN_00e82d20 allocates 0x330),
 * derived from Object016b85e0 (its constructor FUN_00e871f0 runs 0xc55320's
 * first; the destructor ends in a tail call of 0xc55550). Its constructor
 * is not written. Its complete destructor FUN_00e875b0 stops the object
 * (stop(1), FUN_00e87a90, inlined: the two are
 * defined in one file), then the members'
 * destructors run last first: the seven references at +0x2f0 to +0x320,
 * the block at +0x2d8, the arrays at +0x2c0 and +0x2a8 (the shared
 * 0x134f620). FUN_00e87b90, slot 1, is the deleting one. The destructor is
 * the class's key function, so its file (leaf_00e87a90.cpp, with stop) emits the
 * vtable. */
class Object016be130 : public Object016b85e0 /* derived name */
{
  public:
    Object016be130(const Name &name); /* FUN_00e871f0 */
    virtual ~Object016be130();

    /* FUN_00e87a90: while bit 1 of the state is set: immediately, the state
     * becomes 1, the target is stopped, the component emptied, flagged and
     * taken out of its node; else bits 2 and 3 of the state are replaced by
     * bit 2 */
    void stop(int immediately); /* derived name */

  private:
    u8 unknown238[0x70];
    Array05943280<Ref00503fb0<Object016b9108>> objects2a8; /* +0x2a8 */
    Array05943280<Ref00503fb0<Object016b9108>> objects2c0; /* +0x2c0 */
    OwnedBlock05943280 block2d8;                           /* +0x2d8 */
    u8 unknown2e0[0x10];
    AtomicRef0045c470<Object016b9108> reference2f0; /* +0x2f0 */
    AtomicRef0045c470<Object016b9108> reference2f8; /* +0x2f8 */
    AtomicRef0045c470<Object016b9108> reference300; /* +0x300 */
    AtomicRef0045c470<Object016b9108> reference308; /* +0x308 */
    AtomicRef0045c470<Object016b9108> reference310; /* +0x310 */
    AtomicRef0045c470<Target00e87db0> target318;    /* +0x318 */
    AtomicRef0045c470<Child00e87a90> child320;      /* +0x320 */
    u8 unknown328[0x4];
    u32 state32c; /* +0x32c */
};

#endif
