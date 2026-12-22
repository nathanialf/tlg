/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cd1b0.h"

extern Type00503fb0 *D_5821c10; /* derived name: TricoParticleSimulatorNormal's type */
extern Type00503fb0 *D_5821208; /* derived name: ParticleRenderObjectInformation's */
extern Type00503fb0 *D_58207c0; /* derived name: TricoWindNormal's */

// The walk's end flagged and null selected on it (`mov sil, 1` in the loop, `xor` on each match, `cmovne`
// to null) is selnull-01's (tools/patches/llvm-3.7.1-selnull-01-bool-phi-select-null-first.patch, D98).
/* derived name: copies the simulator's settings when there is one and the
 * caller asks for it, and what its three information objects say */
void FUN_013803d0(Object016cd1b0 *self, Object016b1640 *source, int copy) /* derived name */
{
    if (!source || !copy)
        return;
    self->vector0 = source->vector0;
    self->acceleration = source->acceleration;
    self->speedCoff = source->speedCoff;
    self->scaleCoff[0] = source->scaleCoff[0];
    self->scaleCoff[1] = source->scaleCoff[1];
    self->scaleLowInit[0] = source->scaleLowInit[0];
    self->scaleLowInit[1] = source->scaleLowInit[1];
    self->instanceScaleCoff[0] = source->instanceScaleCoff[0];
    self->instanceScaleCoff[1] = source->instanceScaleCoff[1];
    self->instanceScaleOffsetResistance[0] = source->instanceScaleOffsetResistance[0];
    self->instanceScaleOffsetResistance[1] = source->instanceScaleOffsetResistance[1];
    self->motion = source->motion;
    self->unknownd0 = static_cast<Object016b5860 *>(source->child48)->unknown2c != 0;
    Class137ba70 *render = source->child50;
    Object016ccce8 *mode =
        render && render->isKindOf(D_5821208) ? static_cast<Object016ccce8 *>(render) : 0;
    self->mode = mode;
    self->unknownd4 = mode->particleType == 3 ? 2 : mode->particleType > 1;
    self->unknownd8 = mode->particleType == 4;
    Class137ba70 *place = source->child40;
    if (place && place->isKindOf(D_58207c0)) {
        TricoWindNormal *wind = static_cast<TricoWindNormal *>(place);
        self->windRotate = wind->windRotate;
        self->windScale = wind->windScale;
        self->unknowndc = wind->windType;
    } else {
        self->unknowndc = 0;
    }
}

// The walk's end flagged and null selected on it (`mov sil, 1` in the loop, `xor` on each match, `cmovne`
// to null) is selnull-01's (tools/patches/llvm-3.7.1-selnull-01-bool-phi-select-null-first.patch, D98).
/* derived name: slot 5 of the vtable at 0x16cd1b0: the settings taken again
 * from the object held at +0x18, when it is a simulator */
void Object016cd1b0::FUN_01380880()
{
    Object016b9108 *source = Object016cc450::unknown8.get();
    FUN_013803d0(
        this, source && source->isKindOf(D_5821c10) ? static_cast<Object016b1640 *>(source) : 0, 1);
    unknownf0 = motion.unknown10;
}
