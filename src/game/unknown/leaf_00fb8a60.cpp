/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fademodel00f9ab50.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16c00e8
 * (config/vtables.derived.base.txt; made by FUN_00f9ab50), derived from
 * Object016d3ef8 with nothing of its own seen: slot 4 is its own, the rest
 * the base's. The destructor is the implicit one (the executable folds the
 * pair with the base's, 0x13e3c00 and 0x13e3ca0): slot 4 is the key
 * function, so this file emits the vtable. */
class Object016c00e8 : public Object016d3ef8 /* derived name */
{
  public:
    virtual void slot4(); /* derived name */

  private:
    /* derived name: the context of the unit's own model */
    const StepContext00fb5c50 &context() const
    {
        return static_cast<const FadeModel00f9ab50 *>(model)->context;
    }
};

/* derived name: the target's values at +0x1bc and +0x1c4, as the context
 * fades them, told to the solver for each side the context has, unless the
 * second is full (0xfb8cb2) */
void Object016c00e8::slot4()
{
    if (!context().holder8d8)
        return;
    const StepTarget00fb5c50 *target = context().holder8d8->target();
    if (!target)
        return;
    void *const *sides = context().sides8a8;
    for (int i = 0; i < 2; ++i) {
        if (!sides[i])
            continue;
        const float *second = context().faded(&target->unknown1bc);
        const float *first = context().faded(&target->unknown1c4);
        if (*first > 0.99999f)
            continue;
        Solver00f9ab50 *solver = static_cast<FadeModel00f9ab50 *>(model)->solver;
        SolverSide00fb8a60 &side = i == 0 ? solver->side1944 : solver->side18d8;
        side.kind64 = 1;
        side.weight8 = 1.0f;
        side.kind68 = 3;
        side.weightc = 1.0f;
        side.value0 = *first;
        side.value4 = *second;
    }
}
