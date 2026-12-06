/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016b9108.h"

/* derived names: two floats set together (the second copied as it is) */
struct Pair007a86a0 { /* derived name */
    float first;
    float second;
};

/* derived names: the object the values are given to: a change is marked in
 * bit 0 of its flags */
class Target007a86a0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xcc];
    Pair007a86a0 pairF0; /* +0xf0 */
    Pair007a86a0 pairF8; /* +0xf8 */
    float value100;      /* +0x100 */
};

/* derived names: values that take the place of the object's own, each
 * where its bit of +0x48 is set */
struct Override007a86a0 { /* derived name */
    u8 unknown0[0x48];
    u32 flags;           /* +0x48: 1 for +0x4c, 2 for +0x54, 4 for +0x5c */
    Pair007a86a0 pair4c; /* +0x4c */
    Pair007a86a0 pair54; /* +0x54 */
    float value5c;       /* +0x5c */
};

/* derived names: the object that slot 6 of the vtables at 0x16add68 and
 * 0x16ade08 runs this on (FUN_007aa080, FUN_007ac310) */
struct Object007a86a0 { /* derived name */
    u8 unknown0[0xa8];
    Target007a86a0 *target; /* +0xa8 */
    u8 unknownb0[0x28];
    Override007a86a0 *override; /* +0xd8 */
    int dirty;                  /* +0xe0 */
    Pair007a86a0 pairE4;        /* +0xe4 */
    Pair007a86a0 pairEc;        /* +0xec */
    float valueF4;              /* +0xf4 */
};

static const float kTolerance = 0.0001f; /* derived name */

/* the distance between two floats, as leaf_00a67e40.cpp's */
static inline float difference(float a, float b) /* derived name */
{
    return a - b > 0.0f ? a - b : b - a;
}

/* the pair set to the source's when either float is off by more than the
 * tolerance, the change marked */
static inline void follow(Target007a86a0 *target, Pair007a86a0 &pair,
                          const Pair007a86a0 &source) /* derived name */
{
    if (difference(pair.first, source.first) > kTolerance ||
        difference(pair.second, source.second) > kTolerance) {
        pair.first = source.first;
        pair.second = source.second;
        target->flags |= 1;
    }
}

/* derived name: when marked dirty, the object's two pairs and its value
 * (or the override's, where its bit is set) given to the target, then the
 * mark cleared */
// NONMATCHING: 12/128, 659 bytes for 563 (1 compile): the two arms of each
// pair (the override's or the object's) are merged here after the first
// compare, the source's address a phi (lea in each arm, one compare and copy);
// the base keeps each arm's compares and copy apart and shares only the
// second float's store and the mark. The source of that split is the lead.
// Declared in leaf_007aa080.cpp and leaf_007ac310.cpp with their own types
// (a header for the three is the finishing step; FUN_007ac310 stays equal in
// a probe with this unit).
void FUN_007a86a0(Object007a86a0 *self) /* derived name */
{
    if (!self->dirty)
        return;
    if (self->override->flags & 1)
        follow(self->target, self->target->pairF8, self->override->pair4c);
    else
        follow(self->target, self->target->pairF8, self->pairE4);
    if (self->override->flags & 2)
        follow(self->target, self->target->pairF0, self->override->pair54);
    else
        follow(self->target, self->target->pairF0, self->pairEc);
    float value = self->override->flags & 4 ? self->override->value5c : self->valueF4;
    Target007a86a0 *target = self->target;
    if (fabsf(target->value100 - value) > kTolerance) {
        target->value100 = value;
        target->flags |= 1;
    }
    self->dirty = 0;
}
