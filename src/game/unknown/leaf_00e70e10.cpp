/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_hks.h"

/* derived names: what the current GUI draws into, as far as its blend mode
 * at +0x84 (0 blend, 1 add, 2 subtract) */
struct GuiTarget00e70e10 { /* derived name */
    u8 unknown0[0x84];
    int blendMode; /* +0x84 */
};

/* derived names: a GUI (leaf_00e71080.cpp's Gui00c67ff0) as far as its
 * target at +0x18, null for none */
struct Gui00e70e10 { /* derived name */
    u8 unknown0[0x18];
    GuiTarget00e70e10 *target; /* +0x18 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x78];
    Gui00e70e10 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
};

extern Object05938c40 *D_5938c40;

/* derived name: the current GUI's target takes a blend mode, when it has
 * one */
static inline void setBlendMode(int mode)
{
    if (GuiTarget00e70e10 *target = D_5938c40->guis[D_5938c40->currentGui]->target)
        target->blendMode = mode;
}

/* derived names: the script C function "GUI_SetBlendMode" (FUN_00e71b00's
 * registration names it, lea at 0xe71c62; its C name is unknown): the
 * current GUI's blend mode from the first argument's name, "add" 1, "sub"
 * 2, "blend" 0 (each a guarded static Name of the function, made when the
 * names before it did not match: 0x5a8d080, 0x5a8d090, 0x5a8d0a0); another
 * name changes nothing; returns 0 (no results). */
int FUN_00e70e10(lua_State *state) /* derived name */
{
    Name mode = nameArgument(state, 1);
    static Name D_5a8d080("add", false);
    if (mode == D_5a8d080) {
        setBlendMode(1);
        return 0;
    }
    static Name D_5a8d090("sub", false);
    if (mode == D_5a8d090) {
        setBlendMode(2);
        return 0;
    }
    static Name D_5a8d0a0("blend", false);
    if (mode == D_5a8d0a0)
        setBlendMode(0);
    return 0;
}
