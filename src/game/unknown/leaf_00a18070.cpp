/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00a17f20: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a18070: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a184a0: the creation lock's wait loop, as the others here. */
/* NONMATCHING FUN_00a181f0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ce208.h"
#include "tlg_game_object016ce240.h"

/* derived names: the game progress's breakable records at +0xa0
 * (tlg_game_object016ce208.h) are used under its spin lock at +0x30c (the
 * script functions reach the game progress from the save record, +0x108 of
 * the object the pointer at 0x57c9390 holds: 0x1b3f41, 0x1b405a).
 * FUN_00a18070 finds the states of a record by its Name's index, null when
 * no record has it; FUN_00a17f20 hands a Name and a state to the records'
 * FUN_00a174c0, FUN_00a181f0 a Name and a status to their addStatus. */

/* the value and the id are Names: SetBreakableState (FUN_001b3e80) passes
 * the Names of its two string arguments */
void Object016ce240::FUN_00a17f20(const Name &value, const Name &id) /* derived name */
{
    lock30c.lock();
    GameProgress_Breakable.get()->FUN_00a174c0(value, id);
    lock30c.unlock();
}

const Array05943280<Name> *Object016ce240::FUN_00a18070(const Name &id) /* derived name */
{
    lock30c.lock();
    const Array05943280<Name> *value = 0;
    Object016ce208 *table = GameProgress_Breakable.get();
    for (unsigned i = 0; i < table->array28.size(); ++i) {
        Record016ce208 *record = table->array28.at(i);
        if (record->name == id) {
            value = &record->states;
            break;
        }
    }
    lock30c.unlock();
    return value;
}

/* SetBreakableStatus's (FUN_001b41c0): the Name and the status handed to the
 * table's addStatus, held in line, under the lock */
void Object016ce240::FUN_00a181f0(const Name &value, const Name &status) /* derived name */
{
    lock30c.lock();
    GameProgress_Breakable.get()->addStatus(value, status);
    lock30c.unlock();
}

/* whether a record of the Name has the status among its statuses, under the
 * lock (`cmp [rax+0x24], edx`, then the statuses at +0x40 with their count
 * at +0x48 searched; a record without it does not end the walk). The
 * script function FUN_001b4310 asks it; 1 or 0 (`mov ebx, 1`, the caller
 * tests the int, 0x1b4446). */
int Object016ce240::FUN_00a184a0(const Name &value, const Name &status) /* derived name */
{
    lock30c.lock();
    int found = 0;
    Object016ce208 *table = GameProgress_Breakable.get();
    for (unsigned i = 0; i < table->array28.size(); ++i) {
        Record016ce208 *record = table->array28.at(i);
        if (record->name == value && record->statuses.indexOf(status) >= 0) {
            found = 1;
            break;
        }
    }
    lock30c.unlock();
    return found;
}
