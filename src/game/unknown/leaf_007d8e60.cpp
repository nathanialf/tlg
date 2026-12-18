/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_holder057ca570.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: a reader of the frame's first argument for FUN_00c91140
 * (as leaf_003e7260.cpp's). */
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

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a script C function: reads its first argument as a Name
 * (FUN_00c91140) and pushes, as a number, what the table at +0x68 of the
 * object answers for the name's string; returns 1 */
int FUN_007d8e60(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    pushNumber(state,
               (*static_cast<Holder057ca570 *>(D_57ca570.get())->object28)->find(name.string()));
    return 1;
}
