/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object00cff810.h"

/* derived name: the object's four modules closed (+0xf90, +0xfa0, +0xf98,
 * +0xfa8, in that order), each pointer cleared after */
void FUN_00cff810(Object00cff810 *self)
{
    closeModule(self->moduleF90);
    self->moduleF90 = 0;
    closeModule(self->moduleFA0);
    self->moduleFA0 = 0;
    closeModule(self->moduleF98);
    self->moduleF98 = 0;
    closeModule(self->moduleFA8);
    self->moduleFA8 = 0;
}

/* derived name: the object's update: the state kept as the previous one,
 * the queued values taken in order, then, under the module pool's mutex,
 * each given-back module whose users count was already below zero closed
 * and taken out of the pool (the others counted down), and slot 11 of the
 * object at +0x50 */
// NONMATCHING: 122/126, 490 bytes both: in the removal the base reads the pool's block into rax and widens the
// index into rcx (`mov ecx, ebx; lea rdi, [rax + rcx*8]`), here the other way round (registers only)
void FUN_00cff9f0(Object00cff810 *self)
{
    if (self->unknown1f8)
        self->unknown1c0 = 0;
    self->valueCount = 0;
    memcpy(self->previous, self->current, sizeof(self->previous));
    int count = 0;
    while (self->ringRead < self->ringWrite)
        self->values[count++] = self->ring[self->ringRead++ % 0x100];
    self->valueCount = count;

    Pool00cb5ce0 *pool = self->modules;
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
    self->unknown50->slot11();
}
