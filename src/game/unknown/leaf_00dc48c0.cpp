/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_marker.h"

/* FUN_00dc48c0: a value marked by its type tag: a string (4) unless it is
 * fixed, a table (5, FUN_00dc4d60), a thread (8, FUN_00dc4c50), and under a
 * record of the value's own a userdata (7: its environment and its
 * metatable), a script function (9, FUN_00dc56f0 from -2), a C function
 * (10: its upvalues from the last, its name and its environment) and a
 * structure (12, FUN_00dc5930); the step suspended when its work runs out
 * or the levels run deep. derived name */
void FUN_00dc48c0(HksCollector *marker, HksObject value, HksMarkFrame *parent, size_t depth)
{
    switch (value.type & 0xf) {
    case 4: {
        HksString *string = static_cast<HksString *>(value.value.pointer);
        if (static_cast<s64>(string->lengthAndFlags) < 0)
            break;
        const u64 flags = markOf(string);
        markOf(string) = flags | 1;
        if (flags & 1)
            break;
        const int remaining = marker->remaining - marker->weights.markObject;
        if (remaining < marker->floor)
            FUN_00dc2de0(marker, parent);
        else
            marker->remaining = remaining;
        break;
    }
    case 5:
        FUN_00dc4d60(marker, value.value.table, parent, depth);
        break;
    case 7: {
        HksUserdata *userdata = static_cast<HksUserdata *>(value.value.pointer);
        if (markOf(userdata) & 1)
            break;
        HksMarkFrame frame;
        frame.parent = parent;
        frame.type = 7;
        frame.object = userdata;
        markOf(userdata) |= 1;
        marker->remaining -= marker->weights.markObject;
        if (userdata->environment)
            FUN_00dc4d60(marker, static_cast<HksTable *>(userdata->environment), &frame, depth - 1);
        if (marker->remaining < marker->floor)
            FUN_00dc2de0(marker, &frame);
        if (depth >= 301)
            FUN_00dc2de0(marker, &frame);
        FUN_00dc5600(marker, userdata->metatable, &frame, depth);
        break;
    }
    case 8:
        FUN_00dc4c50(marker, static_cast<lua_State *>(value.value.pointer), parent, depth);
        break;
    case 9: {
        HksClosure *closure = static_cast<HksClosure *>(value.value.pointer);
        if (markOf(closure) & 1)
            break;
        HksMarkFrame frame;
        frame.parent = parent;
        frame.type = 9;
        frame.object = closure;
        frame.state = -2;
        markOf(closure) |= 1;
        const int remaining = marker->remaining - marker->weights.markObject;
        if (remaining < marker->floor)
            FUN_00dc2de0(marker, &frame);
        else
            marker->remaining = remaining;
        if (depth >= 301)
            FUN_00dc2de0(marker, &frame);
        FUN_00dc56f0(marker, closure, &frame, depth);
        break;
    }
    case 10:
        markCClosure(marker, static_cast<HksCClosure *>(value.value.pointer), parent, depth);
        break;
    case 12: {
        HksStruct *structure = value.value.structure;
        if (markOf(structure) & 1)
            break;
        HksMarkFrame frame;
        frame.parent = parent;
        frame.type = 12;
        frame.object = structure;
        frame.state = 0;
        markOf(structure) |= 1;
        const int remaining = marker->remaining - marker->weights.markObject;
        if (remaining < marker->floor)
            FUN_00dc2de0(marker, &frame);
        else
            marker->remaining = remaining;
        if (depth >= 301)
            FUN_00dc2de0(marker, &frame);
        FUN_00dc5930(marker, structure, &frame, depth);
        break;
    }
    }
}
