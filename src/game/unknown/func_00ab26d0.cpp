/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"
#include "tlg_game_locator00ab1a60.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_math.h"

/* derived names: FUN_00ab26d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15a8ded[11];
extern const char D_15a8e19[11];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582aa10(D_15cb5dd, false);
Name D_582aa14(D_15cb5e6, false);
Name D_582aa18(D_15ca420, false);
Name D_582a7dc(D_15a8e19, false);
Name D_582a7e0(D_15a8ded, false);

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

/* derived names: an object of D_582a300's type (leaf_00aac4b0.cpp) and the
 * object at its +0x28 */
struct Target00ab1a60; /* derived name */

class Interest00ab1a60 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Target00ab1a60 *unknown28; /* +0x28 */
};

extern Type00503fb0 *D_5829020; /* derived name: the AI's type (leaf_00aaef50.cpp) */
extern Type00503fb0 *D_582a300; /* derived name: the interest's type */
extern Type00503fb0 *D_5829dd0; /* derived name: the locator's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00a9a240(Locator00ab1a60 *locator, Target00ab1a60 *target, Float4A *position,
                  Float4 *rotation);                                  /* derived name */
void FUN_00a9a090(Locator00ab1a60 *locator, Locator00ab1a60 *parent); /* derived name */
void FUN_00c57f00(Locator00ab1a60 *locator, const Float4 *rotation);  /* derived name */
void FUN_00c8edb0(ArgumentReader00c8c290 *reader, Float4A *vector);   /* derived name */

/* derived names: the script C function "Ai2UpdateInterestLocator": its
 * arguments are an AI (D_5829020's type), an interest (D_582a300's) and two
 * locators (D_5829dd0's); each is read through FUN_00c8c290 and tested in
 * turn, 0 returned at the first that is missing or of another type. The
 * first locator's position and rotation are computed by FUN_00a9a240 from
 * the interest's target at +0x28 (from zero and this file's VECTOR_W); the
 * second is attached to it (FUN_00a9a090) and given them (FUN_00c57c10,
 * FUN_00c57f00). Pushes the number 1 and returns 1. */
int FUN_00ab1a60(lua_State *state) /* derived name */
{
    Object016b9108 *ai = 0;
    ArgumentReader00c8c290 first(state);
    FUN_00c8c290(&first, &ai);
    if (!ai || !ai->isKindOf(D_5829020))
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &object);
    if (!object || !object->isKindOf(D_582a300))
        return 0;
    Interest00ab1a60 *interest = static_cast<Interest00ab1a60 *>(object);
    Object016b9108 *locator = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c290(&third, &locator);
    if (!locator || !locator->isKindOf(D_5829dd0))
        return 0;
    Locator00ab1a60 *parent = static_cast<Locator00ab1a60 *>(locator);
    Object016b9108 *child = 0;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8c290(&fourth, &child);
    if (!child || !child->isKindOf(D_5829dd0))
        return 0;
    Locator00ab1a60 *attached = static_cast<Locator00ab1a60 *>(child);
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4Data unit = reinterpret_cast<const Float4Data &>(VECTOR_W);
    Float4 rotation = unit;
    FUN_00a9a240(parent, interest->unknown28, &position, &rotation);
    FUN_00a9a090(attached, parent);
    FUN_00c57c10(attached, &position);
    FUN_00c57f00(attached, &rotation);
    pushNumber(state, 1.0f);
    return 1;
}

/* derived names: a script C function: its arguments are an AI (D_5829020's
 * type), an interest (D_582a300's), a point (FUN_00c8edb0) and a locator
 * (D_5829dd0's); each object is read through FUN_00c8c290 and tested in
 * turn, 0 returned at the first that is missing or of another type. The
 * locator's settings are put back (resetSettings), it is moved to the
 * point (FUN_00c57c10) and given this file's VECTOR_W as its rotation
 * (FUN_00c57f00). Pushes the number 1 and returns 1. */
// NONMATCHING: 638 bytes for 1067 in the mini pab1d60.sh (round 1466C, 1 compile): every instruction but
// the reset is the base's (the rotation's slot 8 bytes off); the base has resetSettings' body inline at
// 0xab1f52 to 0xab2103 (it reads func_00a9ac20.cpp's own VECTOR_W at 0x5829df0 and its name D_5829de8,
// so the body is that file's), the module keeps the call: an external member gets no single-caller
// bonus at the link (cookbook 13701, D50), a region-wide question
int FUN_00ab1d60(lua_State *state)
{
    Object016b9108 *ai = 0;
    ArgumentReader00c8c290 first(state);
    FUN_00c8c290(&first, &ai);
    if (!ai || !ai->isKindOf(D_5829020))
        return 0;
    Object016b9108 *interest = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &interest);
    if (!interest || !interest->isKindOf(D_582a300))
        return 0;
    Float4A point;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &point);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8c290(&fourth, &object);
    if (!object || !object->isKindOf(D_5829dd0))
        return 0;
    Locator00ab1a60 *locator = static_cast<Locator00ab1a60 *>(object);
    locator->resetSettings();
    FUN_00c57c10(locator, &point);
    const Float4Data unit = reinterpret_cast<const Float4Data &>(VECTOR_W);
    Float4 rotation = unit;
    FUN_00c57f00(locator, &rotation);
    pushNumber(state, 1.0f);
    return 1;
}

/* derived names: a script C function: for an AI (D_5829020's type, first
 * argument) and an interest (D_582a300's, second), two tables are pushed,
 * each made with room for 16 entries: the interest's instructions at level
 * 0, then at level 1, each instruction's name (one Name assigned per entry,
 * as FUN_00aac990) holding the float at its +0x8; returns 2, 0 when an
 * argument is missing or of another type */
// NONMATCHING: 1365 bytes for 1333 in the mini pab1d60.sh (round 1466C, 2 compiles): the reads, the checks,
// the interest kept in a register across the first table's making (a typed local, as the base: no reload
// of the argument's slot) and both levels' finds are the base's; left the iterator's first search of the
// buckets (indexed here, by pointer from an entry of 0 tested after the loop in the base: FUN_00aac990's
// and FUN_00aaadc0's open residual) and the registers from it (the state in r14 for r12)
int FUN_00ab2190(lua_State *state)
{
    Object016b9108 *ai = 0;
    ArgumentReader00c8c290 first(state);
    FUN_00c8c290(&first, &ai);
    if (!ai || !ai->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(ai);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &object);
    if (!object || !object->isKindOf(D_582a300))
        return 0;
    Object00aabe40 *interest = static_cast<Object00aabe40 *>(object);
    Links00aabe40 *links = holder->links;
    FUN_00d91880(state, 16, 0);
    if (Interest00aaadc0 *entry = links->level0.find(interest->name.index)) {
        NameTable<Instruction00aaadc0, 16>::Iterator each(*entry->instructions);
        Name name;
        while (Instruction00aaadc0 *instruction = each.next()) {
            name = instruction->name;
            pushString(state, name.string());
            pushNumber(state, instruction->data.unknown8);
            setTable(state);
        }
    }
    FUN_00d91880(state, 16, 0);
    if (Interest00aaadc0 *entry = links->level1.find(interest->name.index)) {
        NameTable<Instruction00aaadc0, 16>::Iterator each(*entry->instructions);
        Name name;
        while (Instruction00aaadc0 *instruction = each.next()) {
            name = instruction->name;
            pushString(state, name.string());
            pushNumber(state, instruction->data.unknown8);
            setTable(state);
        }
    }
    return 2;
}
