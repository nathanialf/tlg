/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: the reader of a script argument as an object, as
 * leaf_0046b050.cpp's; the object read through a helper whose slots end
 * with it (the Name below takes the object's: `mov dword [rbp-0x58], ebx`) */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x1e8];
    void *unknown1e8; /* +0x1e8: only tested for null here */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Member057c9390_38_900 *unknown900;
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38;
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_5939080; /* derived name: the object's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_004899a0(Member057c9390_38_900 *self, Object016b85e0 *node,
                  const Name &name); /* derived name */

/* derived name: a script C function: the record at +0x900 of the global's
 * member at +0x38 is read first; with any argument, the first is read as
 * an object (null unless of the type D_5939080 points to or one derived
 * from it) and handed with the Name of the second argument's string to
 * FUN_004899a0 on that record; pushes whether the record's +0x1e8 was set
 * when the function began and returns 1 */
static inline Object016b9108 *objectArgument(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    return object;
}

// NONMATCHING: single-unit: derivesFrom (func_00503fb0.cpp) is in line only at the link.
// A probe with leaf_004899a0.cpp and func_00503fb0.cpp, round 1049S: 413 bytes for 412. The
// frame is the base's (0x38: the reader at -0x50 shared with the string, the object at -0x58
// shared with the Name, the guard at -0x30); written with isA the walk is the base's (a not-found
// flag, `test sil, sil; cmovne`). Left: the base forms the address of the state's top once at
// entry (`lea r12, [rbx+0x48]`) and pushes the result through it (`mov rax, [r12]` ... `mov
// [r12], rax`), the state in rbx and the guard's pointer in r15; the build addresses
// `[r15+0x48]` at the push, the guard's pointer in r12.
int FUN_0046ad70(lua_State *state) /* derived name */
{
    const bool set = D_57c9390->unknown38->unknown900->unknown1e8 != 0;
    if (argumentCount(state) > 0) {
        Object016b9108 *object = objectArgument(state);
        Object016b85e0 *typed =
            object && isA(object, D_5939080) ? static_cast<Object016b85e0 *>(object) : 0;
        HashedString string;
        FUN_00e81bd0(&string, state, 2);
        Name name(string);
        FUN_004899a0(D_57c9390->unknown38->unknown900, typed, name);
    }
    pushBoolean(state, set);
    return 1;
}
