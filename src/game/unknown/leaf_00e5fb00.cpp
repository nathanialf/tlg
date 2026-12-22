/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdc60.h"

/* derived names: an asynchronous read's callback: when the operation is
 * over (event 1), the path of the file it read made a name (the file is the
 * attributes' user tag), its value in the table at +0xb0 lowered under the
 * lock at +0xa8 (FUN_00e5e0c0 raised it), or, for an error, its top three
 * bits set, which leaves it negative (FUN_00e5e450 answers -1); then the
 * operation deleted. 0 always. */
int Object016bdc60::FUN_00e5fb00(void *context, SceFiosOp op, int event, int error)
{
    if (event == 1) {
        Object016bdc60 *self = static_cast<Object016bdc60 *>(context);
        const Name name(Name::intern(sceFiosFHGetPath(sceFiosOpGetAttr(op)->userTag)));
        self->lockA8.lock();
        int *value = self->tableB0.findValue(name.index);
        if (error) {
            if (value)
                __sync_fetch_and_or(value, 0xe0000000);
        } else {
            if (value)
                __sync_fetch_and_sub(value, 1);
        }
        self->lockA8.unlock();
        sceFiosOpDelete(op);
    }
    return 0;
}
