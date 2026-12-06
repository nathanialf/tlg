/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object05945a38.h"
#include "tlg_math.h"

/* derived name: the record of Object016cd4d8's type (leaf_009957e0.cpp) */
extern Type00503fb0 *D_5822318;

/* derived names: the holder of four references to Object016cd4d8, 16 bytes
 * apart from +0x298; what lies between them is not traced */
struct Owner01384a40 { /* derived name */
    u8 unknown0[0x298];
    AtomicRef0045c470<Object016b9108> unknown298; /* +0x298 */
    u8 unknown2a0[0x8];
    AtomicRef0045c470<Object016b9108> unknown2a8; /* +0x2a8 */
    u8 unknown2b0[0x8];
    AtomicRef0045c470<Object016b9108> unknown2b8; /* +0x2b8 */
    u8 unknown2c0[0x8];
    AtomicRef0045c470<Object016b9108> unknown2c8; /* +0x2c8 */
};

/* derived name: the i-th of the four made objects set up: its quaternion
 * from a table of four (two turned a quarter about x, two near-identity
 * turns), the limits at +0x50 (-180, 180), 70 at +0x84 and the limits at
 * +0x70 (-70, 70) */
static inline void setUp(Object016cd4d8 *made, int i) /* derived name */
{
    const Float4A rotations[4] = {
        Float4A(-0.70710677f, 6.349144e-08f, -6.349144e-08f, 0.70710677f),
        Float4A(-0.70710677f, 1.0536713e-08f, -1.0536713e-08f, 0.70710677f),
        Float4A(0.016765567f, 0.010944813f, 0.22433208f, 0.97430706f),
        Float4A(-0.008638239f, -0.013827125f, 0.22434157f, 0.97437423f),
    };
    *reinterpret_cast<Float4A *>(&made->unknown30) = rotations[i];
    made->unknown50.x = -180.0f;
    made->unknown50.y = 180.0f;
    made->unknown84 = 70.0f;
    made->unknown70.x = -70.0f;
    made->unknown70.y = 70.0f;
}

/* derived name: each of the four references still empty is given a new
 * Object016cd4d8 made under the empty name and set up. The first argument
 * is not used. */
// NONMATCHING: module-only probe (with leaf_00cbc5a0.cpp, the empty name's release gone) 473 bytes
// against 471, everything equal but the loop: the first reference is kept in a register from its
// store and the next one loaded at the latch (GVN's load PRE: `jmp` into the loop, `lea rax,
// [r12+1]`), where the base loads references[i] at the top of each pass (`inc r12; cmp r12, 4`).
void FUN_01384a40(void *, Owner01384a40 *owner) /* derived name */
{
    AtomicRef0045c470<Object016b9108> *references[4] = {&owner->unknown298, &owner->unknown2a8,
                                                        &owner->unknown2b8, &owner->unknown2c8};
    for (int i = 0; i < 4; i++) {
        AtomicRef0045c470<Object016b9108> *reference = references[i];
        if (reference->get())
            continue;
        reference->set(
            static_cast<Object016cd4d8 *>(FUN_00cbc5a0(D_5945a38, D_5822318, Name(), 0)));
        setUp(static_cast<Object016cd4d8 *>(reference->get()), i);
    }
}
