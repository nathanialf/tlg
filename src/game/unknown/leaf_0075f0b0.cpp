/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0075f0b0.h"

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
