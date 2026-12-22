/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"

void FUN_00ab2a90(Array05943280<Ref00503fb0<Object00aabe40>> *array,
                  const Ref00503fb0<Object00aabe40> &value); /* derived name */

/* the script C function "Ai2AddInterest": for a holder of D_5829020's type
 * and an interest object, unless the holder's links have more than 255: the
 * object appended to the links' array under its lock, linked to from its
 * "sensorEntityName" and its name added to the list of its "type"; pushes 1;
 * else 0 */
// NONMATCHING: 979 bytes for 977, 200/225 (round 2170S, 2 compiles): registers, the base copies the interest to rbx
// after the reference's release (0xaabd2b) and keeps its name's address in r12 (0xaabd38), here the pointer stays in
// r12; its callee FUN_00ab2b50 has no row
int FUN_00aaba60(lua_State *state) /* derived name */
{
    Object016b9108 *ai = 0;
    ArgumentReader00c8c290 first(state);
    FUN_00c8c290(&first, &ai);
    if (!ai || !ai->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(ai);
    Object016b9108 *argument = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &argument);
    Object016b9108 *object = argument;
    if (!object || !object->isKindOf(D_582a300))
        return 0;
    Object00aabe40 *interest = static_cast<Object00aabe40 *>(object);
    Links00aabe40 *links = holder->links;
    if (links->objects.size() > 0xff)
        return 0;
    links->objects.lock.lock();
    FUN_00ab2a90(&links->objects, Ref00503fb0<Object00aabe40>(interest));
    links->objects.lock.unlock();
    links->links.setCopy<const Name &>(interest->sensorEntityName, interest->sensorEntityName.index,
                                       interest->name);
    listOf(links->lists, interest->type)->add(interest->name);
    pushNumber(state, 1.0f);
    return 1;
}
