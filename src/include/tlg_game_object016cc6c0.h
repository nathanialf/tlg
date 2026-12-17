/* The class whose vtable is at 0x16cc6c0 (config/vtables.derived.base.txt's
 * Object016cc6c0; stored by FUN_009232e0, FUN_009240a0, FUN_0096e710 and
 * more) and its derived class at 0x16cc938 (all names derived). */
#ifndef TLG_GAME_OBJECT016CC6C0_H
#define TLG_GAME_OBJECT016CC6C0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_multibase.h"
#include "tlg_game_holder009530f0.h"

/* The primary base, the class whose vtable is at 0x16cccc0
 * (config/vtables.derived.base.txt; its slots 0 to 2 the empty complete
 * destructor 0x1af750, the deleting one, 0x69a0): 0x10 bytes (the base
 * after it at +0x10), an int at +0x8 the creators clear (FUN_009240a0: `mov
 * dword [r14+8], 0` after this vptr); an empty destructor (0x137be20 stores
 * no vptr of its own at +0x0 after its members'). */
class Object016cccc0 /* derived name */
{
  public:
    Object016cccc0() : unknown8(0) {}

    virtual ~Object016cccc0() {}

    virtual void slot2(); /* derived name; 0x69a0, not traced */

    int unknown8; /* +0x8 */
    u8 padding0c[0x4];
};

/* derived names: what a creator hands the new object beside its owner
 * (FUN_009240a0's second argument): a counted object for +0x20, read when
 * that member is made (after the bases' vptrs: `mov rax, [r15]` at
 * 0x924108), and an object for a derived class */
struct Request016cc6c0 {    /* derived name */
    Counted00c14bc0 *held;  /* +0x0 */
    Object016b9108 *target; /* +0x8 */
};

/* 0x28 bytes: the base at +0x10 is Object016cc450 (its vptr 0x16cc460
 * stored, then its reference at +0x18 released), after the class's own
 * counted reference at +0x20. Its destructor is 0x137be20 (its row named for
 * it, D15); slot 0 of the vtable (0x137bf60) runs it as a tail call. */
class Object016cc6c0 /* derived name */
    : public Object016cccc0,
      public Object016cc450
{
  public:
    /* the creators' order (FUN_009240a0): the bases, then the reference
     * at +0x20 */
    Object016cc6c0(Object016b9108 *owner, const Request016cc6c0 &request)
        : Object016cc450(owner), unknown20(request.held)
    {
    }

    virtual ~Object016cc6c0();

  protected:
    /* +0x20: held as the counted base, each derived class reading it as
     * its own class: the table FUN_00953730 and 0x9531c0 search for this
     * object's entry (leaf_00953730.cpp's Sessions00953730); Object016cf260's
     * description, a stride at +0xc, a selector at +0x10 and 0x40-byte
     * entries at +0x20 (slot 9, FUN_01395e80; slot 11, FUN_01396630, and
     * FUN_00b3d320 read the same, tlg_game_object016cf9f8.h's Records016cf9f8), where
     * the root class keeps its Names */
    Ref00503fb0<Counted00c14bc0> unknown20; /* +0x20 */
};

/* The base at +0x28 of the class at 0x16cc938: two slots, not traced. */
class Base016cc938_28 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
    virtual void slot1() = 0; /* derived name; not traced */
};

/* The class whose vtable is at 0x16cc938 (config/vtables.derived.base.txt):
 * its destructor (0x137c190, slot 0) stores the three vptrs and releases the
 * counted reference at +0x38 before the base's; slot 3 is pure. */
class Object016cc938 /* derived name */
    : public Object016cc6c0,
      public Base016cc938_28
{
  public:
    Object016cc938(Object016b9108 *owner, const Request016cc6c0 &request)
        : Object016cc6c0(owner, request)
    {
    }

    virtual ~Object016cc938();
    virtual void slot3() = 0; /* derived name; not traced */

  protected:
    u8 unknown30[0x8];
    /* +0x38: set by compare-and-swap by the creator FUN_009240a0 (after
     * the vptrs of the class it makes), cleared and released by the
     * destructor */
    AtomicRef0045c470<Object016b9108> unknown38;
};

/* The bases at +0x28 and +0x30 of the class at 0x16cd290: one slot each,
 * not traced. */
class Base016cd290_28 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cd290_30 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

/* The base at +0x38: two slots (0x1380640, the shared empty body 0x1af750),
 * not traced. */
class Base016cd290_38 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1380640, not traced */
    virtual void slot1(); /* derived name; 0x1af750, not traced */
};

/* The class whose vtable is at 0x16cd290 (config/vtables.derived.base.txt;
 * stored by FUN_0096e710): its destructor (0x1380670, slot 0) stores the
 * five vptrs (+0x28 and +0x30 in one store) and releases the counted
 * reference at +0xe0 before the base's; slots 3 to 5 its own (0x1380850,
 * the shared empty body 0x1af750, pure). */
class Object016cd290 /* derived name */
    : public Object016cc6c0,
      public Base016cd290_28,
      public Base016cd290_30,
      public Base016cd290_38
{
  public:
    virtual ~Object016cd290();
    virtual void slot3();     /* derived name; 0x1380850, not traced */
    virtual void slot4();     /* derived name; 0x1af750, not traced */
    virtual void slot5() = 0; /* derived name; not traced */

  private:
    u8 unknown40[0xe0 - 0x40];
    Ref00503fb0<Object016b9108> unknowne0; /* +0xe0 */
};

/* derived names: a base of classes over Object016cc6c0, at +0x28 of them (the
 * destructors 0x13974c0, 0x1397570, 0xb40050 and 0xb42e30 store its vptr
 * there and release its counted reference at +0x30): two pure functions and
 * a counted reference at +0x8, released by its destructor, which is not
 * virtual (the vtable has only the two slots). Its vtable is the one at
 * 0x16d7b30: the link merged it with Object016d7b30's (tlg_game_fade013d2490.h),
 * an identical constant of two pure slots (config/vtables.derived.base.txt,
 * its `merges` row). */
class RefHolder013974c0 /* derived name */
{
  public:
    /* the first function takes a pointer: Object016cf260's overrider keeps
     * it at +0x60 before it goes on to Object016c7ae8's (FUN_01395de0: `mov
     * [rdi+0x60], rsi; jmp 0x9531c0`); named after Object016c7ae8's body */
    virtual int FUN_009531c0(Target01395de0 *value) = 0; /* derived name */
    virtual void slot1() = 0;                            /* derived name; not traced */

  protected:
    ~RefHolder013974c0() {}

    /* +0x8: the session FUN_009531c0 opens in the pool (set by
     * compare-and-swap there, `cmp r14, rbx` with the new one first at
     * 0x953666), emptied in FUN_00953730: Object016cf260's slot 9 reads
     * its block, the items (FUN_01395e80), its slot 11 the back half, the
     * poses (FUN_01396630) */
    Ref00503fb0<Object0137cf20> held;
};

/* derived names: the class whose vtable is at 0x16c7ae8
 * (config/vtables.derived.base.txt; stored by FUN_01398280), over
 * Object016cc6c0 with RefHolder013974c0 at +0x28: slot 2 Object016cc6c0's
 * (0x69a0), slots 3 and 4 pure, slots 5 and 6 (0x9531c0, 0x953730) its
 * overriders of RefHolder013974c0's two functions (the second vtable at
 * 0x16c7b58 holds the thunks 0x953720 and 0x953820 to them). No members of
 * its own to destroy: its destructor stores no vptr of its own
 * (leaf_013974c0.cpp, the key function). */
class Object016c7ae8 /* derived name */
    : public Object016cc6c0,
      public RefHolder013974c0
{
  public:
    virtual ~Object016c7ae8();
    /* the session's kind: 2 or more for a block of two halves (0x9532a3) */
    virtual unsigned slot3() = 0; /* derived name */
    /* the size of a session's block, in units of the pool's +0xc */
    virtual unsigned slot4() = 0; /* derived name */
    /* this object's session in the pool at +0x20 opened (a new one where
     * the pool has none for it), kept at +0x30; whether there is one */
    virtual int FUN_009531c0(Target01395de0 *value); /* derived name */
    virtual void slot1();                            /* derived name; 0x953730, not traced */
};

#endif
