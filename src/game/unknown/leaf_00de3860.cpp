/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_dump.h"
#include "tlg_hks_string.h"

/* derived name: Lua's luaG_runerror by its arguments (FUN_00d9cfb0) */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* derived names: the header a dump starts with: the tag "KORE" and the
 * format's version (bytes and an int stored one by one at 0xde39b3) */
struct DumpHeader00de3860 {
    char magic[4];
    int version;
};

/* FUN_00de3860: a script C function: the table or struct of its first
 * argument dumped into the buffer its third argument holds (a userdata or a
 * light userdata, read before the second is popped), the dumper's reference
 * table made under it at the frame's second slot, the header written first;
 * the buffer's bytes pushed as a string; one result. derived name */
int FUN_00de3860(lua_State *state)
{
    DumpBuffer013c8890 *buffer = static_cast<DumpBuffer013c8890 *>(toUserdataAt(state, 3));
    hksi_lua_pop(state, 1);
    hksL_checktable(state, 1);
    ChunkDumper00dcef50 dumper = {state, 0, FUN_013c8890, 0, buffer, 0, 0, 0, 0};
    FUN_00d91880(state, 0, 8);
    hksi_lua_insert(state, 2);
    DumpHeader00de3860 header;
    header.magic[0] = 'K';
    header.magic[1] = 'O';
    header.magic[2] = 'R';
    header.magic[3] = 'E';
    header.version = 4;
    if (dumper.writer(dumper.state, &header, sizeof(header), dumper.data))
        FUN_00d9cfb0(dumper.state, "Error writing to file");
    FUN_00dcf1c0(&dumper);
    FUN_013aacc0(state, buffer->data, buffer->size);
    return 1;
}
