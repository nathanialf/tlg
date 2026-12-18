/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a 0x40-byte entry of the table at +0xe0 of the object
 * below (`shl rax, 6` at 0x1368497), its fraction at +0x20 */
struct Entry01368450 { /* derived name */
    u8 unknown0[0x20];
    float fraction; /* +0x20, derived name */
    u8 unknown24[0x1c];
};

/* derived names: the object at +0x1e0 of the one below, its distance at
 * +0xc8 */
struct Settings01368450 { /* derived name */
    u8 unknown0[0xc8];
    float distance; /* +0xc8, derived name */
};

/* derived names: FUN_01368450's object (FUN_007204d0 passes it four times):
 * two lines, each a start and an end point, the one at +0x20 taken at its
 * own fraction (+0x70), the one at +0xb0 at the fraction of the table's
 * entry at +0x1d8 while +0x1c4 is set */
struct Object01368450 { /* derived name */
    u8 unknown0[0x20];
    Float4 start; /* +0x20, derived name */
    Float4 end;   /* +0x30, derived name */
    u8 unknown40[0x30];
    float fraction; /* +0x70, derived name */
    u8 unknown74[0x3c];
    Float4 otherStart; /* +0xb0, derived name */
    Float4 otherEnd;   /* +0xc0, derived name */
    u8 unknownd0[0x10];
    Entry01368450 *entries; /* +0xe0, derived name */
    u8 unknowne8[0xdc];
    int useOther; /* +0x1c4, derived name */
    u8 unknown1c8[0x10];
    int entry; /* +0x1d8, derived name */
    u8 unknown1dc[0x4];
    Settings01368450 *settings; /* +0x1e0, derived name */
};

/* derived names: the point at the line's fraction, moved on along the line
 * by the settings' distance (the line's direction normalised, 0 when it is
 * too short); w the start's. Written through `out` (no `mov rax, rdi`). */
// NONMATCHING: 327 bytes against 333, 5/69 (round 2000S, 5 compiles): the loads and the
// subtractions in each arm are the base's; left: the start's w. The base loads it in each arm
// (`mov eax, [rsi+0xbc]` at 0x13684ae, `[rsi+0x2c]` at 0x13684e5) where InstCombine's
// FoldPHIArgLoadIntoPHI here makes one load from a phi of the two addresses (`lea rax` in each
// arm), after which BranchFolder merges the two arms' identical products (the base keeps the
// three `vmulss` by the fraction in each arm, its tail merged from 0x1368501). The fold is
// refused only when the load has a second use or a store follows it in its block
// (InstCombinePHI.cpp:247-282, 318-326): the lead is what else read or wrote there.
void FUN_01368450(Float4 *out, const Object01368450 *object) /* derived name */
{
    Float4 start;
    Float4 direction;
    Float4 along; /* derived name */
    if (object->useOther) {
        const float fraction = object->entries[object->entry].fraction;
        direction = Float4(object->otherEnd.x - object->otherStart.x,
                           object->otherEnd.y - object->otherStart.y,
                           object->otherEnd.z - object->otherStart.z, 0.0f);
        start = object->otherStart;
        along =
            Float4(direction.x * fraction, direction.y * fraction, direction.z * fraction, 0.0f);
    } else {
        const float fraction = object->fraction;
        direction = Float4(object->end.x - object->start.x, object->end.y - object->start.y,
                           object->end.z - object->start.z, 0.0f);
        start = object->start;
        along =
            Float4(direction.x * fraction, direction.y * fraction, direction.z * fraction, 0.0f);
    }
    const float dx = direction.x;
    const float dy = direction.y;
    const float dz = direction.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    float scale = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        scale = 1.0f / sqrtf(lengthSquared);
    const float distance = object->settings->distance;
    *out = Float4(start.x + along.x + distance * (dx * scale),
                  start.y + along.y + distance * (dy * scale),
                  start.z + along.z + distance * (dz * scale), start.w);
}
