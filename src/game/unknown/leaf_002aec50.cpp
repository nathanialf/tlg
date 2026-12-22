/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7ea8.h"

/* the constructor of Ai2VolumeObject (tlg_game_object016a7ea8.h): bit 2 of
 * the node's flags set, every field as it is before a volume is read, room
 * made for ten types and ten entities */
Object016a7ea8::Object016a7ea8(const Name &name) : Object016b85e0(name)
{
    unknown24 |= 2;
    mode280 = 0;
    flags284 = 0;
    flags288 = 0;
    isRunning = 0;
    isIntersect = 0;
    isIgnore = 0;
    parentBoneAssetName = Name();
    Bone = 0;
    name298 = Name();
    name29c = Name();
    initialFunctionName = Name();
    isInitialFunctionCalled = 0;
    name2a0 = Name();
    stopUpdateTransform = 0;
    isInVolumeSubType_CheckTypes.clear(10);
    Entity.clear(10);
    state324 = 0;
    points340 = 0;
    count348 = 0;
    pathSpaceCheckNavMeshWidthFailure = 0;
    objects350.clear();
    values368.clear(0);
    shapeCastFilter = 0x4000000;
}

/* FUN_002aec50, the destructor (tlg_game_object016a7ea8.h): no body of its
 * own; the members' destructors run last first and the base's follows */
Object016a7ea8::~Object016a7ea8() {}

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* FUN_002afe60 (tlg_game_object016a7ea8.h): the event's object found as the
 * mode says, its entry copied and taken out of the array; when no other
 * entry is the object's and the volume has no name at +0x29c or the flag
 * 0x20, the entry is told under the name at +0x2b0 */
// NONMATCHING: 755 bytes for 771 in a mini with func_00cbb000.cpp and func_00503fb0.cpp (round 2118S): the
// registers and the frame are the base's with the node found as its registered class; left: (1) the flag's
// test (`mov eax, 0x80; and eax, [r15+0x24]` at 0x2afe8b, here `test byte [r15+0x24], 0x80`: the masked value
// has a second use there; the same at 0x2af9fb, 0x43a730, 0x45144a, 0xac14a1); (2) the entry's copy: the
// object's address formed before the first name's count is raised (`lea r8` at 0x2affb2)
void Object016a7ea8::FUN_002afe60(const Event002afe60 *event)
{
    if (!event || (unknown24 & 0x80))
        return;
    Object016b9108 *object;
    switch (mode280) {
    case 0:
    case 3:
        if (!event->holder)
            return;
        object = event->holder->object;
        break;
    case 1:
        object = findNamed<Object016b85e0>(event->name14, D_5939080);
        break;
    default:
        return;
    }
    if (!object)
        return;
    for (unsigned i = 0; i < entries268.size(); ++i) {
        if (entries268.at(i).second == object->name && entries268.at(i).object == object) {
            Entry entry = entries268.at(i);
            entries268.removeAt(i);
            for (unsigned j = 0; j < entries268.size(); ++j)
                if (entries268.at(j).second == object->name && entries268.at(j).object == object)
                    return;
            if (!name29c.index || (flags288 & 0x20))
                FUN_002af640(name2b0, &entry);
            return;
        }
    }
}
