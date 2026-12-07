/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the collector as its marking functions read it. It is the
 * object tlg_hks.h calls HksCollector (the global state from +0x58: +0x20
 * is the weights' markObject); the fields join that struct when the shared
 * header is next opened. The work left in the step at +0x4 and the bound it
 * may not fall under at +0x0; a thread marked after the running one at
 * +0x50; the list of the marked threads at +0xd0 (first) and +0xd8 (last) */
struct HksMarker { /* derived name */
    int limit;
    int remaining; /* +0x4 */
    u8 unknown8[0x18];
    int markObject; /* +0x20 */
    u8 unknown24[0x2c];
    lua_State *unknown50; /* +0x50 */
    u8 unknown58[0x78];
    lua_State *firstThread; /* +0xd0 */
    lua_State *lastThread;  /* +0xd8 */
};

/* derived names: the record of an object being traversed, one per level,
 * linked to the level above: the object's type tag, the object and how far
 * its traversal went (what FUN_00dc2de0 is handed when the step's work
 * runs out or the levels run deep) */
struct HksMarkFrame { /* derived name */
    HksMarkFrame *parent;
    int type;
    void *object; /* +0x10 */

    union {
        int state;           /* +0x18 */
        unsigned arrayIndex; /* +0x18, a table's */
    };

    unsigned nodeIndex; /* +0x1c, a table's */
};

/* derived name: a weak table's record, the table's weakness at +0x20 (1
 * weak values, 2 weak keys) */
struct HksMarkTableFrame : HksMarkFrame { /* derived name */
    unsigned mode;
};

/* derived name: a thread's record, the open upvalue reached at +0x20 */
struct HksMarkThreadFrame : HksMarkFrame { /* derived name */
    HksUpvalue *upvalue;
};

/* derived names: the traversal of a table, of a value in a slot, of a value
 * and of a structure, and the step's suspension (their bodies not written) */
void FUN_00dc4d60(HksMarker *marker, HksTable *table, HksMarkFrame *frame, size_t depth);
void FUN_00dc50f0(HksMarker *marker, HksObject *value, HksMarkFrame *frame, size_t depth);
void FUN_00dc48c0(HksMarker *marker, HksObject value, HksMarkFrame *frame, size_t depth);
void FUN_00dc5930(HksMarker *marker, HksStruct *structure, HksMarkFrame *frame, size_t depth);
void FUN_00dc2de0(HksMarker *marker, HksMarkFrame *frame);
int FUN_00dc57d0(HksProto *proto);

void FUN_00dc54b0(HksMarker *marker, lua_State *thread, HksMarkThreadFrame *frame, size_t depth);

/* derived name: the collector's mark, the low bit of an object's head */
static inline u64 &markOf(void *object)
{
    return reinterpret_cast<HksGcObject *>(object)->flags;
}

/* derived name: a string marked unless it is fixed (leaf_00dc57d0.cpp) */
static inline void markString(HksString *string)
{
    if (static_cast<s64>(string->lengthAndFlags) >= 0)
        markOf(string) |= 1;
}

/* derived name: the next thread in the collector's list of marked threads,
 * the word at +0xb8 of the state (tlg_hks.h has no field for it yet) */
static inline lua_State *&nextMarkedThread(lua_State *thread)
{
    return *reinterpret_cast<lua_State **>(&thread->unknownb0[8]);
}

/* FUN_00dc4c50: a thread marked and traversed: its name marked, the thread
 * linked last in the collector's list of marked threads, then its contents
 * (FUN_00dc54b0) under a record of type 8 that starts at its open upvalues.
 * derived name */
void FUN_00dc4c50(HksMarker *marker, lua_State *thread, HksMarkFrame *parent, size_t depth)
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
    marker->remaining -= marker->markObject;
    if (HksString *name = thread->name) {
        markString(name);
        marker->remaining -= marker->markObject;
    }
    nextMarkedThread(thread) = 0;
    if (marker->firstThread)
        nextMarkedThread(marker->lastThread) = thread;
    else
        marker->firstThread = thread;
    marker->lastThread = thread;
    if (marker->remaining < marker->limit)
        FUN_00dc2de0(marker, &frame);
    if (depth >= 301)
        FUN_00dc2de0(marker, &frame);
    FUN_00dc54b0(marker, thread, &frame, depth);
}

/* FUN_00dc54b0: a thread's contents traversed from where its record
 * stopped: its open upvalues (0), its globals' table (1), for the main
 * thread the registry (2) and the structure types (3), then the
 * collector's other thread (5). derived name */
void FUN_00dc54b0(HksMarker *marker, lua_State *thread, HksMarkThreadFrame *frame, size_t depth)
{
    switch (frame->state) {
    case 0:
        for (HksUpvalue *upvalue = frame->upvalue; upvalue;
             frame->upvalue = upvalue = upvalue->next) {
            markOf(upvalue) |= 1;
            marker->remaining -= marker->markObject;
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
        if (marker->unknown50)
            FUN_00dc4c50(marker, marker->unknown50, frame, depth);
    }
}

/* derived name: a metatable that is a structure (the word's low bit set)
 * marked and traversed one level down under a record of type 12
 * (FUN_00dc5930), unless it is marked already; the step suspended when its
 * work runs out or the levels run deep (FUN_00dc5600's and FUN_00dc5930's) */
static inline void markStructureMetatable(HksMarker *marker, void *metatable, HksMarkFrame *parent,
                                          size_t depth)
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
    const int remaining = marker->remaining - marker->markObject;
    if (remaining < marker->limit)
        FUN_00dc2de0(marker, &frame);
    else
        marker->remaining = remaining;
    if (depth >= 301)
        FUN_00dc2de0(marker, &frame);
    FUN_00dc5930(marker, structure, &frame, depth);
}

/* FUN_00dc5600: a metatable marked and traversed: a table's (FUN_00dc4d60),
 * or with the word's low bit set a structure's. derived name */
void FUN_00dc5600(HksMarker *marker, void *metatable, HksMarkFrame *parent, size_t depth)
{
    if (!metatable)
        return;
    if (!(reinterpret_cast<u64>(metatable) & 1)) {
        FUN_00dc4d60(marker, static_cast<HksTable *>(metatable), parent, depth - 1);
        return;
    }
    markStructureMetatable(marker, metatable, parent, depth);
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
void FUN_00dc5930(HksMarker *marker, HksStruct *structure, HksMarkFrame *frame, size_t depth)
{
    const HksStructType *type = structure->type;
    const size_t count = type->slotCount;
    for (unsigned i = frame->arrayIndex; i < count; ++i) {
        const HksStructSlot &slot = type->slots[i];
        switch (slot.unknownC) {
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
// NONMATCHING: 223 bytes for 223, 49/68 single-unit (round 911E, 4 compiles): the two states, the calls and
// the code's marking are the base's. Residual, the upvalues' loop: the base's counter is the index itself
// (`dec ebx` before the loop, stored as it is, `dec ebx; cmp ebx, -1; jne` at 0xdc579e: an equality exit) and
// its slot pointer starts from the sign-extended count (`movsxd rax, ebx; lea r15, [rcx+rax*8+0x30]`); this
// build counts index + 1 (`lea eax, [rbx-1]` stored, `dec ebx; jg`) and extends index. Measured: indexing
// `upvalues[i]` with either loop form widens the counter to 64 bits (213 bytes); `slot = upvalues + count`
// with `i > 0; --i; --slot` at the top gives the base's pointer and `cmp ebx, 1; jg` (226 bytes). Lead: the
// loop's exit as IndVarSimplify can count it (the base's `!= -1` is its rewritten exit test), with the slot
// from the count.
void FUN_00dc56f0(HksMarker *marker, HksClosure *closure, HksMarkFrame *frame, size_t depth)
{
    switch (frame->state) {
    case -2:
        frame->state = -1;
        if (closure->environment)
            FUN_00dc4d60(marker, static_cast<HksTable *>(closure->environment), frame, depth - 1);
    case -1:
        frame->state = closure->proto->upvalueCount;
    }
    int i = frame->state - 1;
    for (HksUpvalue **slot = &closure->upvalues[i]; i >= 0; --i, --slot) {
        frame->state = i;
        if (HksUpvalue *upvalue = *slot) {
            markOf(upvalue) |= 1;
            marker->remaining -= marker->markObject;
            FUN_00dc50f0(marker, upvalue->value, frame, depth - 2);
        }
    }
    HksProto *proto = closure->proto;
    if (!(markOf(proto) & 1))
        marker->remaining -= FUN_00dc57d0(proto) * marker->markObject;
}

/* FUN_00dc5f70: a table's values traversed from where its record stopped:
 * the array part, then each node of the hash part that holds a value, its
 * key and its value. derived name */
// NONMATCHING: 279 bytes for 279, 68/83 single-unit (round 911E, 2 compiles): every instruction is the base's
// but for two registers of the array part's loop: the base keeps the index in r12d and the value's offset
// (`shl 4; or 8`) in rbx, this build the other way round (the padding before the second loop follows). The
// same with the index stepped in the loop's header or in its body. Lead: not derived (the order the two
// ranges are assigned in; no dump made).
void FUN_00dc5f70(HksMarker *marker, HksTable *table, HksMarkFrame *frame, size_t depth)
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
void FUN_00dc5ca0(HksMarker *marker, HksTable *table, HksMarkTableFrame *frame, size_t depth)
{
    const unsigned mode = frame->mode;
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
