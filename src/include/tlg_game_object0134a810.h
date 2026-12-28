/* src/include/tlg_game_object0134a810.h: the class whose vtable is at
 * 0x16c7328, a member of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT0134A810_H
#define TLG_GAME_OBJECT0134A810_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_request00912740.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16c7328
 * (config/vtables.derived.base.txt): its complete destructor 0x134a810
 * (leaf_0134a810.cpp, the key function's file) stores the vtable and
 * releases the block the pointer at +0x68 holds (tlg_game_block.h); the
 * deleting one is the compiler's. The other members are not traced. */
class Object0134a810 : public Request00912740 /* derived name */
{
  public:
    /* FUN_0134b4e0 (27 callers): two points copied lane by lane, a
     * pointer, the ints and floats after them one store each (the types
     * alternate, so none is merged), then the array emptied with a capacity
     * of 8 (clear(8) in line) */
    Object0134a810(const Float4Data &first, const Float4Data &second, void *pointer);

    /* the same with the points and the pointer zero, in line in its
     * holders' constructors (FUN_00a7b670 at +0xf0: `mov dword [rbx+0xf8],
     * 1`, the vptr, the zeros from +0x100 to +0x12f in two 32-byte stores,
     * then the array's clear(8)) */
    Object0134a810()
        : Request00912740(1), unknown10(0, 0, 0, 0), unknown20(0, 0, 0, 0), unknown30(0),
          unknown38(0), unknown3c(0), unknown40(1), unknown44(0), hit(0.0f, 0.0f, 0.0f, 0.0f),
          unknown60(0), areaId(0)
    {
        vectors.clear(8);
    }

    virtual ~Object0134a810();

    /* made ready for another search, all but its two points: FUN_00a7c0c0 (0xa7cb8a to 0xa7cbaf) and
     * FUN_00a7beb0 (0xa7bf30 to 0xa7bf6b) */
    void startAgain(); /* derived name */

    /* the int at +0x44 (FUN_00441580: `cmp dword [rbp-0x6c], 0` after
     * FUN_00912740 is given the object) */
    int unknown44Value() const /* derived name */
    {
        return unknown44;
    }

    /* the array at +0x68: FUN_00b36600 reads its count behind the search
     * (0xb369d2). That it holds the polygon found is inferred */
    const Array01343a80<Float4A> &points() const /* derived name */
    {
        return vectors;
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
     * one 16-byte store with the array's (0x134b551). Its lanes
     * set one by one there carry a float's alignment; made ready again it is assigned whole, one
     * aligned store (0xa7bf63, 0xa7cbab) */
    Vector4Loop hit;

    int unknown60; /* +0x60: zero again before a second search (0xa7bf6b) */
    /* +0x68: its block released by the destructor. Inferred: Float4A, as the
     * points of "Ai2DrawPolygon"'s command are (tlg_game_command003e4440.h);
     * a plain vector's size and alignment are the same, but its copy in
     * FUN_00b36600 leaves no test of the count behind. Emptied before a
     * second search (its count at 0xa7bf59) */
    Array01343a80<Float4A> vectors;

    /* +0x80: pushed as "areaId" by FUN_003e5050 when its fourth argument
     * (the int at +0x38) is not zero */
    int areaId;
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
class Object016c7368 : public Request00912740 /* derived name */
{
  public:
    Object016c7368()
        : Request00912740(2), unknown10(0, 0, 0, 0), unknown20(0, 0, 0, 0), unknown30(0),
          unknown38(0), unknown50(0), unknown54(0.0f), found(0), hitTime(0.0f),
          hitNormal(0.0f, 0.0f, 0.0f, 0.0f), unknown70(0), unknown90(0)
    {
    }

    /* the same with its two points given (FUN_00b36600: the points stored
     * after the vptr, then the zeros, 0xb369df) */
    Object016c7368(const Float4A &first, const Float4A &second)
        : Request00912740(2), unknown10(first), unknown20(second), unknown30(0), unknown38(0),
          unknown50(0), unknown54(0.0f), found(0), hitTime(0.0f), hitNormal(0.0f, 0.0f, 0.0f, 0.0f),
          unknown70(0), unknown90(0)
    {
    }

    virtual ~Object016c7368() {}

    Float4A unknown10;  /* +0x10 */
    Float4A unknown20;  /* +0x20 */
    void *unknown30;    /* +0x30 */
    int unknown38;      /* +0x38 */
    u8 unknown3c[0x14]; /* +0x3c: not traced */
    int unknown50;      /* +0x50 */
    float unknown54;    /* +0x54: 0.2 from FUN_003e5440 before the search */
    /* +0x58 to +0x6f: the search's answer as FUN_003e5440 pushes it ("hit",
     * "hitTime", "hitNormal"; derived names) */
    int found;          /* +0x58: set when something was found */
    float hitTime;      /* +0x5c: where along the segment, 0 to 1 */
    Float4A hitNormal;  /* +0x60 */
    int unknown70;      /* +0x70 */
    u8 unknown74[0x1c]; /* +0x74: not traced */
    int unknown90;      /* +0x90 */
    u8 unknown94[0xc];  /* +0x94: not traced */
};

#endif
