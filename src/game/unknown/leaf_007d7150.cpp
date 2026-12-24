/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_character00724ca0.h"
#include "tlg_game_charactersensorext.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_5814678; /* derived name: CharacterSensorExt's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_0073d970(Object016ac7c8 *self); /* derived name; not written */

/* the script C function "CharacterUpdateProxyAndSensors" ("update the
 * character proxy and sensor"; FUN_001bd010 registers it, lea at 0x1c4620):
 * a character (first argument) is updated under its lock (FUN_0073d970), then
 * its node's sensor, where it has one, takes the character's records under
 * the sensor's own lock (FUN_006dbc80); returns 1, or 0 without a character. */
int FUN_007d7150(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !isA(object, D_5814e08))
        return 0;
    Object016ac7c8 *character = castCharacter(object);
    character->lockad0.lock();
    FUN_0073d970(character);
    character->lockad0.unlock();
    CharacterSensorExt *sensor =
        static_cast<CharacterSensorExt *>(character->node->component(D_5814678));
    if (sensor) {
        sensor->lock4c.lock();
        FUN_006dbc80(sensor);
        sensor->lock4c.unlock();
    }
    return 1;
}
