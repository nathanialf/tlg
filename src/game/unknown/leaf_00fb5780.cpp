/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fixfoot01246b00.h"
#include "tlg_game_name.h"
#include "tlg_game_record013dfcb0.h"
#include "tlg_game_solver00f9ab50.h"
#include "tlg_game_stepper00fb5c50.h"

extern FixFoot01246b00 D_5acef80[2];

/* derived names: the twin of FUN_01246b00 (leaf_01246b00.cpp) over the older
 * stepper, its file's table and its model's solver: the stepper's two
 * triangles taken from the table, a record of them made under the name
 * "AddFixFootQueue" and appended to the solver's queue while it holds no more
 * than 32. Called by FUN_00fb5c50, FUN_00fb5d90 and FUN_013e2e70. */
void FUN_00fb5780(Stepper00fb5c50 *self) /* derived name */
{
    takeTriangles(self, D_5acef80, sizeof(D_5acef80) / sizeof(D_5acef80[0]));
    Solver00f9ab50 *solver = self->model->solver;
    Record013dfcb0 *record = Record013dfcb0::create(self->corners, &self->member4f8,
                                                    self->unknown468, Name("AddFixFootQueue"));
    if (solver->fixFootRecords.size() > 32)
        return;
    solver->fixFootRecords.push(record);
}
