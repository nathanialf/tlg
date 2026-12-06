/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: the counted object of the reference at +0x18, as the
 * class whose vtable is at 0x16ccc98 lays it out (leaf_0137cf20.cpp): the
 * pointer at +0x10 handed to FUN_00951740, which releases it, and the 8
 * bytes after it cleared with it */
struct Object00951740; /* derived name */

void FUN_00951740(Object00951740 *object); /* derived name */

struct Session009530f0 : Counted00c14bc0 /* derived name */
{
    /* the pointer at +0x10 released and cleared with the word after it, as
     * the class's destructor does (leaf_0137cf20.cpp) */
    void close() /* derived name */
    {
        if (unknown10) {
            FUN_00951740(unknown10);
            unknown10 = 0;
            unknown18 = 0;
        }
    }

    Object00951740 *unknown10; /* +0x10 */
    u64 unknown18;             /* +0x18 */
};

/* derived names: the holder of the reference at +0x18; nothing else of it
 * is traced */
struct Holder009530f0 { /* derived name */
    u8 unknown0[0x18];
    AtomicRef0045c470<Session009530f0> session; /* +0x18 */
};

/* derived name: a held session is closed and the reference emptied */
void FUN_009530f0(Holder009530f0 *self) /* derived name */
{
    if (Session009530f0 *session = self->session.get()) {
        session->close();
        self->session.clear();
    }
}
