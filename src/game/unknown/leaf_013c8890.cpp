/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the bytes a dump collects: the block at +0x0, its capacity
 * at +0x8, the count at +0x10 and the state whose allocator gives the block
 * at +0x18 */
struct DumpBuffer013c8890 {  /* derived name */
    char *data;              /* +0x0 */
    size_t capacity;         /* +0x8 */
    size_t size;             /* +0x10 */
    HksState00dd1740 *state; /* +0x18 */

    /* appends a byte; a full buffer first doubles its capacity (a new
     * block from FUN_013bd790 with the tag 21, the bytes copied, the old
     * block freed through the allocator) */
    void push(const char &c) /* derived name */
    {
        if (size == capacity) {
            const size_t doubled = capacity * 2;
            char *block = static_cast<char *>(FUN_013bd790(state, doubled, 21));
            memcpy(block, data, capacity);
            externalFree(state, data, capacity, 21);
            data = block;
            capacity = doubled;
        }
        data[size] = c;
        ++size;
    }
};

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
