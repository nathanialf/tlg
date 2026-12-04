/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the object of D_593ab28's type: a reference at +0x48 and
 * an int at +0x168 */
class Object00c248e0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x24];
    AtomicRef0045c470<Object016b9108> unknown48; /* +0x48 */
    u8 unknown50[0x118];
    int unknown168; /* +0x168 */
};

extern Type00503fb0 *D_593ab28; /* derived name: the object's type */

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: a script C function: the object its first argument names,
 * when of D_593ab28's type, has its reference at +0x48 emptied and its int
 * at +0x168 cleared; the second argument is read as a name and not used;
 * true pushed, 1 result, else 0 */
int FUN_00c248e0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_593ab28))
        return 0;
    Object00c248e0 *target = static_cast<Object00c248e0 *>(object);
    target->unknown48.clear();
    target->unknown168 = 0;
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    pushBoolean(state, true);
    return 1;
}
