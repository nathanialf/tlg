/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object013b3a80.h"

/* FUN_00cff810: the game's four modules closed (+0xf90, +0xfa0, +0xf98,
 * +0xfa8, in that order), each pointer cleared after */
void Object013b3a80::slot19()
{
    closeModule(renderModule);
    renderModule = 0;
    closeModule(physicsModule);
    physicsModule = 0;
    closeModule(soundModule);
    soundModule = 0;
    closeModule(gameModule);
    gameModule = 0;
}

/* FUN_00cff9f0: the game's update: the keys held handed to the input, the
 * keys pressed taken from the ring in order, then, under the module pool's
 * mutex, each given-back module whose users count was already below zero
 * closed and taken out of the pool (the others counted down), and slot 11 of
 * the task manager */
void Object013b3a80::slot16()
{
    if (unknown1f8)
        paused = 0;
    input.pressedCount = 0;
    memcpy(input.keys, keys.held, sizeof(input.keys));
    int count = 0;
    while (keys.read < keys.write)
        input.pressed[count++] = keys.ring[keys.read++ % 0x100];
    input.pressedCount = count;

    Pool00cb5ce0 *pool = modules;
    pool->mutex.lock();
    for (int i = 0; i < int(pool->freed.size()); ++i) {
        ModuleHandle00cb57e0 *handle = pool->freed.at(i);
        if (handle->users-- < 0) {
            closeModule(handle);
            pool->freed.removeAt(i);
            --i;
        }
    }
    pool->mutex.unlock();
    tasks->slot11();
}
