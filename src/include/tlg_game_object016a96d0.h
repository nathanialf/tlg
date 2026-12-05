/* src/include/tlg_game_object016a96d0.h: the class whose vtable is at 0x16a96d0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A96D0_H
#define TLG_GAME_OBJECT016A96D0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names0134f760.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b2930.h"

/* derived names: an item of FUN_00402f30's list, its kind at +0x28 */
struct Item00402f30 {
    u8 unknown0[0x28];
    int kind; /* +0x28 */
};

/* derived names: what FUN_00402f30's argument holds at +0x10: a list of
 * items, the first one read (none when the count is zero) */
struct List00402f30 {
    Item00402f30 *first() const
    {
        return count ? items[0] : 0;
    }

    u8 unknown0[0xa8];
    Item00402f30 **items; /* +0xa8 */
    int count;            /* +0xb0 */
};

/* derived names: the argument of slot 24 of 0x16a96d0, its list at +0x10 */
struct Source00402f30 {
    u8 unknown0[0x10];
    List00402f30 *list; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16a96d0
 * (config/vtables.derived.base.txt, stored by FUN_003fbc60 and
 * FUN_003fc620), derived from Object016b2930 (its constructor calls
 * FUN_00a8b610 first, its destructor ends `jmp 0xa8c1d0`); slot 19 (FUN_003fcfb0) is FUN_00301db0 of the class at 0x16a8430, byte for byte.
 * Slots 5 to 18 are not traced.
 * The creator FUN_003f70d0 allocates 0x650 bytes (`mov edi, 0x650` before operator new).
 * Its own fields begin at +0x530, typed from the destructor (FUN_003fc620)
 * and the constructor's stores (the arrays' allocator index at +0x10 and the
 * zero at +0x14). */
class Object016a96d0 : public Object016b2930 /* derived name */
{
  public:
    Object016a96d0(const Name &name); /* FUN_003fbc60, its row named after it (D15) */
    virtual ~Object016a96d0();        /* FUN_003fc620 */
    /* slots 5 and 6 are Object01343880's (0x58a0, 0x1343880); 7 to 9 are
     * this class's (0x3fcc40, 0x3fcc50, 0x3fcc60), each declared under the
     * name of the slot it overrides */
    virtual void FUN_001af750(); /* slot 7; not traced */
    virtual void slot8();        /* not traced */
    virtual void reset();        /* slot 9; not traced */
    virtual void slot10();       /* derived name; not traced */
    virtual void slot11();       /* derived name; not traced */
    virtual void slot12();       /* derived name; not traced */
    /* slot 13, FUN_00403530: the script function "Ai2.CallPhysicsBgTick"
     * with the pointer at +0x28, the object and the step */
    virtual void callPhysicsBgTick(float step); /* derived name */
    virtual void slot14();                      /* derived name; not traced */
    virtual void slot15();                      /* derived name; not traced */
    virtual void slot16();                      /* derived name; not traced */
    virtual void slot17();                      /* derived name; not traced */
    virtual void slot18();                      /* derived name; not traced */
    virtual void beforeInterestTick();          /* derived name: slot 19 */
    /* slot 20, FUN_00402080: the base class's slot 20 (FUN_00a8e280) run
     * with the object's heap as the thread's */
    virtual void slot20(float step);  /* derived name */
    virtual void slot21(float value); /* derived name: FUN_00402f20 */
    virtual void slot22();            /* derived name; not traced */
    virtual void slot23();            /* derived name; not traced */
    /* slot 24, FUN_00402f30: the three flags at +0x1b0 to +0x1b8 set from
     * the first item of what the argument holds, then slot 28 */
    virtual void slot24(Source00402f30 *source); /* derived name */
    virtual void slot25();                       /* derived name; not traced */
    virtual void slot26();                       /* derived name; not traced */
    virtual void slot27();                       /* derived name; not traced */
    virtual void slot28();                       /* derived name; an empty body (0x1af750) here */

  private:
    Array01343a80<Name> names530; /* +0x530 */
    u8 unknown548[0x14];
    Name name55c; /* +0x55c */
    u8 unknown560[0x10];
    /* +0x570 to +0x5a0: references the constructor sets by compare-and-swap
     * (`lock cmpxchg [r15], rcx` at 0x3fbdf6), six of them made, the one at
     * +0x598 taken from the world */
    AtomicRef0045c470<Object016b9108> instruction570; /* +0x570: "PlayerAI_instruction" */
    AtomicRef0045c470<Object016b9108> held578;        /* +0x578 */
    AtomicRef0045c470<Object016b9108> held580;        /* +0x580 */
    AtomicRef0045c470<Object016b9108> held588;        /* +0x588 */
    AtomicRef0045c470<Object016b9108> held590;        /* +0x590 */
    AtomicRef0045c470<Object016b9108> held598;        /* +0x598 */
    AtomicRef0045c470<Object016b9108> held5a0;        /* +0x5a0 */
    Names0134f760 names5a8;                           /* +0x5a8 */
    Name name620;                                     /* +0x620 */
    Name name624;                                     /* +0x624 */
    Array01343a80<Name> names628;                     /* +0x628 */
    u8 unknown640[0x8];
    Name name648; /* +0x648 */
};

#endif
