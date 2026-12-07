/* src/include/tlg_hks_marker.h: the collector's marking functions as they
 * share it (GarbageCollector.cpp's, the file their assertions name): the
 * record of an object being traversed, and
 * the functions that call each other across it (leaf_00dc4c50.cpp,
 * leaf_00dc48c0.cpp, leaf_00dc50f0.cpp). */
#ifndef TLG_HKS_MARKER_H
#define TLG_HKS_MARKER_H

#include "tlg_hks_metatable.h"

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
void FUN_00dc4d60(HksCollector *marker, HksTable *table, HksMarkFrame *frame, size_t depth);
void FUN_00dc50f0(HksCollector *marker, HksObject *value, HksMarkFrame *frame, size_t depth);
void FUN_00dc48c0(HksCollector *marker, HksObject value, HksMarkFrame *frame, size_t depth);
void FUN_00dc5930(HksCollector *marker, HksStruct *structure, HksMarkFrame *frame, size_t depth);
void FUN_00dc2de0(HksCollector *marker, HksMarkFrame *frame);
void FUN_00dc4c50(HksCollector *marker, lua_State *thread, HksMarkFrame *parent, size_t depth);
void FUN_00dc5600(HksCollector *marker, void *metatable, HksMarkFrame *parent, size_t depth);
void FUN_00dc56f0(HksCollector *marker, HksClosure *closure, HksMarkFrame *frame, size_t depth);
int FUN_00dc57d0(HksProto *proto);

void FUN_00dc54b0(HksCollector *marker, lua_State *thread, HksMarkThreadFrame *frame, size_t depth);
void FUN_00dc5ca0(HksCollector *marker, HksTable *table, HksMarkTableFrame *record, size_t depth);
void FUN_00dc5f70(HksCollector *marker, HksTable *table, HksMarkFrame *frame, size_t depth);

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

/* derived name: a C function marked and traversed under a record of its
 * own: its upvalues from the last (the record counts them down), its name
 * and its environment */
static inline void markCClosure(HksCollector *marker, HksCClosure *closure, HksMarkFrame *parent,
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
    const int remaining = marker->remaining - marker->weights.markObject;
    if (remaining < marker->floor)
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
