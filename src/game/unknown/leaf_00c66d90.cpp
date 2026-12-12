/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_libc.h"

#include "tlg_game_clamp.h"
#include "tlg_game_part00c66390.h"

/* derived name: a value kept between two bounds, the three by value */
static inline float clampValue(float value, float low, float high)
{
    return value < low ? low : value < high ? value : high;
}

/* derived name: a trigger's push past the dead zone (a quarter) */
static inline float triggerPush(u8 value)
{
    const float push = clampTo(value / 255.0f, 0.0f, 1.0f);
    return push < 0.25f ? 0.0f : (push - 0.25f) / 0.75f;
}

/* derived name: the port's sample made the block's state of that port: the
 * buttons renamed bit by bit (circle and cross decide and cancel one way or
 * the other), what was pressed and released since the last fill, the sticks
 * and triggers past their dead zones, the touches (none: the first point
 * cleared and, as the base has it, the FIRST port's second point), the
 * motion sensors, and the reader's two words */
// NONMATCHING: 248/264 single-unit, 1208 bytes against 1208 (round 1766S, three compiles). The three
// leads of round 1764S are measured one at a time and kept: std::min(1.0f, length) gives the base's
// `vminss len, len, 1.0`; the inverse and the push before the two products (`inverse * axis`) give
// `vdivss; vaddss; vmulss; vmulss; vmulss` with the base's operands; both quotients as float locals
// before a clamp BY VALUE give `vcvtsi2ss x; vmulss; vcvtsi2ss y` before the first clamp (171
// differing lines to 35, the size equal).
// What remains: the registers of each stick's three results. Base: left y/inverse xmm6, push xmm7
// (here xmm7, xmm6); right x xmm5, y/inverse xmm1 (here xmm1, xmm5). They follow the ORDER OF THE
// THREE PHIS at each join (read from this unit's IR: left push, y, x; right x, y, push; the base's
// registers are those of left y, push, x and right y, x, push). That order is the order in which
// SROA's promotion walks the allocas (PromoteMemoryToRegister.cpp run(): a removed alloca's slot is
// refilled with the LAST one, RemoveFromAllocasList; each phi is inserted at the block's front;
// SROA hands the allocas over in reverse declaration order): s1766/phisim.py reproduces this unit's
// two orders from its declaration list. The base's two orders are then a statement about which
// locals the developer declared and where (processed left x, push, y and right push, x, y). Not
// found by the simulator: any order of these seven locals per stick declared stick by stick, the
// six results declared together, a local {x, y} or {x, y, push} struct per stick (phisim2..4.py).
// Not tried: the sticks through one inline function writing three reference results (its allocas
// join the caller's list at the front when inlined) and the integer locals
// (leftX .. r2, sample, before) declared elsewhere or not at all.
// The references to the port's touches and motion are bound before the sticks: the base keeps
// `lea rdx, [r9 + r9*2]` in the block of the button stores and the `imul 14` / `shl 4` in the block
// after the first stick (MachineSink moves an instruction whose users are all past a
// post-dominating successor: MachineSink.cpp isProfitableToSinkTo), as this text gives.
void FUN_00c66d90(Part00c66390 *part, Block00c66d90 *block)
{
    const unsigned buttons = part->sample10->buttons;
    unsigned now = 0;
    if (buttons & 0x8)
        now |= 0x100;
    if (buttons & 0x10)
        now |= 0x10;
    if (buttons & 0x20)
        now |= 0x80;
    if (buttons & 0x40)
        now |= 0x20;
    if (buttons & 0x80)
        now |= 0x40;
    if (buttons & 0x400)
        now |= 0x400;
    if (buttons & 0x100)
        now |= 0x1000;
    if (buttons & 0x2)
        now |= 0x4000;
    if (buttons & 0x800)
        now |= 0x800;
    if (buttons & 0x200)
        now |= 0x2000;
    if (buttons & 0x4)
        now |= 0x8000;
    if (buttons & 0x1000)
        now |= 0x8;
    if (buttons & 0x2000)
        now |= 0x2;
    if (buttons & 0x4000)
        now |= 0x1;
    if (buttons & 0x8000)
        now |= 0x4;
    if (buttons & 0x100000)
        now |= 0x10000;
    if (part->swapped8) {
        if (buttons & 0x2000)
            now |= 0x20000;
        if (buttons & 0x4000)
            now |= 0x40000;
    } else {
        if (buttons & 0x2000)
            now |= 0x40000;
        if (buttons & 0x4000)
            now |= 0x20000;
    }

    const int port = part->port18;
    PadButtons00c66d90 &state = block->buttons[port];
    PadTouches00c66d90 &touches = block->touches[port];
    PadMotion00c66d90 &motion = block->motion[port];
    const unsigned before = state.now;
    state.now = now;
    state.pressed = now & ~before;
    state.released = before & ~now;
    state.held = now & before;

    const PadSample00c66d90 *sample = part->sample10;
    const int leftX = sample->leftX - 128;
    const int leftY = 128 - sample->leftY;
    const int rightX = sample->rightX - 128;
    const int rightY = 128 - sample->rightY;
    const u8 l2 = sample->l2;
    const u8 r2 = sample->r2;

    /* each stick: a direction of length one and the push past the dead zone
     * (a quarter), nothing inside it */
    float leftDirectionX = 0.0f;
    float leftDirectionY = 0.0f;
    float leftPush = 0.0f;
    float leftAxisX = leftX / 128.0f;
    float leftAxisY = leftY / 128.0f;
    leftAxisX = clampValue(leftAxisX, -1.0f, 1.0f);
    leftAxisY = clampValue(leftAxisY, -1.0f, 1.0f);
    float leftLength = sqrtf(leftAxisX * leftAxisX + leftAxisY * leftAxisY);
    if (leftLength >= 0.25f) {
        leftLength = std::min(1.0f, leftLength);
        const float inverse = 1.0f / leftLength;
        leftPush = (leftLength - 0.25f) / 0.75f;
        leftDirectionX = inverse * leftAxisX;
        leftDirectionY = inverse * leftAxisY;
    }
    block->sticks[port].left.x = leftDirectionX;
    block->sticks[port].left.y = leftDirectionY;
    block->sticks[port].left.push = leftPush;

    float rightDirectionX = 0.0f;
    float rightDirectionY = 0.0f;
    float rightPush = 0.0f;
    float rightAxisX = rightX / 128.0f;
    float rightAxisY = rightY / 128.0f;
    rightAxisX = clampValue(rightAxisX, -1.0f, 1.0f);
    rightAxisY = clampValue(rightAxisY, -1.0f, 1.0f);
    float rightLength = sqrtf(rightAxisX * rightAxisX + rightAxisY * rightAxisY);
    if (rightLength >= 0.25f) {
        rightLength = std::min(1.0f, rightLength);
        const float inverse = 1.0f / rightLength;
        rightPush = (rightLength - 0.25f) / 0.75f;
        rightDirectionX = inverse * rightAxisX;
        rightDirectionY = inverse * rightAxisY;
    }
    block->sticks[port].right.x = rightDirectionX;
    block->sticks[port].right.y = rightDirectionY;
    block->sticks[port].right.push = rightPush;

    block->sticks[port].l2 = triggerPush(l2);
    block->sticks[port].r2 = triggerPush(r2);

    const PadSample00c66d90 *touched = part->sample10;
    if (touched->touchCount) {
        touches.point[0].x = touched->touch[0].x;
        touches.point[0].y = touched->touch[0].y;
        touches.point[0].id = touched->touch[0].id;
        touches.point[1].x = touched->touch[1].x;
        touches.point[1].y = touched->touch[1].y;
        touches.point[1].id = touched->touch[1].id;
    } else {
        touches.point[0].x = block->touches->point[1].x = 0;
        touches.point[0].y = block->touches->point[1].y = 0;
        touches.point[0].id = block->touches->point[1].id = 0xff;
    }
    touches.count = touched->touchCount;

    motion.orientation = Float4A(part->sample10->orientation);
    motion.acceleration = Float4A(part->sample10->acceleration[0], part->sample10->acceleration[1],
                                  part->sample10->acceleration[2], 0.0f);
    motion.angular = Float4A(part->sample10->angular[0], part->sample10->angular[1],
                             part->sample10->angular[2], 0.0f);

    block->pairs[port].unknown4 = part->unknown4c;
    block->pairs[port].unknown0 = part->unknown48;
    part->previous40 = buttons;
}
