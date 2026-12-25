/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_record00204260.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_57c9b08; /* derived name: the "DebugGeometry" type */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */

extern const char D_15c03d8[3]; /* derived name: the format of a hexadecimal number */

/* derived name: the game's kind of a script value by its type (3 a string),
 * read out of line (leaf_00c91140.cpp); the link inlines it here (0x2051cf to
 * 0x2051e7: the two functions' types, the range, then the string's) */
int scriptKind(int type);

/* derived name: an argument's string, null past the frame's top */
static inline const char *toString(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* derived name: a geometry's trace under a key, null when there is none. In
 * line at both sites that ask for one (0x205000 to 0x205025 and 0x20543a to
 * 0x20545a): the key is read ahead of the table's address, and what is found
 * is done with ahead of the test on it. INFERRED: that it is a function of
 * its own here. The camera asks the same of the same table in the function
 * itself (FUN_0063a7c0, 0x63a960 to 0x63a989); written so in both arms, the
 * failure's -1 is loaded ahead of the test at 0x205016, where the base goes
 * to the arm that pushes false with nothing loaded */
static inline Record00204260 *findTrace(Object016a76f8 *geometry, const char *key)
{
    void *trace;
    return geometry->table.find(key, &trace) ? static_cast<Record00204260 *>(trace) : 0;
}

/* derived name: a trace's record. The colours are parameters by value: both
 * are read behind the last argument's number and kept over the allocation
 * (0x2052c8 to 0x2052db). INFERRED: that a function of its own makes it */
static inline Record00204260 *makeTrace(int flags, int capacity, Object016b9108 *object, u32 colour,
                                        u32 secondColour)
{
    return new Record00204260(flags, capacity, object, colour, secondColour);
}

/* "Tracker_Add": a trace of the node the third argument names, put under the
 * fourth; the count of the values pushed stays as it is where an argument is
 * missing or of another kind. INFERRED: that it is a function of its own, as
 * the camera editor's "AddVolume" is (FUN_00618dc0): its colours stand in the
 * frame ahead of the traces found (0x205270 and 0x205262 beside 0x205007).
 * INFERRED: that it sets the count itself. With the count returned, each
 * spelling of the last test differs from the base in Tracker_Exist's answer:
 * `>= 0` tests its two parts again and jumps twice (0x205450 to 0x205465),
 * `== -1` compares it with 1 (0x20545d), and `!= -1` leaves the arm that
 * pushes true behind the return (0x205463) */
inline void addTrace(lua_State *state, Object016a76f8 *geometry, int &results) /* derived name */
{
    if (argumentCount(state) < 8)
        return;
    const char *target = toString(state, 3);
    const char *key = toString(state, 4);
    Object016b85e0 *node = findNamed<Object016b85e0>(Name(Name::intern(target)), D_5939080);
    if (!node || scriptKind(typeOf(state, 5)) != 3 || scriptKind(typeOf(state, 6)) != 3)
        return;
    const char *first = toString(state, 5);
    const char *second = toString(state, 6);
    u32 colour;
    u32 secondColour;
    sscanf_s(first, D_15c03d8, &colour);
    sscanf_s(second, D_15c03d8, &secondColour);
    Record00204260 *trace =
        makeTrace(static_cast<int>(toNumber(state, 7)), static_cast<int>(toNumber(state, 8)), node,
                  colour, secondColour);
    if (!key)
        key = node->name.string();
    if (geometry->table.find(key, static_cast<void **>(0)))
        geometry->table.remove(key);
    geometry->table.add(key, trace);
    results = 0;
}

/* derived name: the script C function "DbgGeom_Command" (the name
 * FUN_001bd010's registration gives it, 0x1bd9ae). The first argument is the
 * command, the second names a "DebugGeometry"; the third is the key of one of
 * its traces:
 *   Tracker_Add    a trace of the node the third argument names, under the
 *                  fourth as its key or, without one, the node's own name:
 *                  the fifth and sixth its colours in hexadecimal, the
 *                  seventh its flags, the eighth the entries its rings hold;
 *                  one under the key already is taken out first
 *   Tracker_Del    the trace taken out
 *   Tracker_Exist  whether there is one
 *   Tracker_Color  its two colours
 * Returns what the command pushed and true, or false alone. */
int FUN_00204e00(lua_State *state)
{
    int results = -1; /* the values a command has pushed, -1 for a failure */
    if (argumentCount(state) > 0) {
        const char *command = toString(state, 1);
        Object016a76f8 *geometry =
            findNamed<Object016a76f8>(Name(Name::intern(toString(state, 2))), D_57c9b08);
        if (geometry) {
            if (strcmp(command, "Tracker_Add") == 0) {
                addTrace(state, geometry, results);
            } else if (strcmp(command, "Tracker_Del") == 0) {
                if (argumentCount(state) >= 3) {
                    const char *key = toString(state, 3);
                    geometry->table.remove(key);
                    results = 0;
                }
            } else if (strcmp(command, "Tracker_Exist") == 0) {
                if (argumentCount(state) >= 3)
                    results = findTrace(geometry, toString(state, 3)) ? 0 : -1;
            } else if (strcmp(command, "Tracker_Color") == 0) {
                if (argumentCount(state) >= 3) {
                    if (const Record00204260 *trace = findTrace(geometry, toString(state, 3))) {
                        pushInteger(state, trace->colour);
                        pushInteger(state, trace->secondColour);
                        results = 2;
                    }
                }
            }
        }
    }
    if (results != -1) {
        pushBoolean(state, true);
        return results + 1;
    }
    pushBoolean(state, false);
    return 1;
}
