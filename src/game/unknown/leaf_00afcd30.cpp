/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_animationcamera.h"
#include "tlg_game_object01388080.h"

/* derived names: the record at +0x2b0 of the world's object at +0x2e0: an
 * float at +0x268 the camera's +0x198 goes to */
struct Record05938c40_2b0 { /* derived name */
    u8 unknown0[0x268];
    float unknown268; /* +0x268 */
};

struct World05938c40_2e0 { /* derived name */

    void setUnknown268(float value) /* derived name */
    {
        record2b0->unknown268 = value;
    }

    u8 unknown0[0x2b0];
    Record05938c40_2b0 *record2b0; /* +0x2b0 */
};

/* derived names: a pair of floats */
struct Pair00afcd30 { /* derived name */
    float x, y;
};

/* derived names: what the view keeps at +0x4d0: an int, a pair of floats
 * (copied as one 8-byte move) and the float at +0x24 of the camera's view
 * at +0xa0 */
struct ViewState00afcd30 { /* derived name */
    int unknown0;          /* +0x0 */
    Pair00afcd30 pair4;    /* +0x4 */
    float unknownc;        /* +0xc */
};

/* derived names: the camera record's node (+0x98) as slot 11 reads it, and
 * the node slot 11 is handed, the state at +0x4d0 copied from the one to
 * the other; the values are read before the first is stored */
struct View00afcd30 : public Object016b85e0 { /* derived name */

    void setState(int value, Pair00afcd30 pair, float unknownc) /* derived name */
    {
        state.unknown0 = value;
        state.pair4 = pair;
        state.unknownc = unknownc;
    }

    u8 unknown238[0x298];
    ViewState00afcd30 state; /* +0x4d0 */
};

/* the record's node takes the state unless bit 2 of the record's byte at
 * +0x1131 keeps it */
static inline void setView(Cameras057c9390 *cameras, int value,
                           Pair00afcd30 pair, /* derived name */
                           float unknownc)
{
    if (!(cameras->flags1131 & 4))
        static_cast<View00afcd30 *>(cameras->node98)->setState(value, pair, unknownc);
}

/* slot 11 of AnimationCamera (the vtable's 0x16b4730): the references at
 * +0x168, +0x1a0 and +0x1a8 emptied; unless bit 2 of the record's byte at
 * +0x1131 is set, the record's node takes the view's state at +0x4d0 with
 * the camera's float at +0xc4 (its view at +0xa0); the world's record takes the camera's
 * float at +0x198, and +0x190 is cleared */
void FUN_00afcd30(AnimationCamera *self, const View00afcd30 *view) /* derived name */
{
    self->held168.clear();
    self->held1a0.clear();
    self->held1a8.clear();
    setView(self->cameras28, view->state.unknown0, view->state.pair4, self->viewA0.unknown24);
    D_5938c40->world->Environment->setUnknown268(self->unknown198);
    self->unknown190 = 0.0f;
}
