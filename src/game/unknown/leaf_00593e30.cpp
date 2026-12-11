/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_log.h"
#include "tlg_math.h"

/* derived names: the node FUN_00593e30 is given at +0x38 of its argument:
 * its children run in a mode (+0x3c, +0x40, +0x48) give an answer; the
 * answer turning on eases the value from where it is to +0x38 over the
 * duration at +0x2c, turning off to +0x34 over +0x30; the eased value
 * times the owner's goes to each node at +0x58 */
struct SwitchNode593e30 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    unsigned debugFlags;         /* +0x28: bit 0 writes the message */
    float onDuration;            /* +0x2c */
    float offDuration;           /* +0x30 */
    float offValue;              /* +0x34 */
    float onValue;               /* +0x38 */
    int mode;                    /* +0x3c */
    Object016b9108 **conditions; /* +0x40 */
    unsigned conditionCount;     /* +0x48 */
    u8 unknown4c[0xc];
    Node583950 **children; /* +0x58 */
    unsigned count;        /* +0x60 */
};

/* derived names: the value the node keeps in the owner's list: the last
 * answer, the time into the ease and its duration, where it starts and
 * where it goes, and the eased value */
struct SwitchValue593e30 { /* derived name */
    int answer;            /* +0x0 */
    float time;            /* +0x4 */
    float duration;        /* +0x8 */
    float source;          /* +0xc */
    float target;          /* +0x10 */
    float value;           /* +0x14 */
};

extern const char D_158547f[71]; /* the message's format */

/* derived name: a handler of an 'XFIT' owner (FUN_005269a0 builds the
 * table that holds it): the node's conditions run under an 'XAIT' owner,
 * the value eased between the node's two values as the answer turns, the
 * owner's value scaled by it handed to each child. Returns 0. */
// NONMATCHING: 1047 bytes for 1063, 96/251 single-unit (round 1706E, 1 compile, on the header's
// XaitOwner583950: the frame is the base's 0x1f8 and the owner's vectors one 32-byte store): the cursor
// searches, the condition run, the eases, the message and the children's dispatch are the base's in
// kind. Left: the owner's +0xc, +0x28 and +0x10 are stored after its +0x120 in the base (0x593f9d on;
// the same in FUN_005938b0, see its note); the state switch tests 1 before 0 here; the base makes
// `last == 0` and `answer == 0` values (`sete al`, `sete bl`, 0x5940a0 and 0x5940d9) and tests the
// answer, then the last, then the reverse; it carries the durations it has just stored as integers
// (`mov edx, [r15+0x2c]` .. `vmovd xmm1, edx`) and clamps the ratio without a branch (`vminss` with 1,
// `vcmpltss` against 0, `vandnps`, 0x594147 on) where this build reloads and branches
int FUN_00593e30(ValueOwner583950 *self, void *arg) /* derived name */
{
    SwitchNode593e30 *node =
        static_cast<SwitchNode593e30 *>(static_cast<NamedNode583950 *>(arg)->target);
    SwitchValue593e30 *value =
        self->cursor.select(node) ? reinterpret_cast<SwitchValue593e30 *>(self->currentValue()) : 0;
    u8 *state = self->selectState(node);
    XaitOwner583950 owner(*self);
    const int answer = owner.runChildren(node->mode, node->conditions, node->conditionCount);
    const float in = self->floatValue;
    float eased;
    switch (*state) {
    case 0:
        value->time = 0.0f;
        value->duration = node->offDuration;
        value->source = node->offValue;
        value->target = node->offValue;
        value->value = node->offValue;
        *state = 1;
    case 1: {
        if (answer && !value->answer) {
            value->time = 0.0f;
            value->duration = node->onDuration;
            value->source = value->value;
            value->target = node->onValue;
        } else if (!answer && value->answer) {
            value->time = 0.0f;
            value->duration = node->offDuration;
            value->source = value->value;
            value->target = node->offValue;
        }
        value->answer = answer;
        value->time += self->timeStep;
        float t = 1.0f;
        if (value->duration != 0.0f) {
            t = value->time / value->duration;
            t = t < 1.0f ? t : 1.0f;
            if (value->time / value->duration < 0.0f)
                t = 0.0f;
        }
        value->value = (value->target - value->source) * t + value->source;
        eased = value->value;
        break;
    }
    default:
        eased = value->value;
        break;
    }
    const float out = eased * in;
    if (node->debugFlags & 1)
        FUN_00c831d0(self, D_158547f, D_17ac870[node->name.index].string0, in, out);
    Node583950 **const end = node->children + node->count;
    for (Node583950 **child = node->children; child != end; ++child) {
        Node583950 *next = *child;
        self->valueType = 4;
        self->floatValue = out;
        self->dispatchHeld(next);
    }
    return 0;
}
