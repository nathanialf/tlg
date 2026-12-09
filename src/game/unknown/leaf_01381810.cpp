/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: slot 8 of the vtable at 0x16cd1b8 (its pointer at 0x16cd200) and,
 * through the thunk 0x1380570 (this - 0x10, the body inlined into it), slot 0 of
 * the base at +0x10 (its pointer at 0x16cd228): when the object at +0x18 is set and
 * its slot 7 returns nonzero, calls the class's slot 5 (FUN_01380880) and returns that
 * value; else 0, as FUN_0137ba00 does in the class at 0x16cc478. The
 * constructor is not traced.
 *
 * Slot 6 (FUN_01380900, its pointer at 0x16cd1f0) is also slot 0 of the
 * base at +0x28 (its pointer at 0x16cd250, the thunk 0x13805c0, this - 0x28,
 * the body inlined): copies the object's colour, its four ints and three
 * more vectors into the constant record at +0x5b0 of the record at +0x10 of
 * its argument, marks the record changed and returns 1. */
struct Values01380900 { /* derived name */
    int values[4];
};

struct Constants01380900 { /* derived name */
    u8 unknown0[0x10];
    Float4 color;          /* +0x10 */
    Values01380900 values; /* +0x20 */
    Float4A vector30;      /* +0x30 */
    Float4A vector40;      /* +0x40 */
    u8 unknown50[0x10];
    Float4 vector60; /* +0x60 */
    u8 unknown70[0x190];
    int changed; /* +0x200 */
};

struct Holder01380900 { /* derived name */
    u8 unknown0[0x5b0];
    Constants01380900 *constants; /* +0x5b0 */
};

struct Argument01380900 { /* derived name */
    u8 unknown0[0x10];
    Holder01380900 *holder; /* +0x10 */
};

class Base01381810_0 /* derived name */
{
  public:
    virtual ~Base01381810_0();
    virtual void slot2();                                 /* derived name; not traced */
    virtual void slot3();                                 /* derived name; not traced */
    virtual void slot4();                                 /* derived name; not traced */
    virtual void slot5();                                 /* derived name */
    virtual int FUN_01380900(Argument01380900 *argument); /* derived name */
    virtual void slot7();                                 /* derived name; not traced */

    u8 unknown8[8];
};

class Member01381810_18 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual int slot7();  /* derived name */
};

class Base01381810_10 /* derived name */
{
  public:
    virtual int FUN_01380570() = 0; /* derived name, after its thunk */

    Member01381810_18 *member8; /* +0x8 */
    u8 unknown10[8];
};

class Base01381810_28 /* derived name */
{
  public:
    virtual int FUN_01380900(Argument01380900 *argument) = 0; /* derived name */
};

class Object01381810 /* derived name */
    : public Base01381810_0,
      public Base01381810_10,
      public Base01381810_28
{
  public:
    virtual ~Object01381810();

    int FUN_01380570();
    int FUN_01380900(Argument01380900 *argument);

  private:
    u8 unknown30[0x20];
    Float4A vector50; /* +0x50 */
    Float4A vector60; /* +0x60 */
    int value70;      /* +0x70 */
    Float4 color;     /* +0x74 */
    Float4 vector84;  /* +0x84 */
    int value94;      /* +0x94 */
    int value98;      /* +0x98 */
    int value9c;      /* +0x9c */
};

int Object01381810::FUN_01380570()
{
    int result = 0;
    if (member8) {
        int value = member8->slot7();
        if (value) {
            slot5();
            result = value;
        }
    }
    return result;
}

// NONMATCHING: 16/23 single-unit (105 bytes against 115): the base stores the colour at +0x10 with an
// aligned move after the unaligned load (the copy here is one memcpy of alignment 4), and after the vectors
// copies +0x10 onto itself (`vmovaps xmm0, [rax+0x10]; vmovaps [rax+0x10], xmm0`); the thunk 0x13805c0 waits
// on this body. A lane-by-lane Float4A from Float4Data gave four integer moves (round 1296S)
// Round 1664E, read, no compile: the copy of +0x10 onto itself is the LAST vector move, an aligned load
// straight after the other stores and its store with nothing between. A store of a load from the same
// address is dropped by InstCombine (visitStoreInst) and by dead store elimination only when the stored
// value IS the load; one that reaches the store through a cast (the record's vector read as one type and
// written as another, e.g. through an inline function of a second vector class) survives both. So the
// source ends with the record's colour passed through something that returns it unchanged in this build.
int Object01381810::FUN_01380900(Argument01380900 *argument)
{
    Constants01380900 *constants = argument->holder->constants;
    constants->color = color;
    const Values01380900 values = {{value94, value98, value70, value9c}};
    constants->values = values;
    constants->vector30 = vector50;
    constants->vector40 = vector60;
    constants->vector60 = vector84;
    constants->changed = 1;
    return 1;
}
