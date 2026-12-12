/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_sndx_speakers00f0cdd0.h"

/* derived name: what is left of a number of turns after its whole turns, in
 * [0, 1) */
static inline f32 turnPart(f32 turns) /* derived name */
{
    const f32 part = turns - (f32)(s32)turns;
    return 0.0f <= turns ? part : part + 1.0f;
}

/* derived name: the sine of a number of turns from the table of its first
 * quarter (1024 steps), between two steps by the part of a step */
static inline f32 turnSine(f32 turns) /* derived name */
{
    f32 part = turnPart(turns);
    f32 sign = 1.0f;
    if (part < 0.25f) {
    } else if (part < 0.5f) {
        part = 0.5f - part;
    } else if (part < 0.75f) {
        part = part - 0.5f;
        sign = -1.0f;
    } else {
        part = 1.0f - part;
        sign = -1.0f;
    }
    const f32 at = part * 1024.0f;
    const s32 step = (s32)at;
    const f32 between = at - (f32)step;
    return sign * ((1.0f - between) * D_1522a70[step] + between * D_1522a70[step + 1]);
}

/* derived names: the value of one of a player's four slots (the parameters
 * 0x1000 to 0x1017: an oscillator): its depth times its wave at its phase.
 * Another slot that is set and aims at this one's depth (parameter 0x100c
 * + index) scales the depth by its own value from 0 to 1, one that aims at
 * its offset (0x1008 + index) adds its value to the phase; `visited` holds
 * the slots already asked, so a ring of slots ends. The wave by the slot's
 * kind: 0 a sine, 1 a rising ramp, 2 a falling one, 3 a triangle, 4 a
 * square, 5 the slot's random value, 6 a sine scaled by the random value's
 * low byte. `unipolar` gives the value from 0 to 1 about its middle (the
 * phase half a turn on). */
f32 FUN_00ede810(Player00edd500 *player, u32 index, bool unipolar, u32 visited) /* derived name */
{
    visited |= 1 << index;
    const Slot00edd500 &slot = player->slots[index];
    f32 depth = slot.unknown8;
    f32 turns = slot.phase + slot.unknown4;
    for (u32 other = 0; other < 4; ++other) {
        if (other == index || (visited & (1 << other)) || !(player->slotsSet & (1 << other)))
            continue;
        const u32 target = player->slots[other].unknown0;
        if (target == index + 0x100c)
            depth *= FUN_00ede810(player, other, true, visited);
        else if (target == index + 0x1008)
            turns += FUN_00ede810(player, other, false, visited);
    }
    if (player->unknown2ae & (1ull << index))
        depth *= player->unknown2b0[index];
    if (unipolar)
        turns += 0.5f;
    f32 value = 0.0f;
    const f32 part = turnPart(turns);
    switch (slot.unknown1) {
    case 0:
        value = turnSine(part);
        break;
    case 1:
        value = part < 0.5f ? part * 2.0f : part * 2.0f - 1.0f;
        break;
    case 2:
        value = part < 0.5f ? part * -2.0f : part * -2.0f + 1.0f;
        break;
    case 3:
        if (part < 0.25f)
            value = part * 4.0f;
        else if (part < 0.75f)
            value = 2.0f - part * 4.0f;
        else
            value = part * 4.0f - 4.0f;
        break;
    case 4:
        value = part < 0.5f ? 1.0f : -1.0f;
        break;
    case 5:
        value = slot.unknown12 * (1.0f / 16384.0f);
        break;
    case 6:
        value = turnSine(part) * ((u8)slot.unknown12 * 0.5f * (1.0f / 256.0f) + 0.5f);
        break;
    }
    f32 result = depth * value;
    if (unipolar)
        result = (depth * -0.5f + 1.0f) + result;
    return result;
}
