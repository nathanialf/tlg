/* src/include/tlg_game_object016b2430.h: the class whose vtable is at
 * 0x16b2430 (game region; docs/TARGETS.md), moved out of leaf_00a7b920.cpp.
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2430_H
#define TLG_GAME_OBJECT016B2430_H

#include <algorithm>

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b23f8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"

class Object016b2930; /* tlg_game_object016b2930.h */

/* derived names: the class whose vtable is at 0x16b2430
 * (config/vtables.derived.base.txt, stored by FUN_00a7b670 and its two
 * destructors), derived from Object016b9108: its slots 2 to 4 are the
 * base's. 0x220 bytes (the factory FUN_00a7b510). Its own fields from
 * +0x24 are traced from its constructor FUN_00a7b670 (the stores) and its
 * destructor FUN_00a7b920 (the record at +0x60, the arrays at +0x78 and
 * +0x90, the Object0134a810 member at +0xf0 whose block is at +0x158); the
 * readers are not traced. */
class Object016b2430 : public Object016b9108 /* derived name */
{
  public:
    Object016b2430(const Name &name);
    virtual ~Object016b2430();

    /* derived name: the fields from +0x24 set from the arguments (the
     * owner's FUN_00a82c70, four times in line): the float, the count kept
     * at 4 at least (`cmp ecx, 4; cmovbe` with 4), the two points, taken by
     * value (their lanes are read before the first store), lane by lane and
     * the third copied whole */
    void setup(float value, unsigned count, Float4A first, Float4A second, const Float4A &third)
    {
        unknown24 = value;
        unknown28 = std::max(4u, count);
        unknown30.set(first.x, first.y, first.z, first.w);
        unknown40.set(second.x, second.y, second.z, second.w);
        unknown50 = third;
    }

    /* derived name: a new one under the empty name (below the class, as
     * Object016b23f8::make()) */
    static Object016b2430 *make();

    /* the rays set into the members (FUN_00a7bc00) */
    void setRays(Member013455b0 *members); /* derived name */

    /* the weights of those rays (FUN_00a7beb0), written to weights[i] */
    void FUN_00a7beb0(const Member013455b0 *members, float *weights,
                      const Object016b2930 *holder); /* derived names: the arguments */
    /* derived name: FUN_00a7beb0's work, its arguments the other way about: the base moves the
     * second and third of its own (0xa7bec1, 0xa7bec4) and asks the holder, the weights, then
     * the members (0xa7beca, 0xa7bed3, 0xa7bedc) */
    void weighRays(const Object016b2930 *holder, float *weights, const Member013455b0 *members);

    /* the distance records filled from the members' rays (FUN_00a7c0c0, called three times by
     * FUN_00a7eaa0) */
    void FUN_00a7c0c0(const Member013455b0 *members, const float *distances,
                      const Object016b2930 *holder); /* derived names: the arguments */

    /* the distances of the records at +0x60 from the one whose ray points
     * nearest the point (FUN_00a7cc90, called twice by FUN_00336820) */
    int FUN_00a7cc90(const Float4 *point, Array01343a80<float> *right,
                     Array01343a80<float> *left); /* derived names: the arguments */

    /* `target` made a copy of this (FUN_00a82fc0, leaf_00a7d7e0.cpp; this
     * in rdi, the target in rsi): FUN_00a7eaa0 hands it the ones of
     * Object016b2468's references78 and references90 at the same index */
    void FUN_00a82fc0(Object016b2430 *target) const; /* derived name: the argument */

  private:
    float unknown24;    /* +0x24: 10 from the constructor */
    unsigned unknown28; /* +0x28: 4 from the constructor (one 8-byte store with +0x24) */
    u8 unknown2c[0x4];  /* +0x2c: not traced */
    Float4A unknown30;  /* +0x30: D_5828cc0's four lanes */
    Float4A unknown40;  /* +0x40: D_5828cd0's four lanes */
    Float4A unknown50;  /* +0x50: zero (`vmovaps [rbx+0x50]`) */
  public:
    /* +0x60: the distance records (Ai2DistanceInformation, one per ray; FUN_00a7cc90), emptied by the destructor's body (`lea r14, [rbx+0x60]; xor esi, esi; call 0x138c8d0`), torn down last (`mov rdi, r14; call 0x134f620`); filled by the owner's constructor (FUN_00a7d7e0: `add rbx, 0x60` before each append) */
    RefArray0134f620<Object016b23f8> record60;

  private:
    /* +0x78: an array of plain values (the constructor's `mov dword [rbx+0x8c], 0` is its lock), its block released by the destructor (`mov rax, [rbx+0x78]; ... cmp ecx, 0xa`) */
    Array01343a80<u32> values78;
    /* +0x90: the same (`mov rax, [rbx+0x90]; ... cmp ecx, 0xa`) */
    Array01343a80<u32> values90;
    void *unknowna8; /* +0xa8 */
    void *unknownb0; /* +0xb0 */
    void *unknownb8; /* +0xb8 */
    void *unknownc0; /* +0xc0 */
    void *unknownc8; /* +0xc8 */
    void *unknownd0; /* +0xd0 */
    void *unknownd8; /* +0xd8 */
    int unknowne0;   /* +0xe0: 1 when the point at +0x50 stands on the mesh (FUN_00a7beb0) */
    /* +0xe4, +0xe8: 1 once FUN_00a7bc00 has set the rays (one 8-byte
     * store) */
    int unknowne4;
    int unknowne8;
    /* +0xf0: destroyed first (`lea rax, [0x16c7338]; mov [rbx+0xf0], rax`, its block at +0x158 released) */
    Object0134a810 memberf0;
    /* +0x180: its destructor empty (no store in the destructors) */
    Object016c7368 member180;
};

/* derived names: two points copied into a new object (0x5828cc0 and
 * 0x5828cd0, in .bss: written at run time; each read as two 8-byte words
 * before its four stores, the lanes' loads widened in pairs, which takes
 * the 16-byte alignment of the point) */
extern Float4A D_5828cc0;
extern Float4A D_5828cd0;

/* derived name: the record of the class's type (`mov rax, [0x5828c80]` before
 * the constructor's call in its creator FUN_00a7b510; `mov rsi, [0x5828c80]`
 * before each FUN_00cbc5a0 in FUN_00a7d7e0) */
extern Type00503fb0 *D_5828c80;

inline Object016b2430 *Object016b2430::make()
{
    return static_cast<Object016b2430 *>(FUN_00cbc5a0(D_5945a38, D_5828c80, Name(), 0));
}

#endif
