/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object002359b0.h"
#include "tlg_game_object00ace100.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a7978.h"

extern Type00503fb0 *D_581b260; /* derived name: ElectricityLocator's type (func_001bd010.cpp) */
void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */

/* derived names: the pulse started from a bone's node at a target: the
 * emblem's locator put under the world's root unless it is under one, the
 * node's ElectricityLocator taken (nothing more when it has none), the
 * emblem's lights switched off and the hit's component marked, as
 * FUN_002307d0 does, FUN_00230ed0 and FUN_00230b40 run, then the three names
 * taken from the objects, the effect marked as started and the aim's fields
 * and query set back */
void FUN_002355d0(Object016a7978 *self, Object002359b0 *source, Object016b85e0 *bone,
                  Object016b9108 *target) /* derived name */
{
    if (!source || !bone || !target)
        return;
    Object016b85e0 *locator = static_cast<Object016b85e0 *>(self->emblemLocator.get());
    if (!(locator->unknown24 & 1))
        FUN_00c55dd0(locator, D_5938c40->world.get(), 0);
    self->srcElectricityLocatorExt.set(bone->component(D_581b260));
    if (!self->srcElectricityLocatorExt.get())
        return;
    if (self->emblemEffect.get()) {
        if (Object016b85e0 *light = FUN_00c57870(self->emblemEffect.get(), D_593a6c0, 0)) {
            static_cast<Object00ace100 *>(light)->switchOn(0);
            if (Object016b85e0 *inner = FUN_00c57870(light, D_593a6c0, 0))
                static_cast<Object00ace100 *>(inner)->switchOn(0);
        }
        self->isEnableEmblemEffect = 0;
    }
    if (GameObjectExt *component = self->pulseHitGameObj.get())
        component->flags5c |= 1;
    self->isEnablePulseHitGameObj = 0;
    FUN_00230ed0(self, source);
    FUN_00230b40(self);
    self->srcBoneName = bone->name;
    self->srcAi2ExtName = source->name;
    self->targetEntName = target->name;
    self->isStartEffect = 1;
    self->isAimComplete = 0;
    self->aimCompleteRatio = 0.0f;
    self->query40.reset();
}
