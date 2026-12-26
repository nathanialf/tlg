/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_trophies00cb5f90.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"

extern const char D_15b42f6[14]; /* "Trophy.Unlock" */
extern const char D_15b4304[13]; /* "TrophySystem" */

int FUN_00cb5f80(const void *a, const void *b); /* derived name */

/* derived names: the trophy the name names unlocked: looked up by name
 * (bsearch over the table), and unless its id is out of range or already
 * unlocked, queued when the trophies are queueing (the first free slot of
 * 80 unless it is there) and "Trophy.Unlock" posted from "TrophySystem"
 * with the trophy's name (interned as a copy) through the links at +0xd0 of
 * the record the pointer at 0x5938c40 holds: the message made first, its
 * three names copied (`lock inc` at 0xcb6190, 0xcb61a6 and 0xcb61bc) before
 * the links are read (0xcb61e1), then handed on as a copy */
// NONMATCHING: 212/217 at the base's 882 bytes, three of the five the link's own address forms. One
// scheduling class left: after the message's operator new the build forms the event's entry offset
// (`mov r15, r13; shl r15, 5`) before the message's count and vptr stores where the base copies rdx
// and rbx first and shifts after the stores (0xcb61fd to 0xcb6222), as it does in every message
// whose shifted index only the `lock inc` reads (no rowed function has one)
void FUN_00cb5f90(Trophies00cb5f90 *self, const char *name) /* derived name */
{
    const TrophyTable00cb5f90 *table = self->table180;
    if (!table)
        return;
    Trophy00cb5f90 key;
    key.name = name;
    const Trophy00cb5f90 *trophy = static_cast<const Trophy00cb5f90 *>(
        bsearch(&key, table->trophies, table->count, sizeof(Trophy00cb5f90), FUN_00cb5f80));
    if (!trophy)
        return;
    const int id = trophy->id;
    if (id < 0 || self->count188 <= id)
        return;
    if (self->flags.bits[id >> 5] & (1u << (id & 31)))
        return;
    if (self->queueing0) {
        self->lock170->lock();
        for (int i = 0; i < 80; ++i) {
            if (self->queue4[i] == id)
                break;
            if (self->queue4[i] == -1) {
                self->queue4[i] = id;
                break;
            }
        }
        self->lock170->unlock();
    }
    static Name D_5945890(D_15b42f6, false);
    static Name D_59458a0(D_15b4304, false);
    const Object016a7620 message(D_5945890, D_59458a0, Name(Name::intern(name)));
    D_5938c40->links->sendCopy(message);
}
