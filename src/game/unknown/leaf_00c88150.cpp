/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: the object at +0x30 of the engine: its slot 10 gives the
 * game's configuration; the other slots are not traced */
class Game00c88150 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual Object016b9108 *config(); /* slot 10 */
};

/* derived names: the renderer at +0x48 of the engine: its draw calls
 * counted at +0xc and its configuration at +0x130 */
struct Renderer00c88150 { /* derived name */
    u8 unknown0[0xc];
    unsigned drawCalls; /* +0xc */
    u8 unknown10[0x120];
    Object016b9108 *config; /* +0x130 */
};

/* derived names: the engine (the object the pointer at 0x5938c40 holds) as
 * the script's table "Engine" shows it; the fields' names are the table's
 * keys */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x30];
    Game00c88150 *game; /* +0x30 */
    u8 unknown38[0x10];
    Renderer00c88150 *renderer; /* +0x48 */
    u8 unknown50[0x98];
    Object016b9108 *config; /* +0xe8 */
    u8 unknownf0[0x18];
    Object016b9108 *world; /* +0x108 */
    u8 unknown110[0x84];
    float edt; /* +0x194 */
    float hdt; /* +0x198 */
    float dt;  /* +0x19c */
    u8 unknown1a0[0x8];
    unsigned frame; /* +0x1a8 */
    u8 unknown1ac[0x10];
    int pause; /* +0x1bc */
};

extern Object05938c40 *D_5938c40;

extern "C" unsigned long sceKernelReadTsc(void); /* the time stamp counter */

extern float D_5946d78; /* derived name: the seconds in one tick of the time stamp counter */

/* derived name: the script's global table "Engine" brought up to date:
 * made, with the engine's "config", "gamecfg", "rendercfg" and "world",
 * when the script has none; then, when it is a table, its "dt", "edt",
 * "hdt", "pause", "frame", "systime" and "drawcall" set. Nothing is left
 * on the stack. */
void FUN_00c88150(lua_State *state) /* derived name */
{
    HksObject globals;
    globals.type = state->globalTable.type;
    globals.value = state->globalTable.value;
    pushString(state, "Engine");
    const HksObject engine = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *top = state->top - 1;
    *top = engine;
    state->top = top + 1;
    if (typeAt(state, -1) == 0) {
        state->top--;
        pushString(state, "Engine");
        FUN_00d91880(state, 0, 0);
        FUN_00db84e0(state, indexToHksObjectFast(state, LUA_GLOBALSINDEX), state->top - 2,
                     state->top - 1);
        state->top -= 2;
        pushString(state, "Engine");
        const HksObject *globalTable = indexToHksObjectFast(state, LUA_GLOBALSINDEX);
        const HksObject made =
            FUN_00db7fd0(state, globalTable->type, globalTable->value.pointer, state->top - 1);
        state->top[-1] = made;
        pushString(state, "config");
        FUN_00c89360(state, D_5938c40->config);
        setTable(state);
        pushString(state, "gamecfg");
        FUN_00c89360(state, D_5938c40->game->config());
        setTable(state);
        pushString(state, "rendercfg");
        FUN_00c89360(state, D_5938c40->renderer->config);
        setTable(state);
        pushString(state, "world");
        FUN_00c89360(state, D_5938c40->world);
        setTable(state);
    }
    if (isTable(state, -1)) {
        pushString(state, "dt");
        pushNumber(state, D_5938c40->dt);
        setTable(state);
        pushString(state, "edt");
        pushNumber(state, D_5938c40->edt);
        setTable(state);
        pushString(state, "hdt");
        pushNumber(state, D_5938c40->hdt);
        setTable(state);
        pushString(state, "pause");
        pushBoolean(state, D_5938c40->pause != 0);
        setTable(state);
        pushString(state, "frame");
        pushNumber(state, D_5938c40->frame);
        setTable(state);
        pushString(state, "systime");
        pushNumber(state, sceKernelReadTsc() * D_5946d78);
        setTable(state);
        pushString(state, "drawcall");
        pushNumber(state, D_5938c40->renderer->drawCalls);
        setTable(state);
    }
    state->top--;
}
