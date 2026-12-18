/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdc60.h"

/* slot 16 of 0x16bdc60: the path the file was opened with made a name
 * (none for a null or empty path), looked up in the table at +0xb0 under
 * the lock at +0xa8 */
int Object016bdc60::FUN_00e5e450(SceFiosFH fh)
{
    const Name name(Name::intern(sceFiosFHGetPath(fh)));
    lockA8.lock();
    int result = 0;
    if (const Entry016bdc60 *entry = tableB0.find(name.index)) {
        if (entry->value < 0)
            result = -1;
        else if (entry->value != 0)
            result = 1;
    }
    lockA8.unlock();
    return result;
}
