/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object002359b0.h"
#include "tlg_game_object00ace100.h"
#include "tlg_game_object016a7978.h"

extern const Type00503fb0 *D_57d49c0; /* derived name: SimpleAi2Ext's type (leaf_00236cb0.cpp) */

/* derived names: the owner's state reset: the Light under the node at
 * +0xf0 and the Light under that switched off, the component at +0x108
 * marked, FUN_00230b40 run, the SimpleAi2Ext object the name at +0x28
 * names handed to FUN_00230ed0 (null when there is none) when there is a
 * name, then the three names emptied and the fields and references after
 * them cleared */
void FUN_002307d0(Object016a7978 *self) /* derived name */
{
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
    FUN_00230b40(self);
    if (self->srcAi2ExtName.index)
        FUN_00230ed0(self, findNamed<Object002359b0>(self->srcAi2ExtName, D_57d49c0));
    self->srcBoneName = Name();
    self->srcAi2ExtName = Name();
    self->targetEntName = Name();
    self->isStartEffect = 0;
    self->sleepEffectElapsedTime = -1.0f;
    self->isAimComplete = 0;
    self->aimCompleteRatio = 0.0f;
    self->forceFieldElapsedTime = 0.0f;
    self->forceFieldSetIdx = 0;
    self->srcElectricityLocatorExt.clear();
    self->elctShakeElapsedTime = 0.0f;
    self->query40.reset();
}
