/* src/include/tlg_game_object016a8430.h: the class whose vtable is at 0x16a8430
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8430_H
#define TLG_GAME_OBJECT016A8430_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

class Object016b85e0; /* tlg_game_object016b85e0.h: the scene node */
class Target002359b0; /* tlg_game_target002359b0.h */

/* derived names: what FUN_00516350 stops (its slot 6 called), two of them
 * held by the object at +0x6d0 */
class Object016ab1d8; /* derived name: tlg_game_object016ab1d8.h */

struct Holder00301740 { /* derived name */
    u8 unknown0[0x638];
    Object016ab1d8 *unknown638; /* +0x638 */
    Object016ab1d8 *unknown640; /* +0x640 */
};

/* derived names: the class whose vtable is at 0x16a8430
 * (config/vtables.derived.base.txt, stored by FUN_002f9860 and
 * FUN_002fed80), derived from Object016b9108; slot 19 (FUN_00301db0) is FUN_003fcfb0 of the class at 0x16a96d0, byte for byte.
 * Slots 5 to 18 are not traced.
 * The creator FUN_002ef8b0 allocates 0x1a90 bytes (`mov edi, 0x1a90` before operator new). */
extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

class Object016a8430 : public Object016b9108 /* derived name */
{
  public:
    /* the object when it is of this class (its type D_57cc6c8 or one
     * derived from it), else null */
    static Object016a8430 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_57cc6c8) ? static_cast<Object016a8430 *>(object) : 0;
    }

    Object016a8430(const Name &name); /* FUN_002f9860, its row named after it (D15) */
    /* FUN_002fed80, the complete destructor (leaf_002fed80.cpp): it ends
     * `jmp 0xa8c1d0`, Object016b2930's destructor, so that class is this
     * one's base, not the root (the fields from +0x24 to +0x120 here are
     * its; not re-based yet). FUN_00301720, slot 1, is the deleting one */
    virtual ~Object016a8430();
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    /* slot 15, FUN_00301740: FUN_003013c0, the two parts of the holder at
     * +0x6d0 stopped (FUN_00516350), then the record +0x28 finds for the
     * key at 0x57cb848 (FUN_00c57870) handed to FUN_00c57220, its object at
     * +0x238 to FUN_002c1f50 first */
    virtual void slot15();             /* derived name */
    virtual void slot16();             /* derived name; not traced */
    virtual void slot17();             /* derived name; not traced */
    virtual void slot18();             /* derived name; not traced */
    virtual void beforeInterestTick(); /* derived name: slot 19 */

  private:
    u8 unknown24[4];
    Object016b85e0 *unknown28; /* +0x28: where slot 15 looks its record up */
    u8 unknown30[0x60];
    int state; /* +0x90: 1 skips the script call (derived name) */
    u8 unknown94[0x7c];
    Owner05943280 *heap; /* +0x110: the thread's heap while the slot runs (derived name) */
    u8 unknown118[0x8];

  public:
    /* the parts FUN_003013c0 stops (FUN_00516350 on each that is set), in
     * its order: +0x120, then +0x560 to +0x668 and the two arrays. From
     * +0x560 to +0x620 and from +0x648 to +0x668 each is a counted
     * reference: the destructor FUN_002fed80 releases them, the last first
     * (0x300358 to 0x3011e2: the pointer cleared, then the count dropped),
     * +0x578 and +0x580 among them, which FUN_003013c0 leaves alone */
    Object016ab1d8 *part120; /* +0x120 */
    u8 unknown128[0x438];
    Ref00503fb0<Object016ab1d8> part560; /* +0x560 */
    Ref00503fb0<Object016ab1d8> part568; /* +0x568 */
    Ref00503fb0<Object016ab1d8> part570; /* +0x570 */
    Ref00503fb0<Object016ab1d8> part578; /* +0x578 */
    Ref00503fb0<Object016ab1d8> part580; /* +0x580 */
    Ref00503fb0<Object016ab1d8> part588; /* +0x588 */
    Ref00503fb0<Object016ab1d8> part590; /* +0x590 */
    Ref00503fb0<Object016ab1d8> part598; /* +0x598 */
    Ref00503fb0<Object016ab1d8> part5a0; /* +0x5a0 */
    Ref00503fb0<Object016ab1d8> part5a8; /* +0x5a8 */
    Ref00503fb0<Object016ab1d8> part5b0; /* +0x5b0 */
    Ref00503fb0<Object016ab1d8> part5b8; /* +0x5b8 */
    Ref00503fb0<Object016ab1d8> part5c0; /* +0x5c0 */
    Ref00503fb0<Object016ab1d8> part5c8; /* +0x5c8 */
    Ref00503fb0<Object016ab1d8> part5d0; /* +0x5d0 */
    Ref00503fb0<Object016ab1d8> part5d8; /* +0x5d8 */
    Ref00503fb0<Object016ab1d8> part5e0; /* +0x5e0 */
    Ref00503fb0<Object016ab1d8> part5e8; /* +0x5e8 */
    Ref00503fb0<Object016ab1d8> part5f0; /* +0x5f0 */
    Ref00503fb0<Object016ab1d8> part5f8; /* +0x5f8 */
    Ref00503fb0<Object016ab1d8> part600; /* +0x600 */
    Ref00503fb0<Object016ab1d8> part608; /* +0x608 */
    Ref00503fb0<Object016ab1d8> part610; /* +0x610 */
    Ref00503fb0<Object016ab1d8> part618; /* +0x618 */
    Ref00503fb0<Object016ab1d8> part620; /* +0x620 */
    /* +0x628: the paths, counted references (tlg_game_condor0031e070.h's
     * view, whose FUN_0031db80 appends them through push's instance
     * 0x2a8510) in an array with its lock: the constructor stores the
     * owner's index at +0x638 and frees the lock at +0x63c (0x2f9954), the
     * destructor hands the array to the references' array destructor
     * 0x134f620 (0x3005da) after the reference at +0x620 is released */
    Array01343a80<Ref00503fb0<Object016ab1d8>> parts628;
    u8 unknown640[0x8];
    Ref00503fb0<Object016ab1d8> part648; /* +0x648 */
    Ref00503fb0<Object016ab1d8> part650; /* +0x650 */
    Ref00503fb0<Object016ab1d8> part658; /* +0x658 */
    Ref00503fb0<Object016ab1d8> part660; /* +0x660 */
    Ref00503fb0<Object016ab1d8> part668; /* +0x668 */
    /* +0x670: each handed to FUN_00c57220 and stopped, then released */
    Array05943280<Ref00503fb0<Object016ab1d8>> parts670;

  private:
    u8 unknown688[0x48];
    Holder00301740 *unknown6d0; /* +0x6d0 */
    u8 unknown6d8[0x88];

  public:
    /* +0x760: the object FUN_002359b0 sets, read through a counted
     * reference (raised and dropped around the read at 0x235a9f) */
    Ref00503fb0<Target002359b0> target() const /* derived name */
    {
        return held760;
    }

  private:
    Ref00503fb0<Target002359b0> held760; /* +0x760 */
    u8 unknown768[0x1328];
};

#endif
