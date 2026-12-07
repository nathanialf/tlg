/* src/include/tlg_game_object0134a810.h: the class whose vtable is at
 * 0x16c7328, a member of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT0134A810_H
#define TLG_GAME_OBJECT0134A810_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16c7328
 * (config/vtables.derived.base.txt): its complete destructor 0x134a810
 * (leaf_0134a810.cpp, the key function's file) stores the vtable and
 * releases the block the pointer at +0x68 holds (tlg_game_block.h); the
 * deleting one is the compiler's. The other members are not traced. */
/* derived names: the non-polymorphic base at +0x8 of Object0134a810: its
 * int is set to 1 before the derived vptr is stored (`mov dword [rbx+8], 1;
 * mov [rbx], rax` at 0x134b4f4), the base's constructor running first */
struct Base0134a810 { /* derived name */

    Base0134a810() : unknown8(1) {}

    /* the sibling at 0x16c7438 (tlg_game_object0134b370.h) stores 4 the
     * same way (`mov dword [rbx+8], 4; mov [rbx], rax` at 0x134b234) */
    explicit Base0134a810(int kind) : unknown8(kind) {}

    int unknown8; /* +0x8 */
};

class Object0134a810 : public Base0134a810 /* derived name */
{
  public:
    /* FUN_0134b4e0 (27 callers): two points copied lane by lane, a
     * pointer, the ints and floats after them one store each (the types
     * alternate, so none is merged), then the array emptied with a capacity
     * of 8 (clear(8) in line) */
    Object0134a810(const Float4A &first, const Float4A &second, void *pointer);

    /* the same with the points and the pointer zero, in line in its
     * holders' constructors (FUN_00a7b670 at +0xf0: `mov dword [rbx+0xf8],
     * 1`, the vptr, the zeros from +0x100 to +0x12f in two 32-byte stores,
     * then the array's clear(8)) */
    Object0134a810()
        : unknown10(0, 0, 0, 0), unknown20(0, 0, 0, 0), unknown30(0), unknown38(0), unknown3c(0),
          unknown40(1), unknown44(0), hit(0.0f, 0.0f, 0.0f, 0.0f), unknown60(0), unknown80(0)
    {
        vectors.clear(8);
    }

    virtual ~Object0134a810();

    /* the int at +0x44 (FUN_00441580: `cmp dword [rbp-0x6c], 0` after
     * FUN_00912740 is given the object) */
    int unknown44Value() const /* derived name */
    {
        return unknown44;
    }

    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    void *unknown30;   /* +0x30 */
    /* +0x38: 1 set after the construction by FUN_00b36600 (0xb36977) */
    int unknown38;
    float unknown3c;   /* +0x3c */
    int unknown40;     /* +0x40: 1 from the constructor */
    int unknown44;     /* +0x44: compared as an int (FUN_00441580) */
    u8 unknown48[0x8]; /* +0x48: not traced */
    /* +0x50: the point found, read whole by FUN_00b36600 when +0x44 is set
     * (`vmovaps xmm0, [rbp-0x100]` at 0xb36993); zero from the constructor,
     * one 16-byte store with the array's (0x134b551) */
    Float4 hit;

  private:
    int unknown60;               /* +0x60 */
    Array01343a80<Vec4> vectors; /* +0x68: its block released by the destructor */
    int unknown80;               /* +0x80 */
};

/* derived names: the sibling whose vtable is at 0x16c7368
 * (config/vtables.derived.base.txt), 0xa0 bytes (+0x180 of the 0x220-byte
 * Object016b2430, +0x310 of the 0x3b0-byte Object016a7be0): its two slots
 * the folded empty destructors 0x1af750 and 0x21a00, so the destructor is
 * empty and in line and its holders' destructors store nothing for it. Its
 * constructor is in line in every creator: the base's int 2, the vptr, then
 * zeros from +0x10 to +0x3b, from +0x50 to +0x73 and at +0x90 (FUN_00a7b670:
 * `mov dword [rbx+0x188], 2` and the stores up to +0x210). The rest is not
 * traced. */
class Object016c7368 : public Base0134a810 /* derived name */
{
  public:
    Object016c7368()
        : Base0134a810(2), unknown10(0, 0, 0, 0), unknown20(0, 0, 0, 0), unknown30(0), unknown38(0),
          unknown50(0), unknown58(0), unknown60(0), unknown68(0), unknown70(0), unknown90(0)
    {
    }

    /* the same with its two points given (FUN_00b36600: the points stored
     * after the vptr, then the zeros, 0xb369df) */
    Object016c7368(const Float4A &first, const Float4A &second)
        : Base0134a810(2), unknown10(first), unknown20(second), unknown30(0), unknown38(0),
          unknown50(0), unknown58(0), unknown60(0), unknown68(0), unknown70(0), unknown90(0)
    {
    }

    virtual ~Object016c7368() {}

  private:
    Float4A unknown10;  /* +0x10 */
    Float4A unknown20;  /* +0x20 */
    void *unknown30;    /* +0x30 */
    int unknown38;      /* +0x38 */
    u8 unknown3c[0x14]; /* +0x3c: not traced */
    void *unknown50;    /* +0x50 */
    void *unknown58;    /* +0x58 */
    void *unknown60;    /* +0x60 */
    void *unknown68;    /* +0x68 */
    int unknown70;      /* +0x70 */
    u8 unknown74[0x1c]; /* +0x74: not traced */
    int unknown90;      /* +0x90 */
    u8 unknown94[0xc];  /* +0x94: not traced */
};

#endif
