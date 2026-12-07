/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_00dc6090: a value pushed on the collector's stack of values to
 * traverse, the stack's room doubled (32 values at first) when it is full:
 * a new block (kind 25) asked for until there is one, the memory error
 * raised each time there is none, the values copied and the old block
 * freed. derived name */
// NONMATCHING: 487 bytes for 487, 3 lines of 122 differ single-unit by an aligned diff (match_check counts
// 17/122: its count is by position and the build's extra load is at instruction 16; round 926E, 4
// compiles; the object is the same at every commit since, round 1392E): one class, the retry loop's
// rotation. The base's allocation block is the loop's header, entered by a jump, with its own schedule (the
// manager's load, the two zeros, the size, the user data's load, the call); this build rotates the loop on the
// header's exit to the assertion (LoopRotation.cpp: the header is an exiting block), the two copies of the
// call are merged again by the code generator and the manager's first load stays before the loop. Measured
// (a throwaway diagnostic, not saved): with the assertion's failure not leaving the loop in the unit's stage
// the loop is not rotated and that block is the base's instruction for instruction. Lead: what keeps the
// header from being an exiting block in the unit's stage (cookbook 17980; every site of the memory error,
// sixteen functions, has the base's unrotated form).
void FUN_00dc6090(HksCollector *collector, const HksObject *value)
{
    const size_t room = collector->valueCapacity;
    if (collector->valueCount == room) {
        const size_t capacity = room ? room * 2 : 32;
        HksObject *old = collector->values;
        while (!(collector->values = static_cast<HksObject *>(
                     allocateBlock(collector->memory, capacity * sizeof(HksObject), 25))))
            raiseMemoryError(collector->state);
        if (old) {
            memcpy(collector->values, old, collector->valueCount * sizeof(HksObject));
            freeBlock(collector->state, old, collector->valueCapacity * sizeof(HksObject), 25);
        }
        collector->valueCapacity = capacity;
    }
    collector->values[collector->valueCount] = *value;
    ++collector->valueCount;
}

/* FUN_00dc6280: a table pushed on the collector's stack of tables, the
 * stack's room doubled (8 tables at first) when it is full, as the stack of
 * values (kind 26). derived name */
// NONMATCHING: 487 bytes for 487, 3 lines of 119 differ single-unit by an aligned diff (match_check's count
// by position 17/119; round 926E, 4 compiles): FUN_00dc6090's residual, the
// retry loop rotated in this build and not in the base (cookbook 17980).
void FUN_00dc6280(HksCollector *collector, HksTable *table)
{
    const size_t room = collector->tableCapacity;
    if (collector->tableCount == room) {
        const size_t capacity = room ? room * 2 : 8;
        HksTable **old = collector->tables;
        while (!(collector->tables = static_cast<HksTable **>(
                     allocateBlock(collector->memory, capacity * sizeof(HksTable *), 26))))
            raiseMemoryError(collector->state);
        if (old) {
            memcpy(collector->tables, old, collector->tableCount * sizeof(HksTable *));
            freeBlock(collector->state, old, collector->tableCapacity * sizeof(HksTable *), 26);
        }
        collector->tableCapacity = capacity;
    }
    collector->tables[collector->tableCount] = table;
    ++collector->tableCount;
}
