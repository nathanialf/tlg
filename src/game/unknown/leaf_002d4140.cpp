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

// NONMATCHING: 47/151, 538 bytes against 590 (round 613D; round 1264D: single-unit 5/151 at 408 bytes, in a mini with func_00503fb0.cpp 9/151 at 420: the same calls, one name release and no stack check failure call here, the first difference at instruction 4). The base releases the name twice, on the found
// path (then `mov r14d, 1`) and once for the failures, where the build shares one release and makes the result a
// phi; the state r15 in the base, r14 here (and the result r14 for rbx)
int FUN_002d4140(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder002d4140 *holder = static_cast<Holder002d4140 *>(object);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    const s16 index = holder->skeleton.jointIndex(name);
    if (index < 0)
        return 0;
    Joint0148a5e0 *joint = holder->skeleton.model->joints.at(index);
    if (!joint)
        return 0;
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_14c33b0, sizeof D_14c33b0 - 1);
    FUN_00c89360(state, joint);
    setTable(state);
    return 1;
}
