/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_makebuffer.h"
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

/* derived name: the vtable at 0x16ba1f8 (its one object at 0x17ac830)
 * holds it in slot 1; the first argument is not used */
struct Handler00d24510; /* derived name */

/* derived names: for an object with something at +0x80: when the renderer
 * exists, the element at +0xa8 gets its bit 0 of +0x80 and an object of kind
 * 9 when it has none yet (makeBufferObject); then an object whose source's
 * buffer has no +0x78 and no data gets bit 0 of +0x16 and of +0x38, and any
 * other is handed to slot 8 of D_5938c40's +0x48 when there is one, as a
 * tail call. Both functions below are this body. */
static inline void handOver(Object016ba190 *self) /* derived name */
{
    if (!self->held80.get())
        return;
    if (self->helda8.get() && D_5835fb0) {
        static_cast<Object016baa48 *>(self->helda8.get())->unknown80 |= 1;
        makeBufferObject(static_cast<Object016baa48 *>(self->helda8.get()), 9);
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

/* derived name: called by FUN_009597e0 on the object it has set up */
void FUN_00d243e0(Object016ba190 *self)
{
    handOver(self);
}

void FUN_00d24510(Handler00d24510 *, Object016ba190 *self) /* derived name */
{
    handOver(self);
}
