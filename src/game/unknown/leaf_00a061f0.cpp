/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0075f0b0.h"

/* derived name: what differs from the other object by more than the
 * tolerance (a vector by it or more in any of x, y, z, the colour in any of
 * its four lanes, then copied whole) copied over, each copy marked: the
 * values of the object's own kind, then the two vectors and the value at
 * +0x60. Called by FUN_00b02470 (three objects from one, 0xb02dec) and the
 * function at 0x704230. */
// NONMATCHING: 109/141, 732 bytes for 729: kind 1's vector: the base forms the other's address once (`lea rax, [rsi+0xd0]` before the first compare) and reads y and the copy's source through it (`[rax+4]`, `vmovaps xmm0, [rax]` before the destination's lea); the build folds both into rsi+0xd4 and forms the two leas at the copy. The rest (the jump table, the other copies' lea order, the four-lane colour) is the base's.
void FUN_00a061f0(Object0075f0b0 *self, const Object0075f0b0 *other)
{
    switch (self->kind) {
    case 0:
        self->follow(self->valuec8, other->valuec8);
        break;
    case 1: {
        const Float4A &direction = other->vectord0;
        if (difference(self->vectord0.x, direction.x) >= kTolerance ||
            difference(self->vectord0.y, direction.y) >= kTolerance ||
            difference(self->vectord0.z, direction.z) >= kTolerance) {
            self->vectord0 = direction;
            self->flags |= 1;
        }
        break;
    }
    case 2:
        self->follow(self->valuec8, other->valuec8);
        self->follow(self->valuecc, other->valuecc);
        break;
    case 3:
        self->follow(self->valuec8, other->valuec8);
        self->follow(self->valuecc, other->valuecc);
        break;
    }
    const Float4A &vector = other->vector40;
    if (difference(self->vector40.x, vector.x) >= kTolerance ||
        difference(self->vector40.y, vector.y) >= kTolerance ||
        difference(self->vector40.z, vector.z) >= kTolerance) {
        self->vector40 = vector;
        self->flags |= 1;
    }
    const Float4A &colour = other->vector50;
    if (difference(self->vector50.x, colour.x) >= kTolerance ||
        difference(self->vector50.y, colour.y) >= kTolerance ||
        difference(self->vector50.z, colour.z) >= kTolerance ||
        difference(self->vector50.w, colour.w) >= kTolerance) {
        self->vector50 = colour;
        self->flags |= 1;
    }
    self->follow(self->value60, other->value60);
}
