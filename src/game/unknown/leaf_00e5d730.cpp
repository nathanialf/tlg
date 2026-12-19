/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdc60.h"

/* derived names: slot 4 of the vtable at 0x16bdc60: the file closed, then,
 * under the lock at +0xa8, the entry of the path it was opened with taken
 * out of the table at +0xb0 (the path made a name for the lookup and given
 * back before the lock is); an error's text is dumped into a 0x40-byte
 * local. */
void Object016bdc60::FUN_00e5d730(s64 fh)
{
    const int result = sceFiosFHCloseSync(0, fh);
    lockA8.lock();
    tableB0.remove(Name(Name::intern(sceFiosFHGetPath(fh))).index);
    lockA8.unlock();
    if (result < 0) {
        char message[0x40];
        sceFiosDebugDumpError(result, message, sizeof message);
    }
}
