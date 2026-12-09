/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"

/* derived names: a script call's argument, 16 bytes: a 32-bit type code at
 * +0x0 and its value at +0x8 (leaf_00471ae0.cpp's: a pointer, the object
 * itself and a float) */
struct ScriptArgument00a2efa0 {
    void set(int type_, void *pointer) /* derived name */
    {
        type = type_;
        value.pointer = pointer;
    }

    void set(int type_, float number) /* derived name */
    {
        type = type_;
        value.number = number;
    }

    int type;
    u8 unknown4[4];

    union {
        void *pointer;
        float number;
    } value;
};

/* calls the script function its name gives with count arguments, its int
 * result through the last pointer; nonzero on success (FUN_00b10da0). */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

/* derived names: slot 20 of the vtable at 0x16b2930 (and of 0x16a9ba8's),
 * FUN_00a8e280, called directly by the overrides (FUN_00402080,
 * FUN_00307100): nothing while
 * bit 0 of "debugSuspend" is set; with "suspend" clear and "debugCppPorting"
 * set, the script function "Ai2.CallPrepareTick" with the pointer at +0x28
 * and the object (type 1) and the step (type 4); then slot 16, or, with bit
 * 2 of "debugSuspend" set, "reqCtrlCmds" emptied instead; unless a demo is
 * playing, the demo's position and direction taken from the request when
 * there is one, else from the object's; the request cleared */
void Object016b2930::slot20(float step)
{
    if (flags44c & 1)
        return;
    if (!suspend && debugCppPorting) {
        ScriptArgument00a2efa0 arguments[3];
        arguments[0].set(1, unknown28);
        arguments[1].set(1, this);
        arguments[2].set(4, step);
        int result = 0;
        FUN_00a2efa0("Ai2.CallPrepareTick", 3, arguments, &result);
    }
    if (!(flags44c & 4))
        FUN_0042d660();
    else
        reqCtrlCmds.removeAll();
    if (!isDemoPlaying) {
        if (isReqAiLclDemo) {
            aiLclDemoPos = reqAiLclDemoPos;
            aiLclDemoDir = reqAiLclDemoDir;
        } else {
            aiLclDemoPos = pos;
            aiLclDemoDir = dirXZ;
        }
    }
    isReqAiLclDemo = 0;
}
