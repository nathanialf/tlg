/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_fadeslot00ff5c30.h"
#include "tlg_math.h"

/* derived names: the object FUN_00fd9090 reads through +0x8, as far as it
 * reads it: a word at +0x268 tested for 0 */
struct Owner00fd9090 /* derived name */
{
    u8 unknown0[0x268];
    int unknown268; /* +0x268 */
};

/* derived names: the object FUN_00fd9090 is called on (from five sites in
 * 0xfcecc0 to 0xfd01ca), as far as it reads it */
struct Object00fd9090 /* derived name */
{
    u8 unknown0[8];
    Owner00fd9090 *owner; /* +0x8 */
    u8 unknown10[0x20];
    Float4A rotation; /* +0x30 */
    u8 unknown40[0x32c];
    float unknown36c; /* +0x36c */
};

/* derived names: a debug line at a screen position (704, 74), a guarded
 * local static (its guard at 0x5acf360). The same static, under the same
 * guard, is constructed at each debug line of the caller FUN_00fce150
 * (0xfce4a9, 0xfce4f4, 0xfce53f on, and at 0xfd17xx), and no instruction of
 * the game's text reads 0x5acf370 to 0x5acf37f: it is the position of an
 * inline debug helper of this unit whose drawing the release build leaves
 * out, so only the static's construction is left at each line */
static inline void debugLine() /* derived name */
{
    /* the debug build draws at it; the release build only constructs it */
    static const Float4 position(704.0f, 74.0f, 0.0f, 1.0f);
}

/* derived names: with the owner's word set, the point handed to
 * FUN_0135b050 with the rotation at +0x30 (as an aligned copy) and the
 * float at +0x36c raised by 17, a debug line before and after */
// NONMATCHING: 223 bytes against 265, the static's construction only: the
// base stores it as `mov dword` 704.0, `mov dword` 74.0 and a `mov qword` of
// (0, 1.0) (0xfd90fe to 0xfd9112, the guard's address in rdi first) where the
// unit makes one 16-byte constant (`vmovaps` from the pool). The static is
// constructed by debugLine() here and at every debug line of FUN_00fce150
// (one guard for all) and read nowhere in the executable; its type (two
// floats and a pair, as the stores split it) is open. The rest, both guards
// included, is in the base's order.
void FUN_00fd9090(Object00fd9090 *self, const Float4 &point) /* derived name */
{
    if (self->owner->unknown268 == 0)
        return;
    const Float4A aligned(point.x, point.y, point.z, point.w);
    FUN_0135b050(&self->rotation, &aligned);
    debugLine();
    self->unknown36c += 17.0f;
    debugLine();
}
