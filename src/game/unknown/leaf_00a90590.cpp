/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7268.h"
#include "tlg_game_string01331840.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * leaf_008f3510.cpp's), its index the argument less the count of
 * arguments */
struct ArgumentReader00c8c290 { /* derived name */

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

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived names: the record the pointer at 0x5938c40 holds, as
 * leaf_00aa9e70.cpp reads it */
struct Object05938c40 {
    u8 unknown0[0xd0];
    Dispatcher00c644d0 *unknownd0; /* +0xd0 */
};

extern Object05938c40 *D_5938c40;

/* func_00c64800.cpp's name the script's text is posted under */
extern Name D_59396f8;

/* derived name: the type of the objects FUN_0050b7f0 leaves
 * (leaf_00510e10.cpp) */
extern Type00503fb0 *D_57da740;

/* derived names: an object of that type as this function reads it: the
 * name of its script function at +0x3c */
struct Edge00a90590 : Object016b9108 { /* derived name */
    u8 unknown24[0x18];
    Name function; /* +0x3c */
};

/* the script C function "Ai2ReachedSpEdge" (FUN_002212a0 registers it):
 * with its first argument an object of the type at 0x57da740, the script's
 * call "<name>()" of the name at +0x3c, when it has one, is posted as a
 * text message under the name at 0x59396f8 (as FUN_00aa9e70 posts its own)
 * and 1 returned; 0 otherwise. The C function's own name is unknown. */
// NONMATCHING: registers only, 115/155 and 739 bytes against 740 in a mini with func_00503fb0.cpp
// (isKindOf; round 1260C, 2 compiles): the build keeps the message's vtable address in r15 from its
// first store to the copy's (`lea r15` once), the base forms it again at each (`lea rax` at 0xa906b0,
// `lea rcx` at 0xa90768) and has the name table in r15 and the guard in r13 where the build has r13
// and rbx
int FUN_00a90590(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57da740)) {
        Edge00a90590 *edge = static_cast<Edge00a90590 *>(object);
        if (edge->function.index) {
            String01331840 call;
            FUN_01331840(&call, "%s()\n", edge->function.string());
            Object016c7268 message(D_59396f8, Name(), Name(), call.text);
            Dispatcher00c644d0 *dispatcher = D_5938c40->unknownd0;
            Object016c7268 *copy = new Object016c7268(message);
            FUN_00c644d0(dispatcher, copy);
            if (copy->references == 0 || copy->references == RELEASED)
                delete copy;
        }
        return 1;
    }
    return 0;
}
