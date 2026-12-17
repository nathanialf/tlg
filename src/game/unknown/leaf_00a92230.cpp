/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: a part a tracker follows: the name of the node that
 * stands for it at +0x28 (compared with each child's name at +0x210) */
struct Part00a92230 { /* derived name */
    u8 unknown0[0x28];
    Name name; /* +0x28 */
};

/* derived names: the nine parts, an array at +0x38 of the object at +0x8e8
 * of the world's member at +0x38 */
struct Parts00a92230 { /* derived name */
    u8 unknown0[0x38];
    Array05943280<Part00a92230 *> parts; /* +0x38 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x8e8];
    Parts00a92230 *parts; /* +0x8e8 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;

/* derived names: the component of the type the pointer at 0x5946a58 holds,
 * read here for the 16 bytes at +0x130 (an aligned copy) */
struct Mover00a92230 : Object01343880 { /* derived name */
    u8 unknown34[0xfc];
    Float4A velocity; /* +0x130 */
};

/* derived names: the last four positions and velocities of a part, the
 * newest first (each shifted down one before it is stored), 0xa0 bytes */
struct History00a92230 {   /* derived name */
    Float4A positions[4];  /* +0x0 */
    Float4A velocities[4]; /* +0x40 */
    u8 unknown80[0x20];
};

/* derived names: what the tracker keeps for one name, 0x5e0 bytes: the
 * name's index and the nine parts' histories */
struct Slot00a92230 { /* derived name */
    unsigned name;    /* +0x0 */
    u8 unknown4[0xc];
    History00a92230 histories[9]; /* +0x10 */
    u8 unknown5b0[0x30];
};

/* derived names: ten slots from +0x10; the rest is not traced (FUN_002266a0
 * calls FUN_00a92230 ten times) */
struct Tracker00a92230 { /* derived name */

    /* the slot of a name, or null */
    Slot00a92230 *slotOf(unsigned name) /* derived name */
    {
        for (int i = 0; i < 10; ++i) {
            if (slots[i].name == name)
                return &slots[i];
        }
        return 0;
    }

    void FUN_00a92230(unsigned name); /* derived name */

    u8 unknown0[0x10];
    Slot00a92230 slots[10]; /* +0x10 */
};

extern Type00503fb0 *D_5939080;       /* derived name: the node's type */
extern Type00503fb0 *D_5948b00;       /* derived name */
extern Type00503fb0 *D_59473c8;       /* derived name */
extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived names: the slot of the name, when there is one, takes the newest
 * position and velocity of each of the nine parts: the node the name names
 * (a node of D_5939080's type this thread may use), its first child of
 * D_5948b00's type with a child of D_59473c8's type found by FUN_00c57870,
 * and that child's child named as the part, looked up under the world's
 * read lock */
// NONMATCHING: 205/216, 933 bytes for 933, in a mini with func_00503fb0.cpp and func_00cbb000.cpp
// (round 1423C: the part's name read once before the child loop, the children walked by pointer,
// the parts counted by a size_t from the histories' sizeof; the base's `shl 0x20; sar 0x1d` is
// at(int) over a 64-bit counter; round 1566D, 1 compile: 210/216, the children's pointer and `end`
// taken before the part's name, the base's load order). Left: registers only, the node in r14 (the
// part's register) for the base's r13 (the counter's register). Next: what gives the node and the
// counter one register
void Tracker00a92230::FUN_00a92230(unsigned name)
{
    Slot00a92230 *slot = slotOf(name);
    if (!slot)
        return;

    Parts00a92230 *parts = D_57c9390->unknown38->parts;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(D_17ac870[name].record18);
    if (!node || !((node->flags16 & 4) || threadMayUse()) || !node->isKindOf(D_5939080))
        return;

    Object016b85e0 *body = 0;
    const unsigned count = node->children.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016b85e0 *child = node->childAt(i);
        if (child->isKindOf(D_5948b00)) {
            body = FUN_00c57870(child, D_59473c8, 0);
            if (body)
                break;
        }
    }
    if (!body)
        return;

    for (size_t k = 0; k < sizeof(slot->histories) / sizeof(slot->histories[0]); ++k) {
        Part00a92230 *part = parts->parts.at(k);
        D_5938c40->world->lockRead();
        Object016b85e0 *found = 0;
        const Ref00503fb0<Object016b9108> *c = body->children.begin();
        const Ref00503fb0<Object016b9108> *end = c + body->children.size();
        const unsigned key = part->name.index;
        for (; c != end; ++c) {
            Object016b85e0 *child = static_cast<Object016b85e0 *>(c->get());
            if (child && child->name210.index == key) {
                found = child;
                break;
            }
        }
        D_5938c40->world->unlockRead();
        if (!found)
            continue;
        History00a92230 &history = slot->histories[k];
        history.positions[3] = history.positions[2];
        history.positions[2] = history.positions[1];
        history.positions[1] = history.positions[0];
        history.positions[0] = found->unknown120;
        if (Mover00a92230 *mover = static_cast<Mover00a92230 *>(found->component(D_5946a58))) {
            history.velocities[3] = history.velocities[2];
            history.velocities[2] = history.velocities[1];
            history.velocities[1] = history.velocities[0];
            history.velocities[0] = mover->velocity;
        }
    }
}
