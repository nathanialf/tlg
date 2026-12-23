/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_record013dfcb0.h"
#include "tlg_game_stepper00fb5c50.h"

/* derived names: a 20-byte entry of the unit's table of feet (filled at
 * start-up: it lies in .bss): the three corners of its triangle at +0x8 */
struct Foot05ad7950 { /* derived name */
    int unknown0[2];
    int corners[3]; /* +0x8 */
};

extern Foot05ad7950 D_5ad7950[];

/* derived names: the stepper's two triangles taken from the table through
 * the model's vertex map, kept in the stepper and appended to its array;
 * a record of them made under the name "AddFixFootQueue" and appended to
 * the owner's queue while it holds no more than 32. Called by FUN_01246fd0
 * and FUN_0147dd00. */
// NONMATCHING: loop induction and register classes: the base walks the table and the triangles
// with two pointers and counts 2 down (`dec r13`), self in rbx and the array's address spilled to
// [rbp-0x40]; here one offset counter serves the triangles and the exit (`cmp r12, 0x18`) and the
// array's address is rbx. The name's index is kept in a register across the record's constructor
// only in a module with leaf_013dfcb0.cpp (the link's readonly argument), as in the base.
void FUN_01246b00(Stepper01246fd0 *self) /* derived name */
{
    self->corners.removeAll();
    for (int i = 0; i < 2; ++i) {
        const int *vertices = self->owner->target->unknown28;
        const int a = vertices[D_5ad7950[i].corners[0]];
        const int b = vertices[D_5ad7950[i].corners[1]];
        const int c = vertices[D_5ad7950[i].corners[2]];
        self->corners.push(a);
        self->corners.push(b);
        self->corners.push(c);
        self->triangles[i][0] = a;
        self->triangles[i][1] = b;
        self->triangles[i][2] = c;
    }
    FixFootQueue01246b00 *queue = self->model->queue;
    Record013dfcb0 *record = Record013dfcb0::create(self->corners, &self->member4f8,
                                                    self->unknown468, Name("AddFixFootQueue"));
    if (queue->records.size() > 32)
        return;
    queue->records.push(record);
}
