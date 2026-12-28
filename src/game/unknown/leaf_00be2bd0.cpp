/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_object016c7fb0.h"

/* derived names: an animation's record (tlg_game_object016c7fb0.h) made for a model, under the
 * animation's lock and only when it has its timing: FUN_00be2d30 makes the caller's record (the
 * caller at 0x5f1e4b passes one on its stack) and returns whether it did; FUN_00be2bd0 makes the
 * animation's own where slot 7 answers nonzero or the counter at +0x8c was zero (counted up), and
 * keeps the number of joints; FUN_00be2e80 makes the caller's for an object that may be no model:
 * the model of an object of the type "Model", else the object itself. */
void FUN_00be20b0(Object016c7fb0 *self, Record00be3040 *record,
                  Model0148a5e0 *model); /* derived name */
void FUN_00be2590(Object016c7fb0 *self, Record00be3040 *record,
                  Object016b9108 *object); /* derived name */

// NONMATCHING: greedy's assignment only: the constant 1 in r13 and the lock's address in r15, the base the other way
int FUN_00be2d30(Object016c7fb0 *self, Record00be3040 *record,
                 Model0148a5e0 *model) /* derived name */
{
    self->lock.lock();
    int done = 0;
    if (self->timing) {
        FUN_00be20b0(self, record, model);
        done = 1;
    }
    self->lock.unlock();
    return done;
}

int FUN_00be2e80(Object016c7fb0 *key, Record00be3040 *record,
                 Object016b9108 *object) /* derived name */
{
    if (object->isKindOfInLine(D_59453d8)) {
        Model0148a5e0 *model = FUN_00ca2f80(object);
        return model ? FUN_00be2d30(key, record, model) : 0;
    }
    key->lock.lock();
    int done = 0;
    if (key->timing) {
        FUN_00be2590(key, record, object);
        done = 1;
    }
    key->lock.unlock();
    return done;
}

void FUN_00be2bd0(Object016c7fb0 *self, Model0148a5e0 *model) /* derived name */
{
    self->lock.lock();
    if (self->slot7() || __sync_fetch_and_add(&self->unknown8c, 1) == 0) {
        if (self->timing) {
            const unsigned count = model->joints.size();
            FUN_00be20b0(self, &self->record50, model);
            self->unknown88 = count;
        }
    }
    self->lock.unlock();
}
