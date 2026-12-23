/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_job00d680b0.h"

/* derived names: under the spin lock at +0x38 of the record at +0x98 of the
 * object the pointer at 0x57c9390 holds, calls slot 3 of the object at +0x48
 * of the object the pointer at 0x5938c40 holds with the record's pointer at
 * +0x28 and 1, then gives back the record's second lock at +0x130, taken
 * elsewhere. FUN_0069d360 calls slot 4 with the same pointer. The classes,
 * the slot's second parameter and return type are not traced. */
struct Member057c9390_98_28; /* derived name */

class Member05938c40_48 /* derived name */
{
  public:
    virtual void slot0();                                         /* derived name; not traced */
    virtual void slot1();                                         /* derived name; not traced */
    virtual void slot2();                                         /* derived name; not traced */
    virtual void slot3(Member057c9390_98_28 *value, int unknown); /* derived name; not traced */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x48];
    Member05938c40_48 *unknown48; /* +0x48 */
};

extern Object05938c40 *D_5938c40;

struct Member057c9390_98 { /* derived name */
    u8 unknown0[0x28];
    Member057c9390_98_28 *unknown28; /* +0x28 */
    u8 unknown30[0x8];
    Lock059458a4 lock38; /* +0x38 */
    u8 unknown3c[0xf4];
    Lock059458a4 lock130; /* +0x130 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x98];
    Member057c9390_98 *unknown98; /* +0x98 */
};

extern Object057c9390 *D_57c9390;

void FUN_01337210() /* derived name */
{
    Member057c9390_98 *record = D_57c9390->unknown98;
    record->lock38.lock();
    D_5938c40->unknown48->slot3(record->unknown28, 1);
    record->lock130.unlock();
    record->lock38.unlock();
}

/* derived name: the object the pointer at 0x5835fb0 holds, seen from here: the
 * eight bytes at +0x2c0 it gives the job (0x1337471), not traced */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c0];
    u64 unknown2c0; /* +0x2c0 */
};

extern Object05835fb0 *D_5835fb0;

void FUN_0069d360(JobTask00d680b0 *task); /* derived name; leaf_0069d360.cpp */

/* derived name: under the record's lock at +0x38, a job (flags 0) that runs
 * FUN_0069d360, given the eight bytes at +0x2c0 of the object at 0x5835fb0
 * and 1; the task is the base class itself (0x133748f, its vptr before its
 * zero: a derived task has the zero first, 95 sites) */
// NONMATCHING: 443 bytes for 447, 81/113 by position, 106/110 aligned, with leaf_00d6b750.cpp in the module. Left:
// (1) `mov edx, -1` for FUN_00d6b750's unread second argument (0x13374e1), dropped at the link here;
// (2) the clear of the descriptor's group and +0x18, one 16-byte store where the base has the group's eight
// bytes (0x1337461), until FUN_00d680b0 has a body in the module (then the descriptor does not escape);
// (3) the release's -1 in edx, the base's ecx (0x13374b7 to 0x13374c1, leaf_00ce5af0.cpp's class)
void FUN_01337360() /* derived name */
{
    Member057c9390_98 *record = D_57c9390->unknown98;
    record->lock38.lock();
    JobDescriptor00d680b0 descriptor(FUN_0069d360);
    descriptor.unknown18 = D_5835fb0->unknown2c0;
    descriptor.unknown20 = 1;
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    JobTask00d680b0 *task = new (job->space()) JobTask00d680b0;
    job->attach(task);
    job->release();
    record->lock38.unlock();
}
