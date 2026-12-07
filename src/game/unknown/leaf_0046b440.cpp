/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"

/* derived names: the pair of objects the record at +0x900 of the game's
 * record at +0x38 refers to at +0x178 and +0x180 (leaf_00488840.cpp's) */
class Base00488840 : public Object016b9108 /* derived name */
{
};

class Value00488840 : public Base00488840 /* derived name */
{
};

struct Object00488840 { /* derived name */
    u8 unknown0[0x178];
    AtomicRef0045c470<Base00488840> first;  /* +0x178 */
    AtomicRef0045c470<Base00488840> second; /* +0x180 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Object00488840 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_57d86e8; /* derived name: the type the pair's objects are tested for */

/* the two configurations' names (func_00470450.cpp) */
extern Name D_57d57f8;
extern Name D_57d57fc;

void FUN_00470da0(lua_State *state, int argument); /* derived name */
void FUN_00488840(Object00488840 *self, Value00488840 *first,
                  Value00488840 *second); /* derived name */

/* derived name: the object an argument of the frame holds (the argument
 * counted from 0) as an object of the root class, whose type is none: the
 * test (kindOf, inlined by the link) always passes, and what is left of it
 * is the walk of the object's chain of types to its end (`mov rcx,
 * [rax+0x18]` then `mov rcx, [rcx]; test rcx, rcx; jne`, 0x46b546 and
 * 0x46b5b1), as leaf_00470da0.cpp's */
static inline Object016b9108 *objectAt(lua_State *state, int argument)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, argument);
    FUN_00c8c290(&reader, &object);
    return object ? kindOf(object, 0) : 0;
}

/* the script C function "Soldier_SetAndGetConfig" (FUN_002212a0 registers
 * it): the first argument names the configuration. The first name is the
 * spell bullet's (FUN_00470da0 at argument 2, one result); with the second
 * the pair the record at +0x900 refers to is read first and pushed last
 * (two results), and between, when the frame holds two objects after the
 * name, both there and not the pair already held, the record is given them
 * (FUN_00488840), each one only when it is of the type D_57d86e8 points to.
 * Any other name: no results. */
int FUN_0046b440(lua_State *state) /* derived name */
{
    Name config = nameArgument(state, 1);
    int results = 0;
    if (config == D_57d57f8) {
        FUN_00470da0(state, 2);
        results = 1;
    } else if (config == D_57d57fc) {
        const int count = argumentCount(state);
        Base00488840 *first = D_57c9390->unknown38->unknown900->first.get();
        Base00488840 *second = D_57c9390->unknown38->unknown900->second.get();
        if (count >= 2) {
            Object016b9108 *a = objectAt(state, 1);
            if (count >= 3) {
                Object016b9108 *b = objectAt(state, 2);
                if (a && b && (first != a || second != b)) {
                    /* both tested, then the record read again and each
                     * object passed when it is of the type (`cmovne` twice
                     * after the loads, 0x46b640) */
                    const bool aValue = a->isKindOf(D_57d86e8);
                    const bool bValue = b->isKindOf(D_57d86e8);
                    FUN_00488840(D_57c9390->unknown38->unknown900,
                                 aValue ? static_cast<Value00488840 *>(a) : 0,
                                 bValue ? static_cast<Value00488840 *>(b) : 0);
                }
            }
        }
        FUN_00c89360(state, first);
        FUN_00c89360(state, second);
        results = 2;
    }
    return results;
}
