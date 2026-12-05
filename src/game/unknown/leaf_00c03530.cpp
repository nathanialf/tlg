/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_types.h"

/* derived names: FUN_00c03530 builds a record tagged "XFOC" (the four bytes
 * at +0x0) in place: the source at +0x18, the callbacks at +0x48 and the
 * target at +0xf0 from its arguments, the rest cleared, then a list of 64
 * pointers made room for (+0xf8). FUN_00c024a0 and FUN_00c03090 build one
 * on their stacks. */
struct Record00c03530 /* derived name */
{
    Record00c03530(void *source, void *target, void *callbacks);

    u32 tag;        /* +0x0 */
    float unknown4; /* +0x4 */
    int unknown8;   /* +0x8 */
    float unknownc; /* +0xc */
    u64 unknown10;  /* +0x10 */
    void *source;   /* +0x18 */
    u8 unknown20[0x8];
    u64 unknown28; /* +0x28 */
    u64 unknown30; /* +0x30 */
    int unknown38; /* +0x38 */
    u8 unknown3c[0x4];
    u64 unknown40;   /* +0x40 */
    void *callbacks; /* +0x48 */
    u8 unknown50[0x88];
    int unknownd8; /* +0xd8 */
    u8 unknowndc[0x14];
    void *target;               /* +0xf0 */
    Array01343a80<void *> list; /* +0xf8 */
};

Record00c03530::Record00c03530(void *source_, void *target_, void *callbacks_)
    : tag(0x434f4658), unknown4(0.0f), unknown8(-1), unknownc(0.0f), unknown10(0), source(source_),
      unknown28(0), unknown30(0), unknown38(0), unknown40(0), callbacks(callbacks_), unknownd8(0),
      target(target_)
{
    list.clear(64);
}
