/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_log.h"
#include "tlg_math.h"

/* derived names: the 'XAIT' owner FUN_00593e30 builds back from an 'XFIT'
 * one on its stack (0x1c0 bytes): the codes, the builder's list and
 * handlers, -1.0f at +0xf0 and +0xf4 and -1 at +0xf8 as FUN_005269a0 makes
 * them, the four pointers the 'XFIT' owner keeps (ValueOwner583950's +0x108,
 * +0x110, +0x120 and +0x128) put back, two (0, 0, 0, 1) vectors at +0x190 */
struct XaitOwner593e30 : Owner583950 { /* derived name */

    explicit XaitOwner593e30(const ValueOwner583950 &builder)
        : Owner583950(fourCharCode('X', 'A', 'I', 'T'), 0, builder.cursor.list, builder.unknown18,
                      builder.handlers, builder.unknown28),
          unknownf0(-1.0f), unknownf4(-1.0f), unknownf8(-1), unknown100(0), unknown108(0),
          unknown118(0), unknown120(0), unknown128(0), unknown130(0), unknown138(0), unknown140(0),
          unknown148(0), unknown150(0), unknown158(0), unknown160(0), unknown168(0), unknown170(0),
          unknown178(0), unknown180(0), unknown190(0.0f, 0.0f, 0.0f, 1.0f),
          unknown1a0(0.0f, 0.0f, 0.0f, 1.0f), unknown1b0(0)
    {
        unknown100 = builder.unknown108;
        unknown120 = builder.unknown110;
        unknown180 = builder.unknown120;
        unknown1b0 = builder.unknown128;
    }

    float unknownf0; /* +0xf0 */
    float unknownf4; /* +0xf4 */
    int unknownf8;   /* +0xf8 */
    u8 unknownfc[4];
    void *unknown100; /* +0x100 */
    void *unknown108;
    u8 unknown110[8];
    void *unknown118;
    void *unknown120; /* +0x120 */
    void *unknown128;
    void *unknown130;
    void *unknown138;
    void *unknown140;
    void *unknown148;
    void *unknown150;
    void *unknown158;
    void *unknown160;
    void *unknown168;
    long unknown170; /* +0x170 */
    void *unknown178;
    void *unknown180; /* +0x180 */
    u8 unknown188[8];
    Float4A unknown190; /* +0x190 */
    Float4A unknown1a0; /* +0x1a0 */
    void *unknown1b0;   /* +0x1b0 */
};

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
// NONMATCHING: 1079 bytes for 1063, 85/251 single-unit (1 compile, round 1629B): the cursor
// searches, the condition run, the eases, the message and the children's dispatch are the base's in
// kind. Left: the owner's frame is 0x20 short (base at -0x210, 0x1f8 frame) and its two (0, 0, 0, 1)
// vectors are one 32-byte constant store in the base (`vmovups [rbp-0x80], ymm1` of 0x14e4440);
// the state switch tests 1 before 0 here; the answer is kept in ecx and the last answer in edx
int FUN_00593e30(ValueOwner583950 *self, void *arg) /* derived name */
{
    SwitchNode593e30 *node =
        static_cast<SwitchNode593e30 *>(static_cast<NamedNode583950 *>(arg)->target);
    SwitchValue593e30 *value =
        self->cursor.select(node) ? reinterpret_cast<SwitchValue593e30 *>(self->currentValue()) : 0;
    u8 *state = self->selectState(node);
    XaitOwner593e30 owner(*self);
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
