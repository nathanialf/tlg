/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_namedobjects0072cf70.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_581cb60;          /* derived name: Volume's type (regs) */
void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* derived name: the volumes the animation's markers ask for: the settings gathered by name where their
 * number changed, the volumes no marker names any longer taken out, and one made at its joint for
 * each marker "Volume" whose name has a setting and no volume yet
 * NONMATCHING: 835 instructions for 939, 3501 bytes for 3887, 734 of them in the base's order
 * (round 2768F, in a mini). Left: the walk that takes volumes out has one place fewer (0x72c850 to
 * 0x72c86a), the shifts of a setting's second and third name stand ahead of the first raise
 * (0x72c54d to 0x72c57c), the number of names is not kept over the first loop (0x72c0a5), the
 * thread's mark is reached by a call (0x72cbff, 0x72cea8), registers. */
void Object016ac7c8::FUN_0072c040(Start00774760 *step) /* derived name */
{
    const Group00790150 *group = step->group;
    const Name kind("Volume", false);
    const unsigned settings = MarkerVolumeNames.size();
    if (settings != volumeSettings.size()) {
        volumeSettings.clear();
        for (unsigned i = 0; i < settings; ++i)
            volumeSettings.setCopy<const VolumeSetting0072c040 &>(
                MarkerVolumeNames.at(i),
                VolumeSetting0072c040(MarkerVolumeNames.at(i), MarkerVolumeAttachJointNames.at(i),
                                      MarkerVolumeFilters.at(i), MarkerVolumeSizes.at(i),
                                      MarkerVolumeOffsets.at(i)));
    }
    const unsigned count = group->members.size();
    {
        NamedObjects0072cf70 objects(namedObjects);
        for (objects.advance(); objects.current(); objects.advance()) {
            unsigned i = 0;
            for (; i < count; ++i)
                if (objects.currentName() == group->members.at(i)->eventArg)
                    break;
            if (i == count) {
                FUN_00c57220(static_cast<Object016b85e0 *>(objects.current()->get()));
                namedObjects.remove(objects.currentName().index, objects.currentName().index);
            }
        }
    }
    for (unsigned i = 0; i < count; ++i) {
        const Member00790150 *marker = group->members.at(i);
        if (!(marker->name == kind))
            continue;
        Entry01366fb0 *setting = volumeSettings.find(marker->eventArg.index);
        if (!setting || namedObjects.find(marker->eventArg.index))
            continue;
        const s16 index = step->skeleton.jointIndex(setting->value.joint);
        if (index < 0)
            continue;
        Joint0148a5e0 *joint = step->skeleton.model->joints.at(index);
        const AtomicRef0045c470<Object016aed28> volume(
            static_cast<Object016aed28 *>(FUN_00cbc5a0(D_5945a38, D_581cb60, Name(), 0)));
        volume->slot35(volume->slot34() | 4);
        FUN_00c55dd0(volume.get(), joint, 0);
        namedObjects.setCopy<const AtomicRef0045c470<Object016aed28> &>(marker->eventArg, volume);
        volume->slot25(setting->value.filter);
        volume->slot26(setting->value.name);
        volume->setPosition(setting->value.position.floats());
        volume->setScale(setting->value.scale.floats());
    }
}
