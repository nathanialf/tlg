/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_name.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);              /* derived name */

/* derived names: an enumeration of flags as this function reads it: the
 * name of each bit from +0x14, one Name a bit */
struct FlagNames00477b80 { /* derived name */
    u8 unknown0[0x8];
    int kind; /* +0x8 */
    u8 unknownc[0x8];
    Name names[32]; /* +0x14 */
};

/* derived names: a script C function: the object its first argument names
 * and a name its second argument holds, the name of a property of the
 * object's type that is a set of flags (kind 1 of an enumeration of kind 1,
 * neither of the kinds bit 9 and the array flag mark); pushes for each
 * argument from the third whether a flag of that name is set in the
 * object's value and returns the count pushed, else returns 0 */
// NONMATCHING: 33/193, 771 bytes against 703 (round 608D; round 1264D: 42/185 at 689 bytes single-unit and in a mini with func_00503fb0.cpp alike, the first difference at instruction 17). The base reads the value (`mov eax, [rax+r13]`) and tests
// it before `count < 3`, then the loop's first argument address with a cmovae; the build tests the count first and
// reloads the guard's pointer on each early return (`mov rbx, [rip]` five times); the property search's registers
// differ from the start (the guard r15 in the base, rbx here)
int FUN_00477b80(lua_State *state) /* derived name */
{
    int count = argumentCount(state);
    if (count < 2)
        return 0;
    Object016b9108 *object = 0;
    Name name;
    ArgumentReader00c8c290 reader(state, 0);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    ArgumentReader00c8c290 nameReader(state, 1);
    FUN_00c91140(&nameReader, &name);
    if (!name.index)
        return 0;
    const Property00e78f90 *property = findProperty(object->type, name);
    if (!property || property->unknown9 || property->isArray || property->kind != 1)
        return 0;
    const FlagNames00477b80 *names =
        reinterpret_cast<const FlagNames00477b80 *>(property->enumeration);
    if (!names || names->kind != 1)
        return 0;
    unsigned value = *reinterpret_cast<const unsigned *>(reinterpret_cast<const char *>(object) +
                                                         property->offset);
    if (count < 3)
        return 0;
    for (int i = 3; i <= count; i++) {
        bool set = false;
        if (value) {
            HksObject *argument = state->base + (i - 1);
            const char *string = argument < state->top ? FUN_00db6b20(state, argument, 0) : 0;
            if (string) {
                const Name *flag = names->names;
                for (unsigned bits = value; bits; bits >>= 1, flag++)
                    if ((bits & 1) && !strcmp(flag->string(), string)) {
                        set = true;
                        break;
                    }
            }
        }
        pushBoolean(state, set);
    }
    return count - 2;
}
