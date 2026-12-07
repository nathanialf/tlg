/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_marker.h"

extern const char D_15bc6f7[38];  /* "newNumElements <= currentNumAllocated" */
extern const char D_15bc6e9[14];  /* "pushWeakTable" */
extern const char D_15bc71d[79];  /* the weak stack's message */
extern const char D_15bc492[118]; /* GarbageCollector.cpp's path */

/* FUN_00dc4c50: a thread marked and traversed: its name marked, the thread
 * linked last in the collector's list of marked threads, then its contents
 * (FUN_00dc54b0) under a record of type 8 that starts at its open upvalues.
 * derived name */
void FUN_00dc4c50(HksCollector *marker, lua_State *thread, HksMarkFrame *parent, size_t depth)
{
    if (markOf(thread) & 1)
        return;
    HksMarkThreadFrame frame;
    frame.parent = parent;
    frame.type = 8;
    frame.object = thread;
    frame.state = 0;
    frame.upvalue = thread->openUpvalues;
    markOf(thread) |= 1;
    marker->remaining -= marker->weights.markObject;
    if (HksString *name = thread->name) {
        markString(name);
        marker->remaining -= marker->weights.markObject;
    }
    thread->nextThread = 0;
    if (marker->firstThread)
        marker->lastThread->nextThread = thread;
    else
        marker->firstThread = thread;
    marker->lastThread = thread;
    if (marker->remaining < marker->floor)
        FUN_00dc2de0(marker, &frame);
    if (depth >= 301)
        FUN_00dc2de0(marker, &frame);
    FUN_00dc54b0(marker, thread, &frame, depth);
}

/* FUN_00dc54b0: a thread's contents traversed from where its record
 * stopped: its open upvalues (0), its globals' table (1), for the main
 * thread the registry (2) and the structure types (3), then the
 * collector's other thread (5). derived name */
void FUN_00dc54b0(HksCollector *marker, lua_State *thread, HksMarkThreadFrame *frame, size_t depth)
{
    switch (frame->state) {
    case 0:
        for (HksUpvalue *upvalue = frame->upvalue; upvalue;
             frame->upvalue = upvalue = upvalue->next) {
            markOf(upvalue) |= 1;
            marker->remaining -= marker->weights.markObject;
            FUN_00dc50f0(marker, upvalue->value, frame, depth - 2);
        }
        frame->state = 1;
    case 1:
        frame->state = 2;
        FUN_00dc4d60(marker, thread->globalTable.value.table, frame, depth - 1);
    case 2:
        if (thread->global->mainThread != thread)
            break;
        frame->state = 3;
        FUN_00dc4d60(marker, thread->global->registry.value.table, frame, depth - 1);
    case 3:
        frame->state = 4;
        FUN_00dc4d60(marker, thread->global->structureTypes, frame, depth - 1);
    case 4:
        frame->state = 5;
    case 5:
        if (marker->finalizer)
            FUN_00dc4c50(marker, marker->finalizer, frame, depth);
    }
}

/* derived name: a metatable that is a structure (the word's low bit set)
 * marked and traversed one level down under a record of type 12
 * (FUN_00dc5930), unless it is marked already; the step suspended when its
 * work runs out or the levels run deep (FUN_00dc5600's and FUN_00dc5930's) */
static inline void markStructureMetatable(HksCollector *marker, void *metatable,
                                          HksMarkFrame *parent, size_t depth)
{
    HksStruct *structure = reinterpret_cast<HksStruct *>(reinterpret_cast<u64>(metatable) & ~1ul);
    if (markOf(structure) & 1)
        return;
    HksMarkFrame frame;
    frame.parent = parent;
    frame.type = 12;
    frame.object = structure;
    frame.state = 0;
    markOf(structure) |= 1;
    --depth;
    const int remaining = marker->remaining - marker->weights.markObject;
    if (remaining < marker->floor)
        FUN_00dc2de0(marker, &frame);
    else
        marker->remaining = remaining;
    if (depth >= 301)
        FUN_00dc2de0(marker, &frame);
    FUN_00dc5930(marker, structure, &frame, depth);
}

/* FUN_00dc5600: a metatable marked and traversed: a table's (FUN_00dc4d60),
 * or with the word's low bit set a structure's. derived name */
void FUN_00dc5600(HksCollector *marker, void *metatable, HksMarkFrame *parent, size_t depth)
{
    if (!metatable)
        return;
    if (!(reinterpret_cast<u64>(metatable) & 1)) {
        FUN_00dc4d60(marker, static_cast<HksTable *>(metatable), parent, depth - 1);
        return;
    }
    markStructureMetatable(marker, metatable, parent, depth);
}

/* pushWeakTable (the name from its assertion message), inlined: a weak
 * table and its weakness pushed on the collector's stack of weak tables:
 * the count and the room read, the count raised, then checked against the
 * room */
static inline void pushWeakTable(HksCollector *marker, HksTable *table, unsigned mode)
{
    const int count = marker->weakTableCount;
    const int capacity = marker->weakTableCapacity;
    marker->weakTableCount = count + 1;
    if (!(count + 1 <= capacity)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x31ba78ea, D_15bc6f7, D_15bc6e9, D_15bc71d, D_15bc492, 1169);
        __builtin_trap();
    }
    HksWeakTableEntry &entry = marker->weakTables[count];
    entry.table = table;
    entry.mode = mode;
}

/* FUN_00dc4d60: a table marked and traversed under a record of type 5 that
 * carries its weakness: a weak table pushed on the collector's stack, the
 * table marked, its metatable traversed (FUN_00dc5600's body), the step
 * suspended when its work runs out or the levels run deep, then its
 * contents (FUN_00dc5ca0 for a weak one, FUN_00dc5f70). derived name */
void FUN_00dc4d60(HksCollector *marker, HksTable *table, HksMarkFrame *parent, size_t depth)
{
    if (markOf(table) & 1)
        return;
    const unsigned mode = getTableWeakness(marker->state, table);
    HksMarkTableFrame record;
    HksMarkFrame &frame = record.frame;
    frame.parent = parent;
    frame.type = 5;
    frame.object = table;
    frame.arrayIndex = 0;
    frame.nodeIndex = 0;
    record.mode = mode;
    if (mode)
        pushWeakTable(marker, table, mode);
    markOf(table) |= 1;
    if (void *metatable = table->metatable) {
        if (!(reinterpret_cast<u64>(metatable) & 1))
            FUN_00dc4d60(marker, static_cast<HksTable *>(metatable), &frame, depth - 1);
        else
            markStructureMetatable(marker, metatable, &frame, depth);
    }
    const int remaining = marker->remaining - marker->weights.markObject;
    if (remaining < marker->floor)
        FUN_00dc2de0(marker, &frame);
    else
        marker->remaining = remaining;
    if (depth >= 301)
        FUN_00dc2de0(marker, &frame);
    if (mode)
        FUN_00dc5ca0(marker, table, &record, depth - 1);
    else
        FUN_00dc5f70(marker, table, &frame, depth);
}

/* derived name: the type tag byte of a structure's word, as it is stored
 * (the byte of its block's first word; tlg_hks.h's structureWord) */
static inline u8 structureTag(const HksStruct *structure, size_t index)
{
    return reinterpret_cast<const u8 *>(structure->words)[index / 8 * 64 + index % 8];
}

/* FUN_00dc5930: a structure's named slots traversed from where its record
 * stopped, each by its kind (the slot's word at +0xc): a value with its
 * type tag (0, marked unless the tag byte is 0), the metatable (1,
 * FUN_00dc5600), a table (2, unless null). derived name */
void FUN_00dc5930(HksCollector *marker, HksStruct *structure, HksMarkFrame *frame, size_t depth)
{
    const HksStructurePrototype *type = structure->type;
    const size_t count = type->slotCount;
    for (unsigned i = frame->arrayIndex; i < count; ++i) {
        const HksStructSlot &slot = type->slots[i];
        switch (slot.internal) {
        case 0: {
            const size_t index = slot.index;
            if (const u8 tag = structureTag(structure, index)) {
                HksObject value;
                value.type = tag & 0xf;
                value.value.pointer = reinterpret_cast<void *>(structure->words[index]);
                FUN_00dc48c0(marker, value, frame, depth - 1);
            }
            break;
        }
        case 1: {
            void *metatable = structure->metatable;
            if (!metatable)
                break;
            if (!(reinterpret_cast<u64>(metatable) & 1))
                FUN_00dc4d60(marker, static_cast<HksTable *>(metatable), frame, depth - 1);
            else
                markStructureMetatable(marker, metatable, frame, depth);
            break;
        }
        case 2:
            if (HksTable *table = reinterpret_cast<HksTable *>(structure->words[slot.index]))
                FUN_00dc4d60(marker, table, frame, depth - 1);
            break;
        }
        frame->arrayIndex = i + 1;
    }
}

/* FUN_00dc56f0: a script function's contents traversed from where its
 * record stopped: its environment (-2), then its upvalues from the last
 * (the record counts them down) and its code with the code's strings
 * (FUN_00dc57d0). derived name */
void FUN_00dc56f0(HksCollector *marker, HksClosure *closure, HksMarkFrame *frame, size_t depth)
{
    switch (frame->state) {
    case -2:
        frame->state = -1;
        if (closure->environment)
            FUN_00dc4d60(marker, static_cast<HksTable *>(closure->environment), frame, depth - 1);
    case -1:
        frame->state = closure->proto->upvalueCount;
    }
    const int count = frame->state;
    HksUpvalue **slot = &closure->upvalues[count];
    for (int n = 0; n < count; ++n) {
        frame->state = count - 1 - n;
        if (HksUpvalue *upvalue = *--slot) {
            markOf(upvalue) |= 1;
            marker->remaining -= marker->weights.markObject;
            FUN_00dc50f0(marker, upvalue->value, frame, depth - 2);
        }
    }
    HksProto *proto = closure->proto;
    if (!(markOf(proto) & 1))
        marker->remaining -= FUN_00dc57d0(proto) * marker->weights.markObject;
}

/* FUN_00dc5f70: a table's values traversed from where its record stopped:
 * the array part, then each node of the hash part that holds a value, its
 * key and its value. derived name */
// NONMATCHING: 279 bytes for 279, 68/83 single-unit (round 911E, 2 compiles): every instruction is the base's
// but for two registers of the array part's loop: the base keeps the index in r12d and the value's offset
// (`shl 4; or 8`) in rbx, this build the other way round (the padding before the second loop follows). The
// same with the index stepped in the loop's header or in its body. Lead: not derived (the order the two
// ranges are assigned in; no dump made).
void FUN_00dc5f70(HksCollector *marker, HksTable *table, HksMarkFrame *frame, size_t depth)
{
    const unsigned arraySize = table->arraySize;
    for (unsigned i = frame->arrayIndex; i < arraySize; ++i) {
        FUN_00dc48c0(marker, table->array[i], frame, depth - 1);
        frame->arrayIndex = i + 1;
    }
    const unsigned mask = table->mask;
    unsigned i = frame->nodeIndex;
    for (HksNode *node = table->nodes + i; i < mask + 1; ++node) {
        if (node->value.type & 0xf) {
            FUN_00dc48c0(marker, node->key, frame, depth - 1);
            FUN_00dc48c0(marker, node->value, frame, depth - 1);
        }
        frame->nodeIndex = ++i;
    }
}

/* FUN_00dc5ca0: a weak table's values traversed from where its record
 * stopped, as FUN_00dc5f70 does a table's, the weak side's values marked
 * only when they are strings (Lua's traversetable). derived name */
// NONMATCHING: 623 bytes for 719, 66/207 single-unit (round 965E, 2 compiles): the array part is the base's
// (an int weakness flag gives its spilled `mode & 1`). Residual, the hash part: the base unswitches its loop
// four ways (weak keys, then weak values in each) and keeps the mask in [rbp-0x40], `and edx, 2; test edx, edx`
// unfolded (the and used past its block); this build leaves the weak-values test inside the plain-keys copy
// (96 bytes short) and folds the test (`test dl, 2`). Lead: what makes LoopUnswitch's size quota admit the
// fourth copy (the loop body's IR size, or the weak-values test on the hash part as its own value).
void FUN_00dc5ca0(HksCollector *marker, HksTable *table, HksMarkTableFrame *record, size_t depth)
{
    HksMarkFrame *frame = &record->frame;
    const unsigned mode = record->mode;
    const int weakValues = mode & 1;
    const unsigned arraySize = table->arraySize;
    for (unsigned i = frame->arrayIndex; i < arraySize; ++i) {
        if (!weakValues || (table->array[i].type & 0xf) == 4)
            FUN_00dc48c0(marker, table->array[i], frame, depth - 1);
        frame->arrayIndex = i + 1;
    }
    const int weakKeys = mode & 2;
    const unsigned mask = table->mask;
    unsigned i = frame->nodeIndex;
    for (HksNode *node = table->nodes + i; i < mask + 1; ++node) {
        if (node->value.type & 0xf) {
            if (!weakKeys || (node->key.type & 0xf) == 4)
                FUN_00dc48c0(marker, node->key, frame, depth - 1);
            if (!weakValues || (node->value.type & 0xf) == 4)
                FUN_00dc48c0(marker, node->value, frame, depth - 1);
        }
        frame->nodeIndex = ++i;
    }
}
