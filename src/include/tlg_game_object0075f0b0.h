/* src/include/tlg_game_object0075f0b0.h: the objects FUN_00a05e80 makes for
 * a kind, kept in step with another of their kind (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0075F0B0_H
#define TLG_GAME_OBJECT0075F0B0_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: an object FUN_00a05e80 makes for a kind (of the types at
 * 0x5946d70, 0x5946cb0, 0x5946cc8 and 0x5946d10), three of them held at
 * +0x10, +0x18 and +0x20 of the object at +0xc18 of FUN_00b02470's owner;
 * FUN_0075f0b0 and FUN_00a061f0 keep one in step with another: two vectors
 * at +0x40 and +0x50 (the second compared in its four lanes), a value at
 * +0x60, a kind at +0xb0 (0 to 3) choosing which of the values at +0xc8 and
 * +0xcc and the vector at +0xd0 it has; a change is marked in bit 0 of the
 * flags */
class Object0075f0b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x1c];
    Float4A vector40; /* +0x40 */
    Float4A vector50; /* +0x50 */
    float value60;    /* +0x60 */
    u8 unknown64[0x4c];
    int kind; /* +0xb0: 0 uses +0xc8, 1 +0xd0, 2 and 3 both values */
    u8 unknownb4[0x14];
    float valuec8;    /* +0xc8 */
    float valuecc;    /* +0xcc */
    Float4A vectord0; /* +0xd0: kind 1's */

    /* a value set to the other's when it is off by more than the
     * tolerance, the change marked */
    void follow(float &value, float target); /* derived name */

    void takeVectors(const Float4A &colour, const Float4A &vector); /* derived name */

    /* kind 2's values, then the vectors */
    void set(float first, float second, const Float4A &colour,
             const Float4A &vector) /* derived name */
    {
        follow(valuec8, first);
        follow(valuecc, second);
        takeVectors(colour, vector);
    }

    /* kind 0's value, then the vectors */
    void set(float first, const Float4A &colour, const Float4A &vector) /* derived name */
    {
        follow(valuec8, first);
        takeVectors(colour, vector);
    }
};

static const float kTolerance = 0.0001f; /* derived name */

inline void Object0075f0b0::follow(float &value, float target)
{
    if (fabsf(value - target) > kTolerance) {
        value = target;
        flags |= 1;
    }
}

/* the distance between two floats, as leaf_00a67e40.cpp's */
static inline float difference(float a, float b) /* derived name */
{
    return a - b > 0.0f ? a - b : b - a;
}

#endif
