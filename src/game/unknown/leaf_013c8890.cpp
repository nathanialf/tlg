/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_hks_dump.h"

/* FUN_013c8890: a writer in lua_Writer's form (the state unused): the bytes
 * appended to the buffer one at a time; 0 */
int FUN_013c8890(lua_State *, const void *bytes, size_t size, void *user) /* derived name */
{
    DumpBuffer013c8890 *buffer = static_cast<DumpBuffer013c8890 *>(user);
    const char *from = static_cast<const char *>(bytes);
    for (; size != 0; --size)
        buffer->push(*from++);
    return 0;
}
