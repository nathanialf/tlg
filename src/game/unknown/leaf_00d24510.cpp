/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7108.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object016baa48.h"

/* derived names: the object an Object016ba190 holds at +0x80, its buffer
 * object at +0x48 */
struct Source00d24510 : Object016b9108 { /* derived name */
    u8 unknown24[0x48 - 0x24];
    Object016baa48 *buffer; /* +0x48 */
};

/* derived name: what D_5938c40 holds at +0x48 (tlg_game_object01388080.h's
 * Holder0139d9f0), as far as its slot 8, which is handed the object */
class Listener00d24510 /* derived name */
{
  public:
    virtual void slot0();                       /* derived name; not traced */
    virtual void slot1();                       /* derived name; not traced */
    virtual void slot2();                       /* derived name; not traced */
    virtual void slot3();                       /* derived name; not traced */
    virtual void slot4();                       /* derived name; not traced */
    virtual void slot5();                       /* derived name; not traced */
    virtual void slot6();                       /* derived name; not traced */
    virtual void slot7();                       /* derived name; not traced */
    virtual void slot8(Object016ba190 *object); /* derived name */
};

/* derived names: the object the pointer at 0x5938c40 holds, seen from
 * here: its +0x48 */
struct Game00d24510 { /* derived name */
    u8 unknown0[0x48];
    Listener00d24510 *unknown48; /* +0x48 */
};

extern Game00d24510 *D_5938c40;

struct Object05835fb0; /* derived name; leaf_00dfa570.cpp */
extern Object05835fb0 *D_5835fb0;

/* derived names: fills the object from the element (0xb89580, not
 * written; leaf_00b8a230.cpp); true when it could */
int FUN_00b89580(Object016b7108 *self, Object016baa48 *source, int unknown2, int unknown3,
                 void *unknown4, int unknown5);

/* derived name: the vtable at 0x16ba1f8 (its one object at 0x17ac830)
 * holds it in slot 1; the first argument is not used */
struct Handler00d24510; /* derived name */

/* derived names: for an object with something at +0x80: when the renderer
 * exists, the element at +0xa8 gets its bit 0 of +0x80 and, when it has
 * no object yet, one made and filled from it (FUN_00b89580 with 9, 1, 0, 0;
 * deleted when that fails); then an object whose source's buffer has no
 * +0x78 and no data gets bit 0 of +0x16 and of +0x38, and any other is
 * handed to slot 8 of D_5938c40's +0x48 when there is one, as a tail call */
// NONMATCHING: 290 bytes against 296, every instruction the base's but one load: the base keeps the first read
// of +0x80 (rax) for the paths that skip the element and reads it again only where the element's paths join
// (0xd245c6), GVN's load PRE with one unavailable predecessor (GVN.cpp:1598 of 3.7.1); this build's element paths
// reach the outer join apart, so +0x80 is read again there on every path and the first read is a `cmp` (1 compile,
// round 1105D). Round 1677E (2 diagnostics, source unchanged): FUN_00d243e0 (296 bytes, the function before
// this one) is this body with the object in rdi, the same reload at its join (0xd24496); it waits on this
// residual. Reading of the base's shape: ALL the element's paths (null, has an object, made, deleted) meet
// in ONE block that holds only the reload, and the two skipping edges bring the first read: GVN's load PRE
// needs exactly one unavailable predecessor and does not make such a block, JumpThreading's
// SimplifyPartiallyRedundantLoad does (it splits every unavailable predecessor into one block and loads
// there), and it runs only on a load that feeds the join's own conditional branch. So when JumpThreading
// ran the second read of +0x80 was TESTED at the join (a test later proved away). Two forms that fold
// before JumpThreading, excluded by bytes: `held80 ? cast(held80) : 0` before the buffer's read; the held
// pointer as a non-primary base of the source (a null-checked downcast): both 290 bytes, as before.
void FUN_00d24510(Handler00d24510 *, Object016ba190 *self) /* derived name */
{
    if (!self->held80.get())
        return;
    if (self->helda8.get() && D_5835fb0) {
        static_cast<Object016baa48 *>(self->helda8.get())->unknown80 |= 1;
        Object016baa48 *element = static_cast<Object016baa48 *>(self->helda8.get());
        if (element && !element->object()) {
            Object016b7108 *object = new Object016b7108;
            if (FUN_00b89580(object, element, 9, 1, 0, 0))
                element->setObject(object);
            else
                delete object;
        }
    }
    Object016baa48 *buffer = static_cast<Source00d24510 *>(self->held80.get())->buffer;
    if (!buffer->buffer.buffer && !buffer->data()) {
        self->flags16 |= 1;
        self->renderableFlags |= 1;
        return;
    }
    if (D_5938c40->unknown48)
        D_5938c40->unknown48->slot8(self);
}
