/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a88c8.h"
#include "tlg_game_registry00cb8240.h"

extern Type00503fb0 *D_57ce8f8; /* derived name: the type registered as "CondorCmnEdge" */
extern Type00503fb0 *D_57ce900; /* derived name: the type registered as "CondorCmnPath" */

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is leaf_01348360.cpp's */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: a script C function: the first "CondorCmnPathTool" there is
 * takes the list of names the first argument holds and the numbers of the
 * next two (1 without them): when its selected path (+0x3c) names a
 * "CondorCmnPath", its objects at +0xb8 are made again, one for each name of
 * a "CondorCmnEdge", with the tool's span, its filter's bits and the two
 * numbers, and its flag 4 at +0x28 is set; no results. */
// NONMATCHING: 2,677 bytes for 2,828, 313 of 543 instructions (469 by mnemonics), in a mini with its callees'
// units. The base reads the two numbers again for each object (0x35a327, 0x35a333: 4 bytes of the `long`s
// FUN_00c8d080 fills in); this build loads both before the loop, so the tool stays in a register where the base
// keeps it at [rbp-0x8680]. FUN_01347e20 (0x35a42c) and the array's destructor call are the base's.
int FUN_00359e50(lua_State *state) /* derived name */
{
    Array01343a80<Object016b9108 *> objects(2);
    if (FUN_00cb8240(D_57cebe8, &objects)) {
        Array01343a80<Name> names(0x40);
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, 0);
        long number14 = 1;
        long number18 = 1;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8d080(&second, &number14);
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8d080(&third, &number18);
        Object016b9108 *first = objects.at(0);
        Object016a88c8 *tool = first ? Object016a88c8::cast(first) : 0;
        if (findNamedOf<Object016b9108>(tool->name3c, D_57ce900)) {
            tool->objectsb8.removeAll();
            const unsigned count = names.size();
            for (unsigned i = 0; i < count; ++i) {
                Object016b9108 *edge = findNamedInLine<Object016b9108>(names.at(i), D_57ce8f8);
                if (!edge)
                    continue;
                Object0134d7b0 object(edge, tool->unknownb0);
                object.filter =
                    (tool->unknownb4 & 1 ? 2 : 0) | (tool->unknownb4 & 2 ? 0x4000000 : 0);
                object.unknown14 = number14;
                object.unknown18 = number18;
                tool->objectsb8.pushOwned(object);
            }
            tool->unknown28 |= 4;
        }
    }
    return 0;
}
