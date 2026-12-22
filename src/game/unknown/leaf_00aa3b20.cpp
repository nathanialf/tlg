/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00aa3b20: whole module 4469 bytes against 3388: the build inlines NameTable<Entry0138e430, 64>::clear (twice) and NameTable<Entry01347f20, 256>::clear into the tables' destructors where the base calls FUN_0138e430 and FUN_01347f20 (the residual of leaf_00293bf0.cpp's draft); the rest not yet compared. */
#include "tlg_game_object016b2d80.h"

/* 0xaa3600: no object of interest, nothing gazed at, the two arrays given
 * room for 256, the 256 members at +0xf0 made and the one at +0x1e60 reset */
Object016b2d80::Object016b2d80(const Name &name)
    : Object016b9108(name), isInterestSwitching(0), isGazeSwitching(0),
      currentInterestElapsedTime(0.0f), currentGazeElapsedTime(0.0f),
      currentInterestElapsedFrameCnt(0), currentGazeElapsedFlameCnt(0), gazeSpeed(0.0f),
      overwriteGazeSpeed(-1.0f), overwriteGazeSpeedTime(-1.0f), overwriteGazeSpeedElapsedTime(0.0f),
      gazeIsComplete(0), gazeIsRoughComplete(0), eyeGazeIsComplete(0), overwriteInflateLevel(-1.0f),
      isIntrActExec(0), isSpActExec(0), membersf0(0), unknown118(-1.0f), unknown1980(0),
      intrObjPredictionPos(0.0f, 0.0f, 0.0f, 0.0f), isEyePenetration(0)
{
    interestObjects.reset();
    referencesf8.reset();
    membersf0 = new Member013455b0[256];
    member1e60.reset();
}

/* derived name: the complete destructor: the records at +0xf0 deleted
 * first and the pointer cleared, then the members released, last first, then
 * Object016b9108's destructor in line (its two names). FUN_00aa4860 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b2d80::~Object016b2d80()
{
    if (membersf0) {
        delete[] membersf0;
        membersf0 = 0;
    }
}
