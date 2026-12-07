/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a86c0.h"

/* derived names: the condor's path generator (as leaf_003cb240.cpp's) as
 * far as FUN_003387b0 reads it: three values at +0xa4 */
class PathGen003387b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xa4 - 0x24];
    u32 unknowna4; /* +0xa4 */
    u32 unknowna8; /* +0xa8 */
    u32 unknownac; /* +0xac */
};

/* derived names: the condor as FUN_003387b0 reads it: its parts at +0x670
 * (each given the visitor) and its path generator at +0x6d0 */
class Condor003387b0 : public Object016b9108 /* derived name */
{
  public:
    /* each part given to a visitor, the count read once */
    void visitParts(Object016c7528 &visitor) /* derived name */
    {
        const unsigned count = parts670.size();
        for (unsigned i = 0; i < count; ++i)
            visitor.visit(parts670.at(i));
    }

    u8 unknown24[0x670 - 0x24];
    Array05943280<Argument0033a400 *> parts670; /* +0x670 */
    u8 unknown688[0x6d0 - 0x688];
    Ref00503fb0<PathGen003387b0> pathGen6d0; /* +0x6d0 */
};

extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

/* derived names: "CondorSetAllDetailPathParam": on a condor (the first
 * argument), unless the second argument is set, hands each of its parts the
 * third to fifth arguments (1 when not given; the fourth and fifth read only
 * with four arguments or more) and three of its path generator's values
 * through a visitor named "CondorAI"; returns 0 */
int FUN_003387b0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor003387b0 *condor = static_cast<Condor003387b0 *>(object);
    long skip = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d080(&second, &skip);
    float third = 1.0f, fourth = 1.0f, fifth = 1.0f;
    ArgumentReader00c8c290 thirdReader(state, 2);
    FUN_00c8d380(&thirdReader, &third);
    if (count >= 4) {
        ArgumentReader00c8c290 fourthReader(state, 3);
        FUN_00c8d380(&fourthReader, &fourth);
        ArgumentReader00c8c290 fifthReader(state, 4);
        FUN_00c8d380(&fifthReader, &fifth);
    }
    if (skip == 0) {
        Object016a86c0 visitor(
            Name("CondorAI"), third, fifth, fourth, condor->pathGen6d0.get()->unknowna4,
            condor->pathGen6d0.get()->unknowna8, condor->pathGen6d0.get()->unknownac);
        condor->visitParts(visitor);
    }
    return 0;
}
