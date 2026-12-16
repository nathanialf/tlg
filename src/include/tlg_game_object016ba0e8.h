/* src/include/tlg_game_object016ba0e8.h: the class whose vtable is at
 * 0x16ba0e8, derived from Object016ba058, and what its slots 10 and 11 are
 * handed (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA0E8_H
#define TLG_GAME_OBJECT016BA0E8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba058.h"

/* derived names: three floats and a word copied with them as a word
 * (`mov r9d, [rax+rcx+0xc]` beside the floats' `vmovss`, 0xd1ec84) */
struct Point00d1ebf0 { /* derived name */
    float x;           /* +0x0 */
    float y;           /* +0x4 */
    float z;           /* +0x8 */
    int word;          /* +0xc */
};

/* derived name: four words copied together (two qword loads, 0xd1ec7a) */
struct Words00d1ebf0 { /* derived name */
    int word[4];
};

/* derived name: an element of the array the class below owns at +0x98:
 * 0xb0 bytes (`imul rax, rax, 0xb0` over the count before the block), a
 * counted reference at +0x98 the only part with a destructor; 16-aligned
 * (the array's cookie is 16 bytes: the count at -0x8, the block from
 * -0x10). Two points and a weight between them (-1 for none: FUN_00d1ebf0
 * passes such an element over), four words, and the component held (its
 * node is what FUN_00d1ebf0 reads). The rest is not traced. */
struct alignas(16) Element00d1e230 { /* derived name */
    Point00d1ebf0 from;              /* +0x0 */
    Point00d1ebf0 to;                /* +0x10 */
    Words00d1ebf0 words;             /* +0x20 */
    float weight;                    /* +0x30 */
    u8 unknown34[0x64];
    Ref00503fb0<Object01343880> held; /* +0x98 */
    u8 unknowna0[0x10];
};

/* derived names: what FUN_00d1ebf0 appends for each element: 64 bytes.
 * The word at +0xc and the last eight bytes are not written there */
struct Sample00d1ebf0 { /* derived name */
    int value;          /* +0x0: the argument's value for the index */
    int index;          /* +0x4: the index the class keeps for the element */
    unsigned element;   /* +0x8: the element's own index */
    int unknownc;
    Point00d1ebf0 position; /* +0x10: the element's point at its weight */
    Words00d1ebf0 words;    /* +0x20 */
    Object016b85e0 *node;   /* +0x30: the node of the element's component */
    u64 unknown38;
};

/* derived names: the record and the argument FUN_00d1f5a0 and FUN_00d1f5d0
 * are handed (slots 10 and 11): +0x238 a count tested for zero, +0x260 a
 * value for each index, +0x4b0 a record whose bit 0 at +0x4c holds them */
struct Record00d1f5a0 { /* derived name */
    u8 unknown0[0x4c];
    u8 unknown4c;
};

struct Argument00d1f5a0 { /* derived name */
    u8 unknown0[0x238];
    int unknown238;
    u8 unknown23c[0x24];
    int *values; /* +0x260 */
    u8 unknown268[0x248];
    Record00d1f5a0 *unknown4b0;
};

/* derived names: the class whose vtable is at 0x16ba0e8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d1dfa0
 * and its complete destructor FUN_00d1e230), derived from Object016ba058:
 * three arrays at +0x50, +0x68 and +0x80 and an array of elements it owns
 * at +0x98; 0xb8 bytes (FUN_00d1d830 allocates them; the constructor
 * stores up to +0xb4). The destructor deletes the elements (last first,
 * then the block, `call 0x14b03a8`) and clears the pointer; then the
 * arrays are torn down, last first, and the base's destructor 0xd157e0
 * runs as a tail call. FUN_00d1e420, slot 1, is the deleting one. The
 * destructor is the class's key function, so leaf_00d1e230.cpp emits the
 * vtable. +0xac is tested by slots 10 and 11. */
class Object016ba0e8 : public Object016ba058 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d1dfa0 after RagdollExt's (the object
     * handed to the holder, `call 0xd1da80` at 0xd1e0f4): the vptr, the
     * filters, the three arrays with their heaps and free locks, the
     * elements' pointer, the registered values (0, 1, 1.0, 1, 0, 0), then
     * the base's priority set to 2 (0xd1e1f8) */
    Object016ba0e8(const Name &name)
        : Object016ba058(name), solverSelfFilter(0), ignoreFilterTarget(0), elements(0),
          validDoubleSidedTest(0), ragdollMotionTypeOnly(1), kickVelocity(1.0f), immediateMode(1),
          debugFlags(0), DebugPrimFlags(0)
    {
        priority = 2;
    }

    virtual ~Object016ba0e8();

    /* the field names are the registration's ("RagdollPenetrationSolver",
     * FUN_00d15970, 0xd1d87a: 0xb8 bytes, parent "RagdollExt") */
    u32 solverSelfFilter;                  /* +0x48 */
    u32 ignoreFilterTarget;                /* +0x4c */
    Array01343a80<int> array50;            /* +0x50 */
    Array01343a80<int> indices;            /* +0x68: one for each element */
    Array01343a80<Sample00d1ebf0> samples; /* +0x80 */
    Element00d1e230 *elements;             /* +0x98 */
    int validDoubleSidedTest;              /* +0xa0 */
    int ragdollMotionTypeOnly;             /* +0xa4 */
    float kickVelocity;                    /* +0xa8 */
    int immediateMode;                     /* +0xac */
    u32 debugFlags;                        /* +0xb0 */
    u32 DebugPrimFlags;                    /* +0xb4 */
};

void FUN_00d1ebf0(Object016ba0e8 *self, Argument00d1f5a0 *argument);

static_assert(sizeof(Sample00d1ebf0) == 0x40, "Sample00d1ebf0");
static_assert(sizeof(Element00d1e230) == 0xb0, "Element00d1e230");
static_assert(sizeof(Object016ba0e8) == 0xb8, "Object016ba0e8");

#endif
