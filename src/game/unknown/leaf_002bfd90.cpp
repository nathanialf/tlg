/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ai2volumeentity.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object the constructor makes (the record
 * Object016a8110's creator leaves, leaf_002c0970.cpp) */
extern Type00503fb0 *D_57cb850;

/* derived name: the made object's class, one over the reference's (the
 * new pointer compared first after the exchange), with the making as its
 * own inline function (as Value00407ab0's, leaf_00407c50.cpp); not traced
 * otherwise */
struct Value002bfd90 : Object016b9108 {
    static Value002bfd90 *make()
    {
        return static_cast<Value002bfd90 *>(FUN_00cbc5a0(D_5945a38, D_57cb850, Name(), 0));
    }
};

/* derived name: the constructor: the base built from the name, the reference
 * and the two arrays empty, the reference set to an object of the type at
 * 0x57cb850 made under the empty name (mode 0), then bit 0 of the root's
 * flags set (Object016a9800's shape, leaf_00407c50.cpp) */
Ai2VolumeEntity::Ai2VolumeEntity(const Name &name) : Object016b85e0(name)
{
    Ai2VolumeSensors.set(Value002bfd90::make());
    flags16 |= 1;
}
