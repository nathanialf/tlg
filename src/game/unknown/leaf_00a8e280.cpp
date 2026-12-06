/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a96d0.h"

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
 * typed with the class at 0x16a96d0 whose override calls it: nothing while
 * bit 0 of "debugSuspend" is set; with "suspend" clear and "debugCppPorting"
 * set, the script function "Ai2.CallPrepareTick" with the pointer at +0x28
 * and the object (type 1) and the step (type 4); then slot 16, or, with bit
 * 2 of "debugSuspend" set, "reqCtrlCmds" emptied instead; unless a demo is
 * playing, the demo's position and direction taken from the request when
 * there is one, else from the object's; the request cleared */
// NONMATCHING: 83/90, same size: the four vector copies are aligned in the base (`vmovaps` from
// +0x1e0, +0x1f0, +0x50, +0x70 to +0x1c0, +0x1d0, 0xa8e3ae on), unaligned here: the fields are
// Float4 (Object016a9990's "pos" and "dirXZ", Object016b2930's demo vectors); Float4A on both
// sides is the lead, not tried (the constructors that store them are module-only rows)
void FUN_00a8e280(Object016a96d0 *self, float step)
{
    if (self->flags44c & 1)
        return;
    if (!self->suspend && self->debugCppPorting) {
        ScriptArgument00a2efa0 arguments[3];
        arguments[0].set(1, self->unknown28);
        arguments[1].set(1, self);
        arguments[2].set(4, step);
        int result = 0;
        FUN_00a2efa0("Ai2.CallPrepareTick", 3, arguments, &result);
    }
    if (!(self->flags44c & 4))
        self->slot16();
    else
        self->reqCtrlCmds.removeAll();
    if (!self->isDemoPlaying) {
        if (self->isReqAiLclDemo) {
            self->aiLclDemoPos = self->reqAiLclDemoPos;
            self->aiLclDemoDir = self->reqAiLclDemoDir;
        } else {
            self->aiLclDemoPos = self->pos;
            self->aiLclDemoDir = self->dirXZ;
        }
    }
    self->isReqAiLclDemo = 0;
}
