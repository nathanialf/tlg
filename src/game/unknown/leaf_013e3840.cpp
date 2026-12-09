/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: slot 2 of the vtable at 0x16d45d8 (its pointer at
 * 0x16d45f8; stored by FUN_00fbb0f0), over slot 2 of the vtable before it
 * (0x16d4580), FUN_013dfda0, which it calls first. Then two of the
 * 0xa0-byte entries the record at +0x40 of the object at +0x10 holds, by
 * the two indices of the first of four pairs at 0x5acef60 (0x14 bytes each,
 * written by FUN_00f9ab50): the rotation of the second entry, and
 * the rotation of the first with x, y and z negated, passed to
 * FUN_013439c0, which writes the product of two rotations to its first
 * argument (1,442 calls). The product is not used. Its three siblings
 * 0x13e3930, 0x13e3a20 and 0x13e3b10 (slot 2 of the vtables at 0x16d4528,
 * 0x16d4478 and 0x16d43c8) read the second, third and fourth pairs. Class
 * and method unknown. */
struct alignas(16) Rotation013e3840 { /* derived name */

    Rotation013e3840() {}

    Rotation013e3840(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    float x;
    float y;
    float z;
    float w;
};

struct Entry013e3840 { /* derived name */
    u8 unknown0[0x20];
    Rotation013e3840 unknown20; /* +0x20 */
    u8 unknown30[0x70];
};

struct Pose013e3840 { /* derived name */
    Entry013e3840 *unknown0;
};

struct Owner013e3840 { /* derived name */
    u8 unknown0[0x40];
    Pose013e3840 *unknown40;
};

struct Object013e3840 { /* derived name */
    u8 unknown0[0x10];
    Owner013e3840 *unknown10;
};

struct Pair013e3840 { /* derived name */
    int unknown0;
    int unknown4;
    int unknown8;
    int unknownc;
    int unknown10;
};

extern Pair013e3840 D_5acef60[4]; /* derived: the four pairs of entry indices */

void FUN_013dfda0(Object013e3840 *self); /* derived name */
void FUN_013439c0(Rotation013e3840 *product, const Rotation013e3840 *first,
                  const Rotation013e3840 *second); /* derived name */

// NONMATCHING: list-ilp order: the base forms the third argument's address
// (`lea rdx, [rbp-0x30]`) last, after the inverse's stores, and loads w into
// edx; the build forms it after the copy's index and loads w into eax (a
// union with a vector copy constructor and float pointer parameters measured
// the same; 33/47)
// Round 1664E, DIAGNOSTIC (not kept: a local made only to order two loads): with the fourth float read
// into a local before the constructor's arguments (`const float w = first.w;`) the function is EQUAL
// (47 instructions, 186 bytes; measured on FUN_013e3b10). So in the base's IR w's load PRECEDES the
// three negated floats' loads while its store stays last: before allocation both address registers
// are then still live at w's load (edx), and the third argument's address is formed last. What is
// open is the source that reads w first by itself (an argument order, a class whose constructor
// takes w first); the four functions of this unit and LuaBindings::VectorMin3 / VectorMax3 wait on it.
void FUN_013e3840(Object013e3840 *self) /* derived name */
{
    FUN_013dfda0(self);
    const Entry013e3840 *entries = self->unknown10->unknown40->unknown0;
    const Rotation013e3840 &target = entries[D_5acef60[0].unknown8].unknown20;
    const Rotation013e3840 &first = entries[D_5acef60[0].unknown4].unknown20;
    Rotation013e3840 second = target;
    Rotation013e3840 product;
    Rotation013e3840 inverse(-first.x, -first.y, -first.z, first.w);
    FUN_013439c0(&product, &inverse, &second);
}

/* derived names: slot 2 of the vtable at 0x16d4528, FUN_013e3840's sibling
 * over the second pair of indices */
// NONMATCHING: 33/47, 186 bytes as the base's (round 1516E): FUN_013e3840's list-ilp order (the third argument's address
// and w's register)
void FUN_013e3930(Object013e3840 *self) /* derived name */
{
    FUN_013dfda0(self);
    const Entry013e3840 *entries = self->unknown10->unknown40->unknown0;
    const Rotation013e3840 &target = entries[D_5acef60[1].unknown8].unknown20;
    const Rotation013e3840 &first = entries[D_5acef60[1].unknown4].unknown20;
    Rotation013e3840 second = target;
    Rotation013e3840 product;
    Rotation013e3840 inverse(-first.x, -first.y, -first.z, first.w);
    FUN_013439c0(&product, &inverse, &second);
}

/* derived names: slot 2 of the vtable at 0x16d4478, the sibling over the
 * third pair of indices */
// NONMATCHING: 33/47, 186 bytes as the base's (round 1664E): FUN_013e3840's order (the third
// argument's address and w's register). The same line stands in LuaBindings::VectorMin3 and
// VectorMax3 (leaf_00e7f030.cpp, leaf_00e7f100.cpp): three floats computed, the fourth passed
// through as a word, the base holding that word in edx although both address registers end at
// its load.
void FUN_013e3a20(Object013e3840 *self) /* derived name */
{
    FUN_013dfda0(self);
    const Entry013e3840 *entries = self->unknown10->unknown40->unknown0;
    const Rotation013e3840 &target = entries[D_5acef60[2].unknown8].unknown20;
    const Rotation013e3840 &first = entries[D_5acef60[2].unknown4].unknown20;
    Rotation013e3840 second = target;
    Rotation013e3840 product;
    Rotation013e3840 inverse(-first.x, -first.y, -first.z, first.w);
    FUN_013439c0(&product, &inverse, &second);
}

/* derived names: slot 2 of the vtable at 0x16d43c8, the sibling over the
 * fourth pair of indices */
// NONMATCHING: 33/47, 186 bytes as the base's (round 1664E): FUN_013e3840's order
void FUN_013e3b10(Object013e3840 *self) /* derived name */
{
    FUN_013dfda0(self);
    const Entry013e3840 *entries = self->unknown10->unknown40->unknown0;
    const Rotation013e3840 &target = entries[D_5acef60[3].unknown8].unknown20;
    const Rotation013e3840 &first = entries[D_5acef60[3].unknown4].unknown20;
    Rotation013e3840 second = target;
    Rotation013e3840 product;
    Rotation013e3840 inverse(-first.x, -first.y, -first.z, first.w);
    FUN_013439c0(&product, &inverse, &second);
}
