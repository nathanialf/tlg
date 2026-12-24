/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016b2d80.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script C function "Ai2InterestSystem_ForceRestart"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x2226b2): reads
 * its first argument as an object through FUN_00c8c290 (as
 * leaf_0031d9a0.cpp's); when it is of the type D_5829020 points to (or one
 * derived from it), has the interest system at its +0x138 (registered
 * "Ai2InterestSystem") restart. Returns 0. */

/* derived name: an object of D_5829020's type (leaf_002c40a0.cpp) */
class Object00ab1160 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x114];
    Object016b2d80 *interestSystem; /* +0x138: "Ai2InterestSystem" */
};

extern Type00503fb0 *D_5829020; /* derived name: the object's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

int FUN_00ab1160(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5829020))
        static_cast<Object00ab1160 *>(object)->interestSystem->FUN_00aa4880();
    return 0;
}
