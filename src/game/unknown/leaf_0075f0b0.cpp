/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: an object FUN_00b02470 keeps in step with another of its
 * kind: two vectors at +0x40 and +0x50, a kind at +0xb0 and two values at
 * +0xc8 and +0xcc; a change is marked in bit 0 of the flags */
class Object0075f0b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x1c];
    Float4A vector40; /* +0x40 */
    Float4A vector50; /* +0x50 */
    u8 unknown60[0x50];
    int kind; /* +0xb0: 0 uses +0xc8, 2 both values */
    u8 unknownb4[0x14];
    float valuec8; /* +0xc8 */
    float valuecc; /* +0xcc */

    /* a value set to the other's when it is off by more than the
     * tolerance, the change marked */
    void follow(float &value, float target); /* derived name */

    void takeVectors(Float4Data colour, const Float4A &vector); /* derived name */

    /* kind 2's values, then the vectors */
    void set(float first, float second, Float4Data colour, const Float4A &vector) /* derived name */
    {
        follow(valuec8, first);
        follow(valuecc, second);
        takeVectors(colour, vector);
    }

    /* kind 0's value, then the vectors */
    void set(float first, Float4Data colour, const Float4A &vector) /* derived name */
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

/* derived name: what differs from the other object by the tolerance or more
 * copied over, each copy marked; nothing when the kinds differ or are other
 * than 0 and 2 */
void FUN_0075f0b0(Object0075f0b0 *self, const Object0075f0b0 *other)
{
    if (self->kind == 2) {
        if (other->kind != 2)
            return;
        self->follow(self->valuec8, other->valuec8);
        self->follow(self->valuecc, other->valuecc);
    } else if (self->kind == 0) {
        if (other->kind != 0)
            return;
        self->follow(self->valuec8, other->valuec8);
    } else {
        return;
    }
    const Float4A &colour = other->vector50;
    if (difference(self->vector50.x, colour.x) >= kTolerance ||
        difference(self->vector50.y, colour.y) >= kTolerance ||
        difference(self->vector50.z, colour.z) >= kTolerance ||
        difference(self->vector50.w, colour.w) >= kTolerance) {
        self->vector50 = colour;
        self->flags |= 1;
    }
    if (difference(self->vector40.x, other->vector40.x) >= kTolerance ||
        difference(self->vector40.y, other->vector40.y) >= kTolerance ||
        difference(self->vector40.z, other->vector40.z) >= kTolerance) {
        self->vector40 = other->vector40;
        self->flags |= 1;
    }
}

/* the colour into +0x50 and the vector into +0x40 when a lane is off by the
 * tolerance or more */
inline void Object0075f0b0::takeVectors(Float4Data colour, const Float4A &vector)
{
    if (difference(vector50.x, colour.x) >= kTolerance ||
        difference(vector50.y, colour.y) >= kTolerance ||
        difference(vector50.z, colour.z) >= kTolerance ||
        difference(vector50.w, colour.w) >= kTolerance) {
        vector50 = colour;
        flags |= 1;
    }
    if (difference(vector40.x, vector.x) >= kTolerance ||
        difference(vector40.y, vector.y) >= kTolerance ||
        difference(vector40.z, vector.z) >= kTolerance) {
        vector40 = vector;
        flags |= 1;
    }
}

/* derived names: what FUN_00719c40 and FUN_00b02470 set such an object from:
 * a colour, a vector scaled by the first factor (its w as it is), and two
 * values scaled by the second and third */
struct Source0075ee90 { /* derived name */
    Float4Data colour;  /* +0x0 */
    Float4Data vector;  /* +0x10 */
    float value20;      /* +0x20 */
    float value24;      /* +0x24 */
};

/* derived name: the object set from the source as FUN_0075f0b0 sets it from
 * another object: kind 2 takes +0x20 times the third factor and +0x24 times
 * the second, kind 0 +0x24 times the second; the colour into +0x50, the
 * scaled vector into +0x40 */
// NONMATCHING: 4/111, 542 bytes for 534: the arms as the base has them (each
// arm's loads before its first comparison, the tails merged; compile 2, with
// the work in members called from each arm; computed once before a second
// kind test the work stays shared, 488 bytes, compile 3). Left: the colour,
// one 16-byte load in the base with its lanes taken out by vmovd/vpextrd (an
// i128 local: a Float4Data copy that SROA cannot split), here two 8-byte
// loads (by value it is coerced to two <2 x float>)
void FUN_0075ee90(const Source0075ee90 *source, Object0075f0b0 *self, float scale, float second,
                  float third)
{
    if (self->kind == 2)
        self->set(source->value20 * third, source->value24 * second, source->colour,
                  Float4A(source->vector.x * scale, source->vector.y * scale,
                          source->vector.z * scale, source->vector.w));
    else if (self->kind == 0)
        self->set(source->value24 * second, source->colour,
                  Float4A(source->vector.x * scale, source->vector.y * scale,
                          source->vector.z * scale, source->vector.w));
}
