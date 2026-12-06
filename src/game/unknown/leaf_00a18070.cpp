/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00a17f20: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a18070: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a184a0: the creation lock's wait loop, as the others here. */
/* NONMATCHING FUN_00a181f0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ce208.h"

/* derived names: an object whose table of breakable records at +0xa0
 * (tlg_game_object016ce208.h) is used under its spin lock at +0x30c (both
 * reached from the object at +0x38 of the one at +0x108 of the one the
 * pointer at 0x57c9390 holds: 0x1b3f41, 0x1b405a). FUN_00a18070 finds the
 * states of a record by its Name's index, null when no record has it;
 * FUN_00a17f20 hands a Name and a state to the table's FUN_00a174c0,
 * FUN_00a181f0 a Name and a status to its addStatus. The classes are not
 * traced otherwise. */
struct Value00a18070; /* derived name */

struct Object00a18070 { /* derived name */
    u8 unknown0[0xa0];
    Object016ce208 *table; /* +0xa0 */
    u8 unknowna8[0x264];
    Lock059458a4 lock; /* +0x30c */
};

/* the value and the id are Names: SetBreakableState (FUN_001b3e80) passes
 * the Names of its two string arguments */
void FUN_00a17f20(Object00a18070 *self, const Name &value, const Name &id) /* derived name */
{
    self->lock.lock();
    self->table->FUN_00a174c0(value, id);
    self->lock.unlock();
}

Value00a18070 *FUN_00a18070(Object00a18070 *self, const int &id) /* derived name */
{
    self->lock.lock();
    Value00a18070 *value = 0;
    Object016ce208 *table = self->table;
    for (unsigned i = 0; i < table->array28.size(); ++i) {
        Record016ce208 *record = static_cast<Record016ce208 *>(table->array28.at(i).get());
        if (record->name.index == id) {
            value = reinterpret_cast<Value00a18070 *>(&record->states);
            break;
        }
    }
    self->lock.unlock();
    return value;
}

/* SetBreakableStatus's (FUN_001b41c0): the Name and the status handed to the
 * table's addStatus, held in line, under the lock */
void FUN_00a181f0(Object00a18070 *self, const Name &value, const Name &status) /* derived name */
{
    self->lock.lock();
    self->table->addStatus(value, status);
    self->lock.unlock();
}

/* whether a record of the Name has the status among its statuses, under the
 * lock (`cmp [rax+0x24], edx`, then the statuses at +0x40 with their count
 * at +0x48 searched; a record without it does not end the walk). The
 * script function FUN_001b4310 asks it; 1 or 0 (`mov ebx, 1`, the caller
 * tests the int, 0x1b4446). */
int FUN_00a184a0(Object00a18070 *self, const Name &value, const Name &status) /* derived name */
{
    self->lock.lock();
    int found = 0;
    Object016ce208 *table = self->table;
    for (unsigned i = 0; i < table->array28.size(); ++i) {
        Record016ce208 *record = static_cast<Record016ce208 *>(table->array28.at(i).get());
        if (record->name == value && record->statuses.indexOf(status) >= 0) {
            found = 1;
            break;
        }
    }
    self->lock.unlock();
    return found;
}
