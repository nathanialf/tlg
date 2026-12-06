/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the game record's chain to the byte tested here (the
 * record at 0x57c9390, its member at +0x38, that one's at +0x900) */
struct State057c9390_38_900 { /* derived name */
    u8 unknown0[0x41];
    bool unknown41; /* +0x41 */
};

struct Object057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    State057c9390_38_900 *unknown900; /* +0x900 */
};

struct Record00ad8820 { /* derived name */
    u8 unknown0[0x38];
    Object057c9390_38 *unknown38; /* +0x38 */
};

extern Record00ad8820 *D_57c9390;

extern Type00503fb0 *D_5820840; /* derived name: the children's type wanted */
extern const Name D_582d370;    /* derived name: the name whose child gets 1.0 at +0x4a4 */

/* derived name: a child node of the type at 0x5820840: slot 14 called with
 * 0, the float at +0x4a4 */
class Node00ad8820 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14(int value); /* derived name; not traced */

    u8 unknown238[0x26c];
    float unknown4a4; /* +0x4a4 */
};

struct Object00ad8820 { /* derived name */
    u8 unknown0[0xb];
    bool found;    /* +0xb */
    bool notFound; /* +0xc */
    u8 unknownd[3];
    int unknown10; /* +0x10 */
    u8 unknown14[8];
    float unknown1c; /* +0x1c */
    u8 unknown20[0x60];
    Object016b85e0 *node; /* +0x80 */
};

/* derived name: once, whether the node holds children of the type at
 * 0x5820840 (each one's slot 14 called with 0, and the one named by
 * 0x582d370 given 1.0 at +0x4a4), under the world's reader lock; the
 * answer in the bytes at +0xb and +0xc and 30.0 at +0x1c */
void FUN_00ad8820(Object00ad8820 *self) /* derived name */
{
    if (self->found || self->notFound)
        return;
    bool found;
    if (D_57c9390->unknown38->unknown900->unknown41) {
        found = false;
    } else if (self->unknown10 < 5) {
        found = false;
    } else if (Object016b85e0 *node = self->node) {
        D_5938c40->world->lockRead();
        int count = 0;
        for (Ref00503fb0<Object016b85e0> *it = node->children, *last = it + node->childCount;
             it != last; ++it) {
            Object016b85e0 *child = it->get();
            if (!child || !child->isKindOf(D_5820840))
                continue;
            Node00ad8820 *typed = static_cast<Node00ad8820 *>(child);
            typed->slot14(0);
            if (typed->name210 == D_582d370)
                typed->unknown4a4 = 1.0f;
            ++count;
        }
        D_5938c40->world->unlockRead();
        found = count != 0;
    } else {
        found = false;
    }
    self->found = found;
    self->notFound = !found;
    self->unknown1c = 30.0f;
}
