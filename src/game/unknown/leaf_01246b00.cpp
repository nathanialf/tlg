/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fixfoot01246b00.h"
#include "tlg_game_name.h"
#include "tlg_game_record013dfcb0.h"
#include "tlg_game_stepper00fb5c50.h"

extern FixFoot01246b00 D_5ad7950[2];

/* derived names: the stepper's two triangles taken from the table through
 * the model's vertex map, kept in the stepper and appended to its array;
 * a record of them made under the name "AddFixFootQueue" and appended to
 * the owner's queue while it holds no more than 32. Called by FUN_01246fd0
 * and FUN_0147dd00. The name's index is kept in a register across the record's
 * constructor only in a module with leaf_013dfcb0.cpp (the link's readonly
 * argument), as in the base. */
void FUN_01246b00(Stepper01246fd0 *self) /* derived name */
{
    takeTriangles(self, D_5ad7950, sizeof(D_5ad7950) / sizeof(D_5ad7950[0]));
    FixFootQueue01246b00 *queue = self->model->queue;
    Record013dfcb0 *record = Record013dfcb0::create(self->corners, &self->member4f8,
                                                    self->unknown468, Name("AddFixFootQueue"));
    if (queue->records.size() > 32)
        return;
    queue->records.push(record);
}
