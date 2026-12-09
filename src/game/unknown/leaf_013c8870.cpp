/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: a saved buffer as its userdata holds it: the bytes and
 * their count (+0x10), the count cleared once the bytes are handed out */
struct SavedBuffer013c8870 { /* derived name */
    const char *data;
    u8 unknown8[8];
    size_t size; /* +0x10 */
};

/* derived name: a lua_Reader over a saved buffer (FUN_00de3540 stores it in
 * its source with the buffer as the data): the whole buffer the first time,
 * nothing after */
const char *FUN_013c8870(lua_State *, void *data, size_t *size)
{
    SavedBuffer013c8870 *buffer = static_cast<SavedBuffer013c8870 *>(data);
    const size_t left = buffer->size;
    if (!left)
        return 0;
    *size = left;
    buffer->size = 0;
    return buffer->data;
}
