/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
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

/* derived name: the volumes no marker of the animation names any longer let go and taken out of the
 * table (0x72c680 to 0x72c9a1 in FUN_0072c040, its one caller) */
static void removeUnmarkedVolumes(Table0072d130 &volumes, const CharacterAnimationExt *animation,
                                  unsigned count) /* derived name */
{
    NamedObjects0072cf70 objects(volumes);
    for (objects.advance(); objects.current(); objects.advance()) {
        unsigned i = 0;
        for (; i < count; ++i)
            if (objects.currentName() == animation->markers.at(i).get()->eventArg)
                break;
        if (i == count) {
            FUN_00c57220(static_cast<Object016b85e0 *>(objects.current()->get()));
            volumes.remove(objects.currentName().index, objects.currentName().index);
        }
    }
}

/* derived name: the volumes the animation's markers ask for: the settings gathered by name where their
 * number changed, the volumes no marker names any longer taken out, and one made at its joint for
 * each marker "Volume" whose name has a setting and no volume yet
 * NONMATCHING: 930 instructions for 939, 3871 bytes for 3887, 883 of them in the base's order
 * (round 2772F, in a mini). Left: the shifts of a setting's second and third name stand ahead of the
 * first raise (0x72c54d to 0x72c57c), the shift of the setting's number stands behind the second
 * raise (0x72c177), the marker's kind does not keep its register over the first loop (0x72c220 to
 * 0x72c5e2), stack slots. */
void Object016ac7c8::FUN_0072c040(Start00774760 *step) /* derived name */
{
    const CharacterAnimationExt *animation = step->animation;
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
    const unsigned count = animation->markers.size();
    removeUnmarkedVolumes(namedObjects, animation, count);
    for (unsigned i = 0; i < count; ++i) {
        const Object016b7c98 *marker = animation->markers.at(i).get();
        if (!(marker->marker == kind))
            continue;
        Entry01366fb0 *setting = volumeSettings.find(marker->eventArg.index);
        if (!setting || namedObjects.find(marker->eventArg.index))
            continue;
        const s16 index = step->skeleton.jointIndex(setting->value.joint);
        if (index < 0)
            continue;
        Joint0148a5e0 *joint = step->skeleton.model->joints.at(index).get();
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
