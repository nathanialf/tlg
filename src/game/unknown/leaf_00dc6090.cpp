/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* derived names: the collector (leaf_00dc4c50.cpp's HksMarker, tlg_hks.h's
 * HksCollector) as its two stacks read it: the thread it raises an error on
 * at +0x48, the memory manager at +0x58, the stack of values to traverse
 * from +0x78 (values, count, room) and the stack of tables from +0x90
 * (tables, room, count) */
struct HksGray00dc6090 { /* derived name */
    u8 unknown0[0x48];
    lua_State *state; /* +0x48 */
    u8 unknown50[0x8];
    HksGlobal *memory; /* +0x58, the global state's head */
    u8 unknown60[0x18];
    HksObject *values;    /* +0x78 */
    size_t valueCount;    /* +0x80 */
    size_t valueCapacity; /* +0x88 */
    HksTable **tables;    /* +0x90 */
    size_t tableCapacity; /* +0x98 */
    size_t tableCount;    /* +0xa0 */
};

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
void FUN_00dc6090(void *gray, const HksObject *value)
{
    HksGray00dc6090 *g = static_cast<HksGray00dc6090 *>(gray);
    const size_t room = g->valueCapacity;
    if (g->valueCount == room) {
        const size_t capacity = room ? room * 2 : 32;
        HksObject *old = g->values;
        while (!(g->values = static_cast<HksObject *>(
                     allocateBlock(g->memory, capacity * sizeof(HksObject), 25))))
            raiseMemoryError(g->state);
        if (old) {
            memcpy(g->values, old, g->valueCount * sizeof(HksObject));
            freeBlock(g->state, old, g->valueCapacity * sizeof(HksObject), 25);
        }
        g->valueCapacity = capacity;
    }
    g->values[g->valueCount] = *value;
    ++g->valueCount;
}

/* FUN_00dc6280: a table pushed on the collector's stack of tables, the
 * stack's room doubled (8 tables at first) when it is full, as the stack of
 * values (kind 26). derived name */
// NONMATCHING: 487 bytes for 487, 3 lines of 119 differ single-unit by an aligned diff (match_check's count
// by position 17/119; round 926E, 4 compiles): FUN_00dc6090's residual, the
// retry loop rotated in this build and not in the base (cookbook 17980).
void FUN_00dc6280(void *gray, HksTable *table)
{
    HksGray00dc6090 *g = static_cast<HksGray00dc6090 *>(gray);
    const size_t room = g->tableCapacity;
    if (g->tableCount == room) {
        const size_t capacity = room ? room * 2 : 8;
        HksTable **old = g->tables;
        while (!(g->tables = static_cast<HksTable **>(
                     allocateBlock(g->memory, capacity * sizeof(HksTable *), 26))))
            raiseMemoryError(g->state);
        if (old) {
            memcpy(g->tables, old, g->tableCount * sizeof(HksTable *));
            freeBlock(g->state, old, g->tableCapacity * sizeof(HksTable *), 26);
        }
        g->tableCapacity = capacity;
    }
    g->tables[g->tableCount] = table;
    ++g->tableCount;
}
