/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object0136f730.h"

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

class Node00811730;

/* derived names: the part at +0x40 of a node: the counted reference to the
 * node's child at +0x58. The rest is not traced. */
struct Part00811730 { /* derived name */
    u8 unknown0[0x58];
    AtomicRef0045c470<Node00811730> child58; /* +0x58 */
};

/* derived names: a node the object below copies: its part at +0x40 and an
 * int at +0x168 cleared when its child is replaced. The rest is not
 * traced. */
class Node00811730 : public Object016b9108 /* derived name */
{
  public:
    Node00811730 *child() const /* derived name */
    {
        return part40 ? part40->child58.get() : 0;
    }

    void setChild(Node00811730 *child) /* derived name */
    {
        if (part40) {
            part40->child58.set(child);
            unknown168 = 0;
        }
    }

    u8 unknown24[0x1c];
    Part00811730 *part40; /* +0x40 */
    u8 unknown48[0x120];
    int unknown168; /* +0x168 */
};

/* derived names: tlg_game_object0136f730.h's object as this function reads
 * it: the four sources at +0x38, the four copies at +0x58 and the four
 * originals kept at +0x78 (one class with Object0136f730, to be merged
 * there) */
struct Object00811730 { /* derived name */
    u8 unknown0[0x28];
    void *unknown28; /* +0x28 */
    u8 unknown30[0x8];
    Node00811730 *source38[4];                 /* +0x38 */
    AtomicRef0045c470<Node00811730> copy58[4]; /* +0x58 */
    AtomicRef0045c470<Node00811730> kept78[4]; /* +0x78 */
};

/* derived name: a copy of the object made with the next value of the
 * counter, none for no object or one whose type may not be copied (as
 * leaf_00d8fb80.cpp makes its own) */
static inline Node00811730 *copyOf(Node00811730 *source) /* derived name */
{
    Object016b9108 *copy = 0;
    if (source && !(source->type->flags & 2))
        copy = FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return static_cast<Node00811730 *>(copy);
}

/* derived names: each of the four sources not yet kept is kept, copied, its
 * child copied into the copy, and the pair handed to FUN_008113a0 */
void FUN_00811730(Object00811730 *self) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        if (!self->kept78[i].get() && self->source38[i]) {
            self->kept78[i].set(self->source38[i]);
            self->copy58[i].set(copyOf(self->source38[i]));
            if (self->source38[i]) {
                Ref00503fb0<Node00811730> child(self->source38[i]->child());
                if (child.get())
                    self->copy58[i].get()->setChild(copyOf(child.get()));
            }
            FUN_008113a0(self->unknown28, self->kept78[i].get(), self->copy58[i].get());
        }
    }
}
