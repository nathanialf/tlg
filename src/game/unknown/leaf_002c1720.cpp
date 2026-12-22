/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016a8110.h"

/* derived name: the complete destructor: FUN_002c1f50 called with the
 * object, then the members destroyed, the last first, then the base's
 * destructor FUN_00ab92c0 runs as a tail call. FUN_002c2560, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8110::~Object016a8110()
{
    FUN_002c1f50();
}

/* the name the first name is set to (func_00c64800.cpp) and the strings of
 * the other two */
extern Name D_59396f0;           /* derived name */
extern const char D_15637cc[30]; /* derived name */
extern const char D_15637ea[30]; /* derived name */

/* derived name: the constructor (its creator FUN_002c0970, leaf_002c0970.cpp):
 * the base in line, the members empty; then the three names set (the second
 * and third interned as references, `mov ecx, 1`), the two references
 * emptied, the reference at +0x28 set to a new object of links with room for
 * 1024, the fields of the warp and of the space check set, room made for one
 * impulse sensor and for five objects to check. */
Object016a8110::Object016a8110(const Name &name) : Object016c7cb8(name)
{
    unknown60 = 1;
    name64 = D_59396f0;
    name68 = Name(D_15637cc, true);
    name6c = Name(D_15637ea, true);
    unknown70 = 0;
    unknown80.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown90.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknowna0.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknownb0.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknownc0.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknownd0 = 0;
    held108.clear();
    held110.clear();
    held28.set(FUN_00c63220(0x400));
    pathSpaceCheckProcNumPerFrame = 0;
    unknown11c = 0;
    warpOccurred = 0;
    warpDistance = 1.0f;
    warpWaitFrame = 0;
    unknown130.set(0.0f, 0.0f, 0.0f, 0.0f);
    Ai2ImpulseSensor.clear(1);
    spaceCheckObjectSearchRange = 5.0f;
    Ai2SpaceCheckObjectData.clear(5);
}
