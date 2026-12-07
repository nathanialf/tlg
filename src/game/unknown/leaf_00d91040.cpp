/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: what the debugger does next once it has stopped, as
 * FUN_00d91450 keeps it (it calls the object's slot 7 with the debugger,
 * the source and the line, and hands the answer to FUN_00d91040): the
 * mode at +0x10, a depth at +0x14 and the state it applies to at +0x18 */
class Stepper00d91040 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */

    u8 unknown8[0x8];
    int mode;         /* +0x10 */
    int depth;        /* +0x14 */
    lua_State *state; /* +0x18 */
};

/* derived name: the debugger's answer applied: 0 runs on, 1 stops at the
 * next line of any state, 2 runs until the state returns from the running
 * function, 3 stops in the same function: its line kept in the debugger */
void FUN_00d91040(Stepper00d91040 *self, HksDebugger *debugger, int action)
{
    lua_State *s = debugger->state;
    switch (action) {
    case 0:
        self->mode = 0;
        break;
    case 1:
        self->state = 0;
        self->depth = -1;
        self->mode = 1;
        break;
    case 2:
        self->state = s;
        self->depth = 1;
        self->mode = 2;
        break;
    case 3: {
        lua_Debug ar;
        if (hksi_lua_getstack(s, 0, &ar))
            FUN_00d908f0(s, "l", &ar);
        self->state = s;
        self->depth = 0;
        self->mode = 3;
        debugger->line = ar.currentline;
        break;
    }
    }
}
