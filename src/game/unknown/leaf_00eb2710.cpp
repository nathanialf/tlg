/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016be8d0.h"

/* derived names: the physics record at +0x268 of the object the pointer at
 * 0x5a8dbc0 holds: the lock at +0x70 taken around a change to its worlds */
struct Record00eb2710 { /* derived name */
    u8 unknown0[0x70];
    Lock059458a4 lock; /* +0x70 */
};

struct Physics05a8dbc0_370 { /* derived name */
    u8 unknown0[0x1030];
    hknpMaterialLibrary *materials; /* +0x1030 */
};

struct Physics05a8dbc0 { /* derived name */
    u8 unknown0[0x268];
    Record00eb2710 *record268; /* +0x268 */
    u8 unknown270[0x100];
    Physics05a8dbc0_370 *unknown370; /* +0x370 */
};

extern Physics05a8dbc0 *D_5a8dbc0;

/* derived names: the object's material brought in line with its description:
 * a material made from the description's name, frictions and restitution
 * (each the upper half of its float, 0xeb2576 to 0xeb258d) goes, under the
 * physics record's lock, over the object's entry of the library, or into a new
 * one when it has none yet. Called by FUN_00ea83b0 and FUN_00ea8450. */
void FUN_00eb2500(Object016be8d0 *object, Desc00ea83b0 *desc) /* derived name */
{
    hknpMaterial material;
    material.name = desc->name.string();
    material.isExclusive = 1;
    material.flags = desc->restitution > 0.0f ? hknpMaterial::ENABLE_RESTITUTION : 0;
    material.dynamicFriction.setReal(desc->dynamicFriction);
    material.staticFriction.setReal(desc->staticFriction);
    material.restitution.setReal(desc->restitution);
    material.frictionCombinePolicy = hknpMaterial::COMBINE_AVG;
    material.restitutionCombinePolicy = hknpMaterial::COMBINE_AVG;
    Record00eb2710 *record = D_5a8dbc0->record268;
    hknpMaterialLibrary *materials = D_5a8dbc0->unknown370->materials;
    record->lock.lock();
    if (object->materialId.value != 0xffff)
        materials->FUN_00077a60(object->materialId, material);
    else
        object->materialId = materials->FUN_000776a0(material);
    record->lock.unlock();
}

Object016be8d0::~Object016be8d0()
{
    if (materialId.value != 0xffff) {
        Record00eb2710 *record = D_5a8dbc0->record268;
        record->lock.lock();
        D_5a8dbc0->unknown370->materials->FUN_00077c70(materialId);
        record->lock.unlock();
    }
}
