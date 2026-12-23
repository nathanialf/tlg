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

/* derived names: the three names of a message, each a copy of its own: made
 * from the names first, then handed to the links (the base copies the event,
 * the sender and the name, `lock inc` at 0xcb6190, 0xcb61a6 and 0xcb61bc,
 * before it reads the links at 0xcb61e1); released in reverse after the
 * message is handed on */
struct Message00cb5f90 { /* derived name */

    Message00cb5f90(const Name &event, const Name &sender, const Name &argument)
        : event(event), sender(sender), argument(argument)
    {
    }

    Name event;
    Name sender;
    Name argument;
};

/* derived names: the trophy the name names unlocked: looked up by name
 * (bsearch over the table), and unless its id is out of range or already
 * unlocked, queued when the trophies are queueing (the first free slot of
 * 80 unless it is there) and "Trophy.Unlock" posted from "TrophySystem"
 * with the trophy's name (interned as a copy) through the links at +0xd0 of
 * the record the pointer at 0x5938c40 holds */
// NONMATCHING: 208/217 at the base's 882 bytes. The three names are copied into a value of their own
// before the links are read (the base's order: intern, three copies, the made name released, then
// the links). Two scheduling classes left: after the message's operator new the build forms the
// event's entry offset (`mov r15, r13; shl r15, 5`) before the message's count and vptr stores
// where the base copies rdx and rbx first and shifts after the stores (0xcb61fd to 0xcb6222); and
// the argument's release loads its slot (`mov rcx, [rbp-0x60]`) before `mov eax, -1` (0xcb6277)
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
    const Message00cb5f90 message(D_5945890, D_59458a0, Name(Name::intern(name)));
    D_5938c40->links->send(message.event, message.sender, message.argument);
}
