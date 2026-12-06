/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_libc.h"

/* derived names: what FUN_0045f4e0 finds under a node: a float at +0xb8
 * and, at +0x20, the flags a change of it marks (bit 1). The rest is not
 * traced. */
struct Found00ac33d0 { /* derived name */

    /* the float replaced when the new value is more than 0.0001 from it,
     * the change marked */
    void setValueb8(float value) /* derived name */
    {
        if (fabsf(valueb8 - value) > 0.0001f) {
            valueb8 = value;
            flags20 |= 2;
        }
    }

    u8 unknown0[0x20];
    u8 flags20; /* +0x20 */
    u8 unknown21[0x97];
    float valueb8; /* +0xb8 */
};

struct Node00ac33d0; /* derived name; not traced */

Found00ac33d0 *FUN_0045f4e0(Node00ac33d0 *node); /* derived name; not traced */

struct Body00ac33d0 { /* derived name */
    u8 unknown0[0x28];
    Node00ac33d0 *node28; /* +0x28 */
};

struct Owner00ac33d0 {   /* derived name */
    Body00ac33d0 *body0; /* +0x0 */
};

/* derived names: a soldier AI mode (the class whose vtable is at 0x16b36e0,
 * leaf_0138e5f0.cpp; leaf_00ac3390.cpp's Mode00ac3390) as far as its slot 5
 * reads it */
struct Mode00ac33d0 { /* derived name */
    u8 unknown0[0x8];
    Owner00ac33d0 *owner8; /* +0x8 */
    u8 unknown10[0x8];
    int state18; /* +0x18 */
    u8 unknown1c[0x4];
    AtomicRef0045c470<Object016b9108> held20; /* +0x20 */
    float unknown28;                          /* +0x28 */
    int unknown2c;                            /* +0x2c */
    void *unknown30;                          /* +0x30 */
    float saved38;                            /* +0x38 */
    int unknown3c;                            /* +0x3c */
};

/* derived names: slot 5 of the mode's vtable (0x16b36e0): the mode starts
 * over: its state cleared, its reference emptied, 3.0f at +0x28 and the
 * fields after it cleared; then the float of what FUN_0045f4e0 finds under
 * the owner's body's node is kept at +0x38 and set to 1000000.0f there. */
void FUN_00ac33d0(Mode00ac33d0 *self) /* derived name */
{
    self->state18 = 0;
    self->held20.clear();
    self->unknown28 = 3.0f;
    self->unknown2c = 0;
    self->unknown30 = 0;
    self->unknown3c = 0;
    Found00ac33d0 *found = FUN_0045f4e0(self->owner8->body0->node28);
    if (found) {
        self->saved38 = found->valueb8;
        found->setValueb8(1000000.0f);
    }
}
