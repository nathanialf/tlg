/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

/* derived names: a joint of a pose: its position, then its rotation (32
 * bytes, the rotations read at +0x10, +0x30, +0x50 and +0x70) */
struct Joint0102fae0 { /* derived name */
    Float4A position;  /* +0x0 */
    Float4A rotation;  /* +0x10 */
};

/* derived names: the node the owner points to at +0x60, as far as its
 * rotation at +0x30 */
struct Node0102fae0 { /* derived name */
    u8 unknown0[0x30];
    Float4A rotation; /* +0x30 */
};

/* derived names: the owner FUN_0102fae0 reads: the node at +0x60 and its
 * poses, arrays of joints from +0x78 (0x18 bytes apart) */
struct Object0102fae0 { /* derived name */
    u8 unknown0[0x60];
    Node0102fae0 *root; /* +0x60 */
    u8 unknown68[0x10];
    Array05943280<Joint0102fae0> poses[1]; /* +0x78 */
};

static inline Float4A conjugate(const Float4A &q) /* derived name */
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

/* derived name: the product of two rotations by value */
static inline Float4A product(const Float4A &first, const Float4A &second) /* derived name */
{
    Float4A result;
    FUN_013439c0(&result, &first, &second);
    return result;
}

/* derived names: the joints' rotations of a pose made relative: each of
 * the last three the turn from the joint before it, the first the turn from
 * the owner's node (called by FUN_01027740) */
// NONMATCHING: 8/117, 473 bytes against 458 (single unit, round 1489D, 2 compiles): the frame's
// four slots and the order are the base's; register assignment only: the base keeps the
// destination's data pointer in r15 across each call and remakes the conjugate's address (`lea
// rsi, [rbp-0x50]`) each time, the build keeps that address in r12 and spills the data pointer
// (a helper storing through a reference instead puts the last turn's slots on the loop's)
void FUN_0102fae0(Object0102fae0 *self, Array05943280<Joint0102fae0> *relative,
                  int index) /* derived name */
{
    for (int k = 3; k > 0; --k) {
        relative->at(k).rotation = product(conjugate(self->poses[index].at(k - 1).rotation),
                                           self->poses[index].at(k).rotation);
    }
    relative->at(0).rotation =
        product(conjugate(self->root->rotation), self->poses[index].at(0).rotation);
}
