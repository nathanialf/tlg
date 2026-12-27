/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5ae8.h"

/* derived name: six scales by the object's index (1, 1/4, 1/8, 1, 1/3, 1/5;
 * generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
extern const float D_15cf210[6];
const float D_15cf210[6] = {
#include "gen/D_15cf210.inc"
};

/* derived names: slot 7 of the vtable at 0x16b5ae8 (its pointer at
 * 0x16b5b30) and, through the thunk FUN_01396d40 (this - 0x38, the body
 * inlined), slot 0 of the base at +0x38: the view's scale set when there
 * is a view, then the constants' values from the object's fields, the
 * constants marked changed; returns 1. */
// NONMATCHING: the values and the block handed back to itself (`vmovups` load
// and store of +0x160, 0x1396fc6) are the base's (round 2206C: 48/58 with the
// null test in a setter of another file, so that it arrives at the link: the
// count read before the test, 0x1396e94, the view and the count again in the
// taken arm). With the test here the arm is dropped: the arm and the values
// both take the addresses of the count and the index, GVN splits the null
// edge for them and the link folds it. Left with the setter: the order of the
// arm's loads (the base has +0xdc first and +0xd8 last, 0x1396eb0 and
// 0x1396eca).
int Object016b5ae8::FUN_01396e90(Context013984e0 *context)
{
    if (View013984e0 *view = context->view)
        view->scale = Float4(1.0f / sceneNum, D_15cf210[dir8symmetry], tileRatio.x, tileRatio.y);
    Constants01376390 *constants = context->view->constants;
    FrameValues01376390 &values = constants->frame.values;
    const int frames = stillNum + 1;
    values.counts.count = sceneNum;
    values.counts.frames = frames < 0 ? 0 : frames;
    values.counts.index = dir8symmetry;
    values.counts.unknownc = unknown94;
    values.vector = Float4A(orientTime, orientTimeRange, velocityA, velocityARange);
    values.vector20 = Float4(velocityB, velocityBRange, stillInt, stillIntRange);
    values.vector30 = Float4(stillTime, stillTimeRange, 0.0f, 0.0f);
    values.vector40 = Float4(unknown7c, unknown80, unknown8c, 0.0f);
    constants->setFrame(values);
    return 1;
}
