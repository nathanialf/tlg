/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_lua_bindings.h"

/* derived names: the condor's path generator (as leaf_003cbaf0.cpp's) as
 * far as what FUN_003cb240 returns of it: seven counts and nine points */
class PathGen003cb240 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x80 - 0x24];
    int unknown80; /* +0x80 */
    u8 unknown84[0xd4 - 0x84];
    int unknownd4; /* +0xd4 */
    int unknownd8; /* +0xd8 */
    int unknowndc; /* +0xdc */
    int unknowne0; /* +0xe0 */
    u8 unknowne4[0x10c - 0xe4];
    int unknown10c; /* +0x10c */
    u8 unknown110[0x280 - 0x110];
    Float4A points280[9]; /* +0x280 */
    u8 unknown310[0x648 - 0x310];
    int unknown648; /* +0x648 */
};

class Condor003cb240 : public Object016b9108 /* derived name */
{
  public:
    /* the path generator, a counted reference to it */
    Ref00503fb0<PathGen003cb240> pathGen() const
    {
        return pathGen6d0;
    }

    u8 unknown24[0x6d0 - 0x24];
    Ref00503fb0<PathGen003cb240> pathGen6d0; /* +0x6d0 */
};

extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

/* derived names: a script C function on the condor (its registration not
 * traced): reads its first argument as an object through FUN_00c8c290; when
 * it is of the type D_57cc6c8 points to, takes its path generator (the
 * getter's copy dropped at once) and with 2 in the second argument pushes
 * seven of the generator's counts as numbers and returns 7, with 1 pushes
 * its nine points (FUN_00c8aa70) and returns 9; else returns 0. */
int FUN_003cb240(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    PathGen003cb240 *gen = static_cast<Condor003cb240 *>(object)->pathGen().get();
    long mode = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d080(&second, &mode);
    if (mode == 2) {
        pushInteger(state, gen->unknownd4);
        pushInteger(state, gen->unknownd8);
        pushInteger(state, gen->unknowndc);
        pushInteger(state, gen->unknown10c);
        pushInteger(state, gen->unknowne0);
        pushInteger(state, gen->unknown648);
        pushInteger(state, gen->unknown80);
        return 7;
    }
    if (mode == 1) {
        for (int i = 0; i < 9; ++i)
            FUN_00c8aa70(state, &gen->points280[i]);
        return 9;
    }
    return 0;
}
