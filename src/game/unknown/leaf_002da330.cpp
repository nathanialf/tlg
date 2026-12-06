/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_sensors002dab30.h"
#include "tlg_hks.h"

/* derived names: the script C function that gives a record an impulse
 * sensor over a soldier, the one "Ai2ImpulseSensorDelete" takes out again
 * (leaf_002dab30.cpp; the same two objects, tests and record): its third
 * and fourth arguments are read as numbers (FUN_00c8d380), its fifth and
 * sixth as names (FUN_00c91140), and the record's sensors (+0x238) are
 * given a sensor over the soldier (Sensors002dab30::add) unless one is
 * over it already; 1 is returned, 0 when the objects or the record are not
 * found. The C function's own name is unknown. */
struct ArgumentReader00c8c290 { /* derived name */

    /* a reader at an argument of the frame (0 the first), its index taken
     * from the top: the argument less the count of arguments */
    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

struct Record002dab30 : Object016b85e0 /* derived name */
{
    Sensors002dab30 *sensors; /* +0x238 */
};

class Object002dab30 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[4];
    Object016b85e0 *unknown28; /* +0x28: the node that holds it */
};

/* derived name: an object of the second type, a soldier (the type the
 * Soldier_ C functions test); its own members are not read here */
class Soldier002dab30 : public Object016b9108 /* derived name */
{
};

extern Type00503fb0 *D_5829020;       /* derived name: the first object's type */
extern Type00503fb0 *D_5939080;       /* derived name: the second object's type */
extern const Type00503fb0 *D_57cb848; /* derived name: the type looked up */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8d380(ArgumentReader00c8c290 *reader, float *value);            /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);              /* derived name */

// NONMATCHING: 345/420 in a probe unit with func_00503fb0.cpp, leaf_00cbc5a0.cpp and the two
// other units of the sensors (2045 bytes against 2043): the two names' releases read the index again
// before FUN_00d66e30, and the target and the record trade r12 and r13. With FUN_002bca80 written
// (leaf_002bc5b0.cpp) and FUN_00c91140's unit in a two-stage module of the units (round 956B) both
// releases load the index once and keep it, the base's form; that small module inlines
// FUN_002db990 (addUnique) where the base calls it, so it measures nothing else: the gate's module
// is the instrument. FUN_002bca80 and the append run on both paths, as in the base, since take()
// hands its reference back by value (no lifetime end of a local of its own in the call's block).
int FUN_002da330(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *target = 0;
    ArgumentReader00c8c290 reader(state);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&reader, &object);
    FUN_00c8c290(&second, &target);
    if (object && target && object->isKindOf(D_5829020) && target->isKindOf(D_5939080)) {
        Object002dab30 *holder = static_cast<Object002dab30 *>(object);
        Soldier002dab30 *soldier = static_cast<Soldier002dab30 *>(target);
        Object016b85e0 *owner = holder->unknown28;
        if (owner) {
            if (Record002dab30 *record =
                    static_cast<Record002dab30 *>(FUN_00c57870(owner, D_57cb848, 0))) {
                float unknown1 = 0.0f;
                float unknown2 = 0.0f;
                Name name1;
                Name name2;
                ArgumentReader00c8c290 third(state, 2);
                ArgumentReader00c8c290 fourth(state, 3);
                ArgumentReader00c8c290 fifth(state, 4);
                ArgumentReader00c8c290 sixth(state, 5);
                FUN_00c8d380(&third, &unknown1);
                FUN_00c8d380(&fourth, &unknown2);
                FUN_00c91140(&fifth, &name1);
                FUN_00c91140(&sixth, &name2);
                record->sensors->add(holder, soldier, unknown1, unknown2, name1, name2);
                return 1;
            }
        }
    }
    return 0;
}
