/* src/include/tlg_game_object016a7620.h: the message of three Names
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7620_H
#define TLG_GAME_OBJECT016A7620_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class of the vtable at 0x16a7620
 * (config/vtables.derived.base.txt; made by FUN_001b0a40 and FUN_00948040):
 * a counted object that is not of the root class (tlg_game_object016b9108.h's
 * counted base: the count at +0x8 cleared before the message's vptr is
 * stored, `mov dword [rbx+8], 0` before the vptr store at 0x9480c1; slot 2
 * of the vtable the base's release, 0x69a0) with three Names at +0xc, +0x10
 * and +0x14 (the dispatcher FUN_00c644d0 reads the first two). Its complete
 * destructor 0x13cd140 releases
 * +0x14, then +0x10, then +0xc, and calls no base; the deleting one
 * 0x13cd1f0 is the compiler's.
 * The destructor is implicit: FUN_013cd140 and the deleting
 * FUN_013cd1f0 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_00948040.cpp) emits the vtable
 * with both. */
class Object016a7620 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016a7620(const Name &a, const Name &b, const Name &c)
        : unknownc(a), unknown10(b), unknown14(c)
    {
    }

    /* a copy takes the three names and starts its own count at 0: nothing
     * holds it yet. The base clears the copy's +0x8 where the source's count
     * is set by a constructor called out of line (`mov dword [rbx+8], 0` at
     * 0xeb68da, behind the call of 0x13ccbf0 at 0xeb68a6) and at the copies
     * of the text message, a class derived from this one (0x2af8d1,
     * 0xaa9fba); a scan of the game's text found no copy that reads the
     * source's. That the count's own class has such a constructor instead is
     * not excluded: every copy read is a message's */
    Object016a7620(const Object016a7620 &other)
        : unknownc(other.unknownc), unknown10(other.unknown10), unknown14(other.unknown14)
    {
    }

    /* the first two names, which select the message's receivers
     * (FUN_00c644d0) */
    const Name &first() const /* derived name */
    {
        return unknownc;
    }

    const Name &second() const /* derived name */
    {
        return unknown10;
    }

    /* the third name (Object016a79e8's slot 7 looks its node up by it,
     * `mov eax, [r15+0x14]` at 0x296bf8) */
    const Name &third() const /* derived name */
    {
        return unknown14;
    }

  protected:
    Name unknownc;  /* +0xc */
    Name unknown10; /* +0x10 */
    Name unknown14; /* +0x14 */
};

/* derived names: a message the character keeps in its array at +0x5fe0, from
 * the queue at +0xb40: what two are compared by is the message's second name
 * (0x720bab). FUN_007261e0 appends a reference to the array
 * (tlg_game_array.h's push; leaf_007261e0.cpp). INFERRED: that it is a class
 * of its own over the message: each append hands over a reference made for it
 * (0x7211b3, 0x720e00), where the appends of plain messages take the queue's
 * own */
struct Counted007261e0 : Object016a7620 { /* derived name */
};

/* derived names: messages over Object016a7620 that hold a counted
 * reference: the class at 0x16d1d98 (made by FUN_00ce6250, eight
 * times) at +0x18, the class at 0x16d3550 (made by FUN_00eac8a0) at
 * +0x20. Their destructors (0x13b2640, 0x13cc010) release it, then run the
 * message's own destructor inlined: they are in its unit
 * (leaf_013cd140.cpp). */
class Object016d1d98 : public Object016a7620 /* derived name */
{
  public:
    virtual ~Object016d1d98();

  private:
    Ref00503fb0<Object016b9108> unknown18; /* +0x18 */
};

class Object016d3550 : public Object016a7620 /* derived name */
{
  public:
    virtual ~Object016d3550();

  private:
    u8 unknown18[0x8];
    Ref00503fb0<Object016b9108> unknown20; /* +0x20 */
};

#endif
