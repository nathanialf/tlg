/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bd3b0.h"

/* FUN_00df1030: the held references at +0xc0, +0x30 and +0x60, the
 * entries' and the sets' references, then the rest in the base's order (the
 * two sets of six side by side) */
void Object016bd3b0::releaseResources()
{
    constants70.buffer.reset();
    shared30.reset();
    shared60.reset();
    for (int i = 0; i < 16; ++i) {
        Target00df1e80 &target = targets[i];
        releaseAndClear(target.texture);
        releaseAndClear(target.view);
        releaseAndClear(target.access);
    }
    for (int i = 0; i < 5; ++i) {
        Set016bd3b0 &set = sets[i];
        releaseAndClear(set.texture);
        releaseAndClear(set.access8);
        releaseAndClear(set.access10);
        releaseAndClear(set.access18);
        releaseAndClear(set.access20);
        releaseAndClear(set.access28);
        releaseAndClear(set.access30);
        releaseAndClear(set.access38);
        releaseAndClear(set.access40);
        releaseAndClear(set.access48);
        releaseAndClear(set.access50);
        releaseAndClear(set.access58);
        releaseAndClear(set.access60);
        releaseAndClear(set.access68);
        releaseAndClear(set.access70);
        releaseAndClear(set.access78);
        releaseAndClear(set.access80);
    }
    releaseAndClear(readback);
    releaseAndClear(shared618);
    releaseAndClear(shared608);
    releaseAndClear(shared610);
    constants620.buffer.reset();
    releaseAndClear(sharedA[0]);
    releaseAndClear(sharedB[0]);
    releaseAndClear(sharedA[1]);
    releaseAndClear(sharedB[1]);
    releaseAndClear(sharedA[2]);
    releaseAndClear(sharedB[2]);
    releaseAndClear(sharedA[3]);
    releaseAndClear(sharedB[3]);
    releaseAndClear(sharedA[4]);
    releaseAndClear(sharedB[4]);
    releaseAndClear(sharedA[5]);
    releaseAndClear(sharedB[5]);
    releaseAndClear(shared658);
    releaseAndClear(shared650);
}
