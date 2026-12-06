/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_module00cb57e0.h"

/* derived name: what the object's pointer at +0x50 holds: slot 11 ends
 * the object's update (0xcff9f0) */
class Object00cff9f0_50 /* derived name */
{
  public:
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name */
};

/* derived names: the object whose four open modules FUN_00cff810 closes
 * and whose update FUN_00cff9f0 is: a 1 KiB state copied each update from
 * +0x13b0 to +0x220, the values queued in the 256-entry ring at +0xfb0
 * (read and write counts at +0x17b0 and +0x17b4) taken into the array at
 * +0x620 (their count at +0xe20) */
struct Object00cff810 { /* derived name */
    u8 unknown0[0x50];
    Object00cff9f0_50 *unknown50; /* +0x50 */
    u8 unknown58[0xd8 - 0x58];
    Pool00cb5ce0 *modules; /* +0xd8 */
    u8 unknownE0[0x1c0 - 0xe0];
    int unknown1c0; /* +0x1c0: cleared each update when +0x1f8 is set */
    u8 unknown1c4[0x1f8 - 0x1c4];
    int unknown1f8; /* +0x1f8 */
    u8 unknown1fc[0x220 - 0x1fc];
    u8 previous[0x400]; /* +0x220 */
    int values[0x200];  /* +0x620 */
    int valueCount;     /* +0xe20 */
    u8 unknownE24[0xf90 - 0xe24];
    ModuleHandle00cb57e0 *moduleF90; /* +0xf90 */
    ModuleHandle00cb57e0 *moduleF98; /* +0xf98 */
    ModuleHandle00cb57e0 *moduleFA0; /* +0xfa0 */
    ModuleHandle00cb57e0 *moduleFA8; /* +0xfa8 */
    int ring[0x100];                 /* +0xfb0 */
    u8 current[0x400];               /* +0x13b0 */
    int ringRead;                    /* +0x17b0 */
    int ringWrite;                   /* +0x17b4 */
};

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
