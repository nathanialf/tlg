/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"

/* derived names: the reader of a saved buffer (leaf_013c8870.cpp) and a
 * value read from the source and pushed (its body not written) */
const char *FUN_013c8870(lua_State *s, void *data, size_t *size);
void FUN_00dcbd20(Source00dce910 *source);

/* derived name: a saved file's header: its tag ("KORE") and the version
 * it was saved with */
struct SaveHeader00de3540 { /* derived name */
    u8 tag[4];
    int version; /* +0x4 */
};

/* derived names: the values saved in a buffer read back into a table:
 * the buffer the second argument's userdata, the first argument a table or
 * a structure; a new table pushed, the header read and checked (its tag
 * "KORE", version 4), the values read, and the first argument's slot taken
 * out from under the result */
// NONMATCHING: 78/207, 710 bytes for 787 in a mini with vm-aux.cpp and hks_assert.cpp (round 2068S): the
// check is hksL_checktable's; the rest as below.
// Before round 2068S: 710 bytes for 787 single-unit (round 1626E, 3 compiles). The frame (the source at
// rbp-0x80 with no char array in it, the header at rbp-0x38 next to the guard) and the read loop
// (readBytes into the header, no fast path) are the base's. Left: (1; the base's only under the general reader of leaf_00deda10.cpp's note) hksi_hksL_checktable's type test
// (FUN_00deda10's open class: the base's `test dl, al; jne; and cl, al; jne`); (2) the tag's tests: the
// base tests K, O, R, E in turn from one 64-bit load of the header (the version its high half), the
// error's bytes from a dword and a byte load: separate branches whose byte loads GVN widened; here the
// tests are joined (K and O one 16-bit compare) and the version is reloaded after the error; (3)
// hksi_lua_remove: the base keeps the general index test and the moving loop (`mov edx, -2`, `or rdx,
// 1; xor`, a loop of one move), here -2 is folded (one move unrolled).
int FUN_00de3540(lua_State *s)
{
    void *buffer = toUserdataAt(s, 2);
    pop(s, 1);
    hksL_checktable(s, 1);
    Source00dce910 source = {s, FUN_013c8870, 0, buffer};
    FUN_00d91880(s, 8, 0);
    SaveHeader00de3540 header;
    readBytes(&source, &header, sizeof(header));
    if (header.tag[0] != 'K' || header.tag[1] != 'O' || header.tag[2] != 'R' ||
        header.tag[3] != 'E')
        FUN_00d9cfb0(source.state,
                     "File header is not valid. Tag is %c%c%c%c when it should be \"KORE\"",
                     header.tag[0], header.tag[1], header.tag[2], header.tag[3]);
    if (header.version != 4)
        FUN_00d9cfb0(source.state, "File was saved with version %d, but the runtime version is %d",
                     header.version, 4);
    FUN_00dcbd20(&source);
    hksi_lua_remove(source.state, -2);
    return 1;
}
