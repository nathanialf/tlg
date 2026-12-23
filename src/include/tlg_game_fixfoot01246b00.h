/* src/include/tlg_game_fixfoot01246b00.h: the triangles two steppers take from
 * their files' tables of feet (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_FIXFOOT01246B00_H
#define TLG_GAME_FIXFOOT01246B00_H

#include "tlg_game_array01343a80.h"
#include "tlg_types.h"

/* derived names: a 20-byte entry of a file's table of feet (0x5ad7950 and
 * 0x5acef80, both in .bss; FUN_0122be10 writes the first): the three corners
 * of its triangle at +0x8 */
struct FixFoot01246b00 { /* derived name */
    int unknown0[2];
    int corners[3]; /* +0x8 */
};

/* derived name: a stepper's triangles taken anew from the first `count` feet
 * of a table through the model's vertex map, kept in the stepper and appended
 * to its array. The base holds the text twice, over the two steppers and
 * their files' tables: FUN_01246b00 (0x1246b44 to 0x1246dc9) and FUN_00fb5780
 * (0xfb57c4 to 0xfb5a49), the same instructions and registers.
 * INFERRED, not in the bytes: that the text is one function, and that it is
 * handed the count. What the bytes show: the loop counts a register of its
 * own down from 2 (`dec r13`, 0x1246db7) beside the two pointers. An index
 * against a count the file knows, int, unsigned or size_t, gives an add that
 * cannot wrap, and the compiler then shares one counter between the triangles
 * and the exit (`cmp r12, 0x18`). */
template <class Stepper>
void takeTriangles(Stepper *self, const FixFoot01246b00 *feet, size_t count) /* derived name */
{
    self->corners.removeAll();
    for (size_t i = 0; i < count; ++i) {
        const int *vertices = self->owner->target->unknown28;
        const int a = vertices[feet[i].corners[0]];
        const int b = vertices[feet[i].corners[1]];
        const int c = vertices[feet[i].corners[2]];
        self->corners.push(a);
        self->corners.push(b);
        self->corners.push(c);
        self->triangles[i][0] = a;
        self->triangles[i][1] = b;
        self->triangles[i][2] = c;
    }
}

#endif
