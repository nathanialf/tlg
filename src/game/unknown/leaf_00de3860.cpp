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
// NONMATCHING: 58/137, 503 bytes for 520 in a mini with vm-aux.cpp and hks_assert.cpp (round 2068S): the
// check is hksL_checktable's (equal); the rest as below.
// Before round 2068S: 43/137 single-unit, 508 bytes against 520 (round 1693E; 57/137 under the general reader of
// leaf_00deda10.cpp's note; 44/137 at 519 in round 1093D, 1 compile): the first 32 instructions
// are the base's. Then hksi_hksL_checktable's type test, FUN_00deda10's class (the base branches on
// (not 9 or 10) and 5, then (not 9 or 10) and 12; here 5 and 12 joined in one `or`). Then the insert: the
// base holds 1 - index as -1 in ebx from before the table's creation (`mov ebx, 0xffffffff`, `lea rcx,
// [rdx+rbx]`) and keeps both bound tests; here the index is folded (one test against 0x80000000).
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
