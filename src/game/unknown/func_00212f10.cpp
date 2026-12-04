/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"

/* derived names: FUN_00212f10 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then a list of 8 entries named from
 * strings, destroyed by the array destructor the compiler writes for it
 * (0x214710). FUN_0020e2a0 compares a name with each entry in turn and
 * keeps the position. */

/* an entry of 8 bytes, the name first: the initializer stores the name
 * only, and the destructor releases the name only (the second word not
 * traced) */
struct Entry00212f10 { /* derived name */

    template <size_t N> Entry00212f10(const char (&string)[N]) : name(string) {}

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

extern const char D_155fa0c[16];
extern const char D_155fa1c[10];
extern const char D_155fa26[10];
extern const char D_155fa30[13];
extern const char D_155fa3d[16];
extern const char D_156983a[4];
extern const char D_15a8f79[5];
extern const char D_15c7a8a[5];

/* the overlay's modes, by index (FUN_0020e2a0) */
static Entry00212f10 D_57ca0e0[] = {D_15c7a8a, D_15a8f79, D_155fa0c, D_155fa1c,
                                    D_156983a, D_155fa26, D_155fa30, D_155fa3d};

/* derived names: the record at +0x128 of the object at 0x57c9390, the
 * overlay (leaf_0020e400.cpp reads its mode) */
struct Member057c9390_128 { /* derived name */
    u8 unknown0[0xf8];
    int unknownF8;  /* +0xf8 */
    int mode;       /* +0xfc */
    u16 unknown100; /* +0x100 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x128];
    Member057c9390_128 *unknown128; /* +0x128 */
};

extern Object057c9390 *D_57c9390;

/* derived names: the script C function "Overlay_SetMode" (FUN_001db8b0
 * registers it through FUN_00c87e30, lea at 0x1dd40d): with exactly one
 * argument, a name, the overlay's mode becomes that name's index in
 * D_57ca0e0 (None, Boot, ContinueLoading, TitleLogo, End, Staffroll,
 * StaffrollFly, RegionLoadBlock), the int before it 0 and the short after
 * it 1; nothing for another name; no results. The C function's own name is
 * unknown. */
int FUN_0020e2a0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Name name = nameArgument(state, 1);
    if (count == 1) {
        for (int i = 0; i < 8; i++) {
            if (D_57ca0e0[i].name == name) {
                Member057c9390_128 *overlay = D_57c9390->unknown128;
                overlay->mode = i;
                overlay->unknownF8 = 0;
                overlay->unknown100 = 1;
                break;
            }
        }
    }
    return 0;
}
