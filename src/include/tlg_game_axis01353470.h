/* src/include/tlg_game_axis01353470.h: a rotation's axes as the game's units
 * take them from FUN_01353470 and FUN_013533f0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_AXIS01353470_H
#define TLG_GAME_AXIS01353470_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the x and y axes of a rotation (x, y, z, w), each written
 * to four floats at the first argument (rdi, never handed back in rax; its w
 * the unit vector's, stored as a word), the rotation read from the second
 * (rsi). Defined in func_004cd040.cpp. */
void FUN_01353470(Float4 *axis, const Float4A &rotation); /* derived name: the rotation's x axis */
void FUN_013533f0(Float4 *axis, const Float4A &rotation); /* derived name: the rotation's y axis */

/* derived names: four floats handed back by value in two integer registers:
 * the callers read the getter's temporary as two qwords and store four
 * dwords (`mov rax, [rbp-0x40]; mov [rbx+0x40], eax; shr rax, 0x20`,
 * 0x13e8519), which a struct of four floats (two vector halves) does not
 * give; the words' own use is not traced. 16-aligned: the getter's
 * temporary is at a multiple of 16 at every site that hands a stack slot
 * to FUN_01353470 or FUN_013533f0 (604 sites; FUN_0128cf70's at
 * [rbp-0x40], 8 bytes clear of the canary at -0x28, 0x128cfb4) */
union alignas(16) AxisValue01353470 { /* derived name */
    float f[4];
    u32 u[4];
};

static inline AxisValue01353470 axisX(const Float4A &rotation) /* derived name */
{
    AxisValue01353470 axis;
    FUN_01353470(reinterpret_cast<Float4 *>(&axis), rotation);
    return axis;
}

static inline AxisValue01353470 axisY(const Float4A &rotation) /* derived name */
{
    AxisValue01353470 axis;
    FUN_013533f0(reinterpret_cast<Float4 *>(&axis), rotation);
    return axis;
}

/* derived name: the four floats stored one by one */
static inline void setAxis(Float4 &out, AxisValue01353470 axis)
{
    out.x = axis.f[0];
    out.y = axis.f[1];
    out.z = axis.f[2];
    out.w = axis.f[3];
}

#endif
