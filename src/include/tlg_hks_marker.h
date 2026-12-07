/* src/include/tlg_hks_marker.h: the collector's marking functions as they
 * share it (GarbageCollector.cpp's, the file their assertions name): the
 * collector as they read it, the record of an object being traversed, and
 * the functions that call each other across it (leaf_00dc4c50.cpp,
 * leaf_00dc48c0.cpp, leaf_00dc50f0.cpp). */
#ifndef TLG_HKS_MARKER_H
#define TLG_HKS_MARKER_H

#include "tlg_hks_metatable.h"

/* derived names: the collector as its marking functions read it. It is the
 * object tlg_hks.h calls HksCollector (the global state from +0x58: +0x20
 * is the weights' markObject); the fields join that struct when the shared
 * header is next opened. The work left in the step at +0x4 and the bound it
 * may not fall under at +0x0; a thread marked after the running one at
 * +0x50; the stack of the weak tables met at +0xa8 (its entries, count and
 * room); the list of the marked threads at +0xd0 (first) and +0xd8 (last) */
struct HksWeakTableEntry { /* derived name */
    unsigned mode;
    HksTable *table; /* +0x8 */
};

struct HksMarker { /* derived name */
    int limit;
    int remaining; /* +0x4 */
    u8 unknown8[0x18];
    int markObject; /* +0x20 */
    u8 unknown24[0x24];
    lua_State *state;     /* +0x48: HksCollector's */
    lua_State *unknown50; /* +0x50 */
    u8 unknown58[0x50];
    HksWeakTableEntry *weakTables; /* +0xa8 */
    int weakTableCount;            /* +0xb0 */
    int weakTableCapacity;         /* +0xb4 */
    u8 unknownb8[0x18];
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

/* derived name: a table's record, the record and the table's weakness at
 * +0x20 (1 weak values, 2 weak keys). The record a member, not a base: a
 * derived class's tail padding is an explicit byte array in its IR type,
 * which -fstack-protector-strong lays out next to the guard ahead of every
 * other record; the base keeps the structure's record there (FUN_00dc4d60) */
struct HksMarkTableFrame { /* derived name */
    HksMarkFrame frame;
    unsigned mode; /* +0x20 */
};

/* derived name: a thread's record, the open upvalue reached at +0x20 */
struct HksMarkThreadFrame : HksMarkFrame { /* derived name */
    HksUpvalue *upvalue;
};

/* derived names: the traversal of a table, of a value in a slot, of a value
 * and of a structure, and the step's suspension */
void FUN_00dc4d60(HksMarker *marker, HksTable *table, HksMarkFrame *frame, size_t depth);
void FUN_00dc50f0(HksMarker *marker, HksObject *value, HksMarkFrame *frame, size_t depth);
void FUN_00dc48c0(HksMarker *marker, HksObject value, HksMarkFrame *frame, size_t depth);
void FUN_00dc5930(HksMarker *marker, HksStruct *structure, HksMarkFrame *frame, size_t depth);
void FUN_00dc2de0(HksMarker *marker, HksMarkFrame *frame);
void FUN_00dc4c50(HksMarker *marker, lua_State *thread, HksMarkFrame *parent, size_t depth);
void FUN_00dc5600(HksMarker *marker, void *metatable, HksMarkFrame *parent, size_t depth);
void FUN_00dc56f0(HksMarker *marker, HksClosure *closure, HksMarkFrame *frame, size_t depth);
int FUN_00dc57d0(HksProto *proto);

void FUN_00dc54b0(HksMarker *marker, lua_State *thread, HksMarkThreadFrame *frame, size_t depth);
void FUN_00dc5ca0(HksMarker *marker, HksTable *table, HksMarkTableFrame *record, size_t depth);
void FUN_00dc5f70(HksMarker *marker, HksTable *table, HksMarkFrame *frame, size_t depth);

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

/* derived name: a C function marked and traversed under a record of its
 * own: its upvalues from the last (the record counts them down), its name
 * and its environment */
static inline void markCClosure(HksMarker *marker, HksCClosure *closure, HksMarkFrame *parent,
                                size_t depth)
{
    if (markOf(closure) & 1)
        return;
    const int upvalueCount = closure->upvalueCount;
    HksMarkFrame frame;
    frame.parent = parent;
    frame.type = 10;
    frame.object = closure;
    frame.state = upvalueCount;
    markOf(closure) |= 1;
    const int remaining = marker->remaining - marker->markObject;
    if (remaining < marker->limit)
        FUN_00dc2de0(marker, &frame);
    else
        marker->remaining = remaining;
    if (depth >= 301)
        FUN_00dc2de0(marker, &frame);
    for (unsigned i = frame.state; i != 0;) {
        frame.state = --i;
        FUN_00dc50f0(marker, &closure->upvalues[frame.state], &frame, depth - 1);
    }
    if (HksString *name = closure->name)
        markString(name);
    if (closure->environment)
        FUN_00dc4d60(marker, static_cast<HksTable *>(closure->environment), &frame, depth - 1);
}

#endif
