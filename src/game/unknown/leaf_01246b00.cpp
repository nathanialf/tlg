/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_step00fb5c50.h"

/* derived names: the record FUN_013dfcb0 builds (leaf_013dfcb0.cpp) */
struct Record013dfcb0 { /* derived name */
    Record013dfcb0(const Array01343a80<u32> &values, void *first, void *second, const Name &name);

    void *unknown0;            /* +0x0 */
    Array01343a80<u32> values; /* +0x8 */
    void *unknown20;           /* +0x20 */
    Name name;                 /* +0x28 */
};

/* derived names: the model a stepper holds at +0x10: its mesh at +0x40,
 * whose map from the table's corners to vertices is at +0x28 */
struct StepMesh01246b00 { /* derived name */
    u8 unknown0[0x28];
    const int *vertices; /* +0x28 */
};

struct StepModel01246b00 { /* derived name */
    u8 unknown0[0x40];
    StepMesh01246b00 *mesh; /* +0x40 */
};

/* derived names: a 20-byte entry of the unit's table of feet (filled at
 * start-up: it lies in .bss): the three corners of its triangle at +0x8 */
struct Foot05ad7950 { /* derived name */
    int unknown0[2];
    int corners[3]; /* +0x8 */
};

extern Foot05ad7950 D_5ad7950[];

/* derived names: the object at +0x280 of the stepper's owner: the queue of
 * records "AddFixFootQueue" names, at most 33 */
struct FixFootQueue01246b00 { /* derived name */
    u8 unknown0[0x1598];
    Array05943280<Record013dfcb0 *> records; /* +0x1598 */
};

struct FootOwner01246b00 : StepOwnerBase00fb5c50 { /* derived name */
    u8 unknown0[0x280];
    FixFootQueue01246b00 *queue; /* +0x280 */
};

/* derived names: the stepper of the feet: the corners of its two
 * triangles at +0x4d8, two blocks at +0x468 and +0x4f8 the record keeps,
 * the corners again in an array at +0x538 */
class FootStepper01246b00 : public Stepper00fb5c50 /* derived name */
{
  public:
    u8 unknown64[0x404];
    u8 unknown468[0x70]; /* +0x468: handed to the record */
    int triangles[2][3]; /* +0x4d8 */
    u8 unknown4f0[0x8];
    u8 unknown4f8[0x40];        /* +0x4f8: handed to the record */
    Array01343a80<u32> corners; /* +0x538 */
};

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
void FUN_01246b00(Stepper00fb5c50 *stepper) /* derived name */
{
    FootStepper01246b00 *self = static_cast<FootStepper01246b00 *>(stepper);
    self->corners.removeAll();
    for (int i = 0; i < 2; ++i) {
        const int *vertices = self->model10->mesh->vertices;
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
    FixFootQueue01246b00 *queue = static_cast<FootOwner01246b00 *>(self->owner)->queue;
    Record013dfcb0 *record = new Record013dfcb0(self->corners, self->unknown4f8, self->unknown468,
                                                Name("AddFixFootQueue"));
    if (queue->records.size() > 32)
        return;
    queue->records.push(record);
}
