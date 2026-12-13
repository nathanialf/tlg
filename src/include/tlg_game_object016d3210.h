/* src/include/tlg_game_object016d3210.h: the class whose vtable is at
 * 0x16d3210 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D3210_H
#define TLG_GAME_OBJECT016D3210_H

#include "tlg_game_object016d31d8.h"

/* derived names: the class whose vtable is at 0x16d3210
 * (config/vtables.derived.base.txt, stored by FUN_00e91f20 FUN_013cbca0 FUN_013cbd50), derived from
 * Object00ccfd00 (the class whose destructor is 0xccfd00): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_013cbca0 tears them
 * down (the counted reference at +0x80), the others where its creator
 * FUN_00e91f20 sets them. 0xe0 bytes (`mov edi, 0xe0` before operator new).
 * The destructor is implicit: FUN_013cbca0 and the deleting
 * FUN_013cbd50 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_00e91f20.cpp) emits the vtable
 * with both. */
class Object016d3210 : public Object00ccfd00, public Base016d31d8 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e91f20 after the base's constructor
     * (FUN_00ccfbe0, with 5) and the second base's: the vptr, the
     * reference, the int and the three floats from +0xd0; then the body: the
     * x axis at +0x90, the floats from +0xa0, the x axis at +0xb4, the floats
     * after it (each assigned from the constant lane by lane: the copies are
     * integer moves until the link folds them) */
    Object016d3210(const Name &name)
        : Object00ccfd00(name, 5), unknown88(0), minLinearLimit(-1e9f), maxLinearLimit(1e9f),
          maxFrictionForce(0.0f)
    {
        unknown90 = FLOAT4_X;
        unknowna0 = 1.0f;
        unknowna4 = 0.0f;
        unknowna8 = 0.0f;
        unknownac = 0.0f;
        unknownb0 = 0.0f;
        unknownb4 = FLOAT4_X;
        unknownc4 = FLOAT4_X.x;
        unknownc8 = FLOAT4_X.y;
        unknowncc = FLOAT4_X.z;
    }

    /* The type "ConstraintPrismatic" (D_5a8d798, 0xe0 bytes, parent
     * "ConstraintPivot") registers the fields named in quotes (FUN_00e92100,
     * FUN_00cbb0e0 at 0xe93165). */
    /* +0x80: "ConstraintMotor": a counted reference, released by the
     * destructor (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the
     * count dropped); the motor's description */
    Ref00503fb0<Target00ea8480> motor;

  private:
    /* +0x88: zero from the constructor. The registration's "motorPosition", a
     * float (FUN_00eb14f0 reads it); kept an int because the creator's zero
     * store is the int's (round 1723E: 451 bytes with the int, 445 with the
     * float, the base 456 with the lock's four) */
    int unknown88;
    u8 unknown8c[0x4];
    /* +0x90: the x axis from the constructor, one aligned store
     * (`vmovaps [rbx+0x90]`); not traced */
    Float4A unknown90;
    float unknowna0;  /* +0xa0: 1.0 from the constructor; not traced */
    float unknowna4;  /* +0xa4: zero from the constructor; not traced */
    float unknowna8;  /* +0xa8: zero from the constructor; not traced */
    float unknownac;  /* +0xac: zero from the constructor; not traced */
    float unknownb0;  /* +0xb0: zero from the constructor; not traced */
    Float4 unknownb4; /* +0xb4: the x axis from the constructor; not traced */
    float unknownc4;  /* +0xc4: 1.0 from the constructor; not traced */
    float unknownc8;  /* +0xc8: zero from the constructor; not traced */
    float unknowncc;  /* +0xcc: zero from the constructor; not traced */

  public:
    float minLinearLimit;   /* +0xd0: "minLinearLimit", -1e9 from the constructor */
    float maxLinearLimit;   /* +0xd4: "maxLinearLimit", 1e9 from the constructor */
    float maxFrictionForce; /* +0xd8: "maxFrictionForce", zero from the constructor */

  private:
    u8 unknowndc[0x4];
};

#endif
