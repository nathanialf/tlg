/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016b2d80.h"

extern Type00503fb0 *D_57cb390; /* derived name: "Ai2VolumeObject"'s */

/* 0xaa4880: the eight objects of interest and gaze let go, the state from
 * "isInterestSwitching" to "overwriteInflateLevel" and the names put back,
 * the records, the objects and the tables emptied (their blocks kept) and
 * the query at +0x1e60 reset. Then the volume each of the two names at
 * +0x110 and +0x114 names is marked for its owner's leaving slot (4 in its
 * state bits, 0xaa5494 and 0xaa5544) and the name dropped. */
// NONMATCHING: 3,829 bytes against 3,349 (rounds 2394S, a mini of 306 units). Two divergences:
// 1. 0xaa51d4: the base calls NameTable<Entry01347f20, 256>::clear() (FUN_01347f20), as at its two other
// sites; here the unit takes it in line. With the call every instruction from 0xaa4880 to 0xaa5426 is the
// base's and the function is 3,360 bytes.
// 2. 0xaa5427 and 0xaa54d2: the base makes each name's address once (`lea r12`) ahead of the type's test and
// reads, drops and clears the name through it, the index read again on every way (0xaa549c, 0xaa554c); here
// the address is formed at each access and the index kept over the look-up. FUN_00b4c750's divergence.
void Object016b2d80::FUN_00aa4880()
{
    held28.clear();
    held30.clear();
    held38.clear();
    held40.clear();
    held48.clear();
    held50.clear();
    held58.clear();
    held60.clear();
    isInterestSwitching = 0;
    isGazeSwitching = 0;
    currentInterestElapsedTime = 0.0f;
    currentGazeElapsedTime = 0.0f;
    currentInterestElapsedFrameCnt = 0;
    currentGazeElapsedFlameCnt = 0;
    gazeSpeed = 0.0f;
    overwriteGazeSpeed = -1.0f;
    overwriteGazeSpeedTime = -1.0f;
    overwriteGazeSpeedElapsedTime = 0.0f;
    gazeIsComplete = 0;
    gazeIsRoughComplete = 0;
    eyeGazeIsComplete = 0;
    overwriteInflateLevel = -1.0f;
    actionEntityName = Name();
    gazeEntityName = Name();
    acceptIntrObjName = Name();
    isIntrActExec = 0;
    isSpActExec = 0;
    suspendTargetName = Name();
    records1de0.removeAll();
    isEyePenetration = 0;
    debugInterestObjectName = Name();
    debugGazeObjectName = Name();
    interestObjects.removeAll();
    entries120.clear();
    lists940.clear();
    entries1160.clear();
    tables1988.clear();
    tables1ba8.clear();
    referencesf8.removeAll();
    member1e60.reset();
    if (Object016a7ea8 *volume = findNamed<Object016a7ea8>(name110, D_57cb390))
        volume->flags288 |= 4;
    name110.release();
    if (Object016a7ea8 *volume = findNamed<Object016a7ea8>(name114, D_57cb390))
        volume->flags288 |= 4;
    name114.release();
    unknown118 = 0.0f;
}
