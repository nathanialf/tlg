/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_value005a5080.h"

/* derived names: the node FUN_005a5080 is given: the mode and the children
 * FUN_00c0f8b0 runs */
struct Node005a5080 { /* derived name */
    u8 unknown0[0x28];
    int mode; /* +0x28 */
    u8 unknown2c[4];
    Object016b9108 **children; /* +0x30 */
    unsigned count;            /* +0x38 */
};

/* derived names: a handler whose address is taken at 0x52581c: the node made
 * the current one, a state of 0 becoming 1; then the first association of the
 * clip of the machine's last entry followed: when it changes the time starts
 * again, and the weight is the time's part of the duration, 1 without one.
 * The children are run and, when they answer, FUN_005a5480 is queued with the
 * node and its value. Returns 0. Handler unknown. */
// NONMATCHING: 87 of 267 instructions, 1003 bytes against 1022 (round 2994D, a mini of 105 units)
int FUN_005a5080(FrameOwner583950 *self, Node005a5080 *node) /* derived name */
{
    Machine005888f0 *machine = self->unknown1b0;
    Value005a5080 *value = 0;
    u8 *state = 0;
    if (self->cursor.select(node)) {
        value = reinterpret_cast<Value005a5080 *>(self->cursor.value());
        state = self->cursor.state();
    }
    switch (*state) {
    case 0:
        *state = 1;
    case 1:
        const float step = self->timeStep;
        const CustomAnimationClip *clip =
            static_cast<const CustomAnimationClip *>(lastClip(machine).get());
        AnimationAssociationData *association = 0;
        if (clip && clip->animationAssociationDatas.size())
            association = clip->animationAssociationDatas.begin()->get();
        if (value->current.get() != association) {
            value->previous.set(value->current.get());
            value->current.set(association);
            value->time = 0.0f;
            value->weight = 0.0f;
        }
        value->time += step;
        value->weight =
            value->duration != 0.0f ? clampUnit013d43c0(value->time / value->duration) : 1.0f;
        if (self->runChildren(node->mode, node->children, node->count)) {
            const CallArguments583950 arguments = {node, value};
            self->frame->push(FUN_005a5480, arguments);
        }
        self->unknownd8 = *state;
        break;
    }
    return 0;
}
