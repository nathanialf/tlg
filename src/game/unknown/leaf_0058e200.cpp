/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_node.h"
#include "tlg_math.h"

int FUN_0058e710(void *vm, const CallArguments583950 *arguments); /* derived name; not traced */

/* derived names: a part of a clip: its kind and how long it lasts (0x58e573, 0x58e696) */
struct Part0058e200 {
    u8 unknown0[0x28];
    int kind;       /* +0x28 */
    float duration; /* +0x2c: below zero, the node's is taken */
};

/* derived names: the object of the machine's last entry, its parts at +0xa8 (0x58e550 to 0x58e561) */
class Clip0058e200 : public Object016b9108
{
  public:
    u8 unknown28[0x80];
    Array05943280<Part0058e200 *> parts; /* +0xa8 */
};

/* derived names: the value of the node: the clip it follows, whether that changed, whether its first part
 * is of the kinds 0x24 to 0x26, the time since, how long it lasts, and two rotations of the owner's */
struct Value0058e200 {
    AtomicRef0045c470<Object016b9108> clip;
    int isChanged;      /* +0x8 */
    int isFollowed;     /* +0xc */
    float time;         /* +0x10 */
    float duration;     /* +0x14 */
    Float4A rotation20; /* +0x20: the owner's at +0x1a0 */
    Float4A rotation30; /* +0x30: the owner's at +0x190 */
};

/* derived name: a node holding a node at +0x28 and a duration */
struct Node0058e200 {
    u8 unknown0[0x28];
    Node583950 *child; /* +0x28 */
    float duration;    /* +0x30 */
};

/* derived name: the object of the machine's last entry, held while it is handed over (0x58e48f to
 * 0x58e548; the same in FUN_0058e710, 0x58e755 on) */
static inline Ref00503fb0<Object016b9108> lastClip(const Machine005888f0 *machine)
{
    const unsigned count = machine->entries.size();
    return Ref00503fb0<Object016b9108>(count ? machine->entries.at(count - 1).object.get() : 0);
}

/* FUN_0058e200: a handler: the node's value made ready at the first call, the child dispatched and a call
 * of FUN_0058e710 queued with it, then the value brought up to the machine's last clip. Returns 0 */
// NONMATCHING: 152 of 358 instructions, 1234 of 1286 bytes. The base writes the
// two rotations lane by lane (0x58e3f0 to 0x58e41d), ours as one 32-byte constant
int FUN_0058e200(XaitOwner583950 *self, Node0058e200 *node) /* derived name */
{
    Value0058e200 *value =
        self->cursor.select(node) ? reinterpret_cast<Value0058e200 *>(self->cursor.value()) : 0;
    u8 *state = self->selectState(node);
    Node583950 *child = node->child;
    if (!child)
        return 0;
    switch (*state) {
    case 0:
        *state = 1;
        self->clearState(child);
        value->clip = AtomicRef0045c470<Object016b9108>();
        value->rotation20 = FLOAT4_POINT_ORIGIN;
        value->rotation30 = FLOAT4_POINT_ORIGIN;
        value->isChanged = 0;
        value->isFollowed = 0;
        value->time = 0.0f;
        value->duration = 0.0f;
    case 1: {
        self->dispatch(child);
        CallArguments583950 arguments = {node, value};
        self->frame->push(FUN_0058e710, arguments);
        self->unknownd8 = *state;
        break;
    }
    }
    Object016b9108 *object = lastClip(self->unknown1b0).get();
    const Part0058e200 *part = 0;
    bool isFollowed = false;
    if (object && static_cast<Clip0058e200 *>(object)->parts.size()) {
        part = static_cast<Clip0058e200 *>(object)->parts.at(0);
        isFollowed = part && part->kind >= 0x24 && part->kind <= 0x26;
    }
    const bool isStarted = isFollowed && !value->isFollowed;
    const bool isTurned = isFollowed && value->clip.get() != object;
    value->isFollowed = isFollowed;
    value->isChanged = value->clip.get() != object;
    value->clip.set(object);
    if (isStarted) {
        value->time = 0.0f;
        value->duration = part && part->duration >= 0.0f ? part->duration : node->duration;
    }
    if (isTurned) {
        value->rotation20 = self->unknown1a0;
        value->rotation30 = self->unknown190;
    }
    value->time += self->timeStep;
    return 0;
}
