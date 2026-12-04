/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"

/* derived name: the target's class, one over the reference's (`cmp r13,
 * rbx` at 0x78ed54, the new pointer first); not traced */
struct Object0078ecf0 : Object016b9108 {};

/* derived names: what a record names: a counted reference and a word read
 * with it (+0x78 and +0x80 of the record: both loaded before the count is
 * raised, `mov r13, [r12+0x78]; mov rsi, [r12+0x80]` at 0x78ed07) */
struct Target0078ecf0 { /* derived name */
    Ref00503fb0<Object0078ecf0> object;
    u64 unknown8;
};

/* derived names: the 0x90-byte records of the array at +0x5670 of
 * FUN_0078e160's object (`lea rsi, [rax+rax*8]; shl rsi, 4`): a point
 * first; the other fields are not traced */
struct Record0078ecf0 { /* derived name */
    float x;
    float y;
    float z;
    u8 unknownc[0x6c];
    Target0078ecf0 target; /* +0x78 */
    u8 unknown88[0x8];
};

/* derived names: the object FUN_0078e160 and FUN_0078ef00 aim; only the
 * fields set here are traced */
struct Owner0078ecf0 { /* derived name */

    /* the target's word and object, in the order of the members they set
     * (the word is read before the object's copy is raised, 0x78ed0c): the
     * object by compare-and-swap, then the word; the copy's reference is
     * released when the setter returns (0x78edf3, before the distance) */
    void setTarget(u64 word, Ref00503fb0<Object0078ecf0> object) /* derived name */
    {
        held108.set(object.get());
        unknown100 = word;
    }

    u8 unknown0[0x100];
    u64 unknown100;                            /* +0x100: the target's word */
    AtomicRef0045c470<Object016b9108> held108; /* +0x108: the target's object */
    float distance;                            /* +0x110 */
    u8 unknown114[0xc];
    Float4A point; /* +0x120 */
};

/* derived name: the record's target taken, the distance from the record's point to the given one
 * kept (the square root's estimate under -ffast-math: `vrsqrtss`, zero for
 * zero) and the point kept */
void FUN_0078ecf0(Owner0078ecf0 *self, const Record0078ecf0 *record,
                  Float4A point) /* derived name */
{
    self->setTarget(record->target.unknown8, record->target.object);
    const float dx = point.x - record->x;
    const float dy = point.y - record->y;
    const float dz = point.z - record->z;
    self->distance = sqrtf(dx * dx + dy * dy + dz * dz);
    self->point = point;
}
