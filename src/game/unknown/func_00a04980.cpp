/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ce088.h"
#include "tlg_game_record008e3510.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a04980 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15a2c4a[14];

Name D_58265d0(D_15a2c4a, false);

/* derived names: an end of a path's record: an object over the root class
 * whose int at +0x50 marks the side the message is sent from (1) */
struct End00a04750 : Object016b9108 { /* derived name */
    u8 unknown24[0x50 - 0x24];
    int side; /* +0x50 */
};

/* derived names: a record whose one end is on side 1 and the other is not
 * posted as an Object016ce088 under the name above and the end's name: the
 * other end held at +0x18, the record copied from the side-1 end (reversed
 * when that is its second end). A copy goes to the dispatcher at 0x59396d0,
 * deleted when no receiver kept it. Nothing is posted when both ends or
 * neither are on side 1. */
// NONMATCHING: 558 bytes for 558, 111/125 in a mini (round 2730C). Left: registers: the base has the second
// end in rcx and the first in rdi (0xa04775, 0xa04779) and moves the end the message is sent from into rsi;
// here the two are the other way round
void FUN_00a04750(const Record008e3510 *record) /* derived name */
{
    Object016b9108 *first = record->first.get();
    Object016b9108 *second = record->second.get();
    Object016b9108 *from, *to;
    int reversed;
    if (static_cast<End00a04750 *>(first)->side == 1) {
        if (static_cast<End00a04750 *>(second)->side == 1)
            return;
        from = first;
        to = second;
        reversed = 0;
    } else {
        if (static_cast<End00a04750 *>(second)->side != 1)
            return;
        from = second;
        to = first;
        reversed = 1;
    }
    Object016ce088 message(D_58265d0, from->name, Name());
    message.other = to;
    FUN_00a04500(&message.record, record, reversed);
    Dispatcher00c644d0 *dispatcher = D_59396d0;
    Object016ce088 *copy = new Object016ce088(message);
    FUN_00c644d0(dispatcher, copy);
    if (copy->references == 0 || copy->references == RELEASED)
        delete copy;
}
