/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016a98a8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_57d35a8; /* derived name: the type of PlayerAi2Ext */
extern Type00503fb0 *D_57d44f0; /* derived name: the type of PlayerAi2SensorExt */

/* derived name: the destructor has no body of its own: the records torn
 * down from the last (each its three names, then its set of five names out
 * of line), then Object016c78d0's destructor as a tail jump. The complete
 * destructor 0x427cc0 is aliased to the base-object one; the deleting one
 * 0x427e60 calls it. */
Object016a98a8::~Object016a98a8() {}

/* derived name: slot 12: the lock at +0x4c taken, waiting while another
 * thread holds it, and given back at once */
void Object016a98a8::slot12()
{
    lock4c.lock();
    lock4c.unlock();
}

/* the object as a player's sensor when its type is one (the walk's flag and
 * the `cmovne rdi, rcx` at 0x429271, as leaf_007d7620.cpp's castNode) */
static inline Object016a98a8 *castSensor(Object016b9108 *object) /* derived name */
{
    return isA(object, D_57d44f0) ? static_cast<Object016a98a8 *>(object) : 0;
}

/* derived name: a script C function: a player's sensor (first argument)
 * takes, under its lock, the name of the interest the player's own component
 * is attaching to, into both of its records. 1 is returned with nothing
 * pushed; 0 without the sensor. */
// NONMATCHING: 171/199, 813 bytes against 811, in a mini of 397 units (round 2430S). Left: the 1
// returned: the base makes it in eax behind the unlock's exchange (0x4294a5), this build in ecx ahead
// of it; the first walk's registers (0x429209 to 0x429271) follow from that.
int FUN_004291a0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !isA(object, D_57d44f0))
        return 0;
    Object016a98a8 *sensor = castSensor(object);
    sensor->lock4c.lock();
    Object01343880 *component = sensor->node->component(D_57d35a8);
    if (component && isA(component, D_57d35a8)) {
        const Object016a96d0 *player = static_cast<const Object016a96d0 *>(component);
        sensor->names.attachingInterestName = player->names5a8.attachingInterestName;
        sensor->record160.names.attachingInterestName = sensor->names.attachingInterestName;
    }
    sensor->lock4c.unlock();
    return 1;
}
