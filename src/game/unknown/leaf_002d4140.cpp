/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: a script C function (its name not traced): the object its
 * first argument names, when its type derives from the holder's (the
 * pointer at 0x5829020), and the joint its second argument names in the
 * skeleton the object holds at +0xc0 (jointIndex): a table { bone = joint }
 * pushed and 1 returned, else 0 */
class Holder002d4140 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x9c];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

extern const char D_14c33b0[5]; /* derived name: the key "bone" */

/* The found joint returns from inside the name's block: the base releases the
 * name once on that path (0x2d4303, the result's 1 behind it at 0x2d4332)
 * and once for the failures (0x2d433d), as in FUN_00e793a0. */
int FUN_002d4140(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5829020)) {
        Holder002d4140 *holder = static_cast<Holder002d4140 *>(object);
        Name name;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c91140(&second, &name);
        Joint0148a5e0 *joint = holder->skeleton.joint(name);
        if (joint) {
            FUN_00d91880(state, 0, 0);
            FUN_013aacc0(state, D_14c33b0, sizeof D_14c33b0 - 1);
            FUN_00c89360(state, joint);
            setTable(state);
            return 1;
        }
    }
    return 0;
}
