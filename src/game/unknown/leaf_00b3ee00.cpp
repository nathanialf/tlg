/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016b5ae8.h"
#include "tlg_game_ranges013989c0.h"
#include "tlg_libc.h"

/* derived names: slot 8 of the vtable at 0x16b5ae8 (its pointer at
 * 0x16b5b38) and, through the thunk 0xb3f410 (`add rdi, -0x48; jmp`), slot 0
 * of the base at +0x48: while the object is active and the table has its
 * source entries, each entry that an index of a record's other list names
 * (from the start of the list, as Object016cf9f8::step walks them) whose
 * record entry has neither +0x2d0 nor +0x2d4 set is stepped by `dt`: its
 * short counts up through the object's count by the draws from the ranges at
 * +0xb0 while it is at or under +0xac and its first timer has run out, else it
 * follows its rate (a new rate and hold drawn from the ranges at +0xc0, +0xc8
 * and +0xd0 when the hold runs out); then, as FUN_01397000 draws them, the
 * angles the object asks for are turned (pitch from 1, roll too from 2). */
// NONMATCHING: 1530 bytes for 1546 (round 1914S, eight compiles): every block, branch, compare, clamp and float operation
// the base's; the residual is register allocation: the base splits `this` into rbx over the two rand calls of the rate
// draws while the hold is positive (`mov rbx, rax` before the call, `mov rdi, rbx` after) and reloads the source entries
// into rbx in their merged tail; this form keeps rbx for the source entries there (greedy: "%RBX no positive bundles"
// when `this` is split) and spills `this` first, so its stack slots are numbered differently throughout.
// NONMATCHING (the thunk FUN_00b3f410, _ZThn72_N14Object016b5ae88simulateEf): equal in the module; target check: its `jmp`
// reaches this body, which has no row and only the name FUN_00b3ee00 in config/functions.base.txt,
// so the thunk waits for the body's row.
void Object016b5ae8::simulate(float dt)
{
    if (!active)
        return;
    Entry016b5ae8 *source = table->source;
    if (!source)
        return;
    unsigned records_ = records->records.size();
    if (!records_)
        return;
    const Entry0137c090 *particles = records->table->source;
    for (unsigned i = 0; i < records_; ++i) {
        const Array05943280<unsigned> &list = records->records.at(i).list(records->variant ^ 1);
        unsigned size = list.size();
        const unsigned *indices = list.begin();
        for (unsigned j = 0; j < size; ++j) {
            unsigned index = indices[j];
            const Entry0137c090 &particle = particles[index];
            if (particle.unknown2d4 || particle.unknown2d0)
                continue;
            Entry016b5ae8 &entry = source[index];
            entry.unknown4 -= dt;
            entry.unknown24 += dt;
            if (entry.unknown0 <= unknownac && entry.unknown4 <= 0.0f) {
                entry.unknown8 -= dt;
                if (entry.unknown8 <= 0.0f) {
                    ++entry.unknown0;
                    if (count <= entry.unknown0)
                        entry.unknown0 = 0;
                    entry.unknownc = fabsf(entry.unknown14);
                    entry.unknown4 = randomIn013989c0(unknownb0[0], unknownb0[1]);
                    entry.unknown8 = randomIn013989c0(unknownb0[2], unknownb0[3]);
                }
            } else {
                entry.unknownc -= dt;
                entry.unknown10 -= dt;
                if (entry.unknown10 <= 0.0f) {
                    const float hold = randomIn013989c0(unknownc0.x, unknownc0.y);
                    if (hold > 0.0f) {
                        if (entry.unknown14 < 0.0f) {
                            const float rate =
                                1.0f /
                                std::max(1e-5f, randomIn013989c0(unknownd0[0], unknownd0[1]));
                            entry.unknown14 = rate;
                            entry.unknown28 = count * rate;
                            entry.unknown10 = hold;
                        } else {
                            const float rate =
                                1.0f / std::max(1e-5f, randomIn013989c0(unknownc0.z, unknownc0.w));
                            entry.unknown14 = -rate;
                            entry.unknown28 = count * rate;
                            entry.unknown10 = hold;
                        }
                    } else {
                        const float rate =
                            1.0f / std::max(1e-5f, randomIn013989c0(unknownc0.z, unknownc0.w));
                        entry.unknown14 = -rate;
                        entry.unknown10 = 1.0f;
                        entry.unknown28 = count * rate;
                    }
                }
                entry.unknown0 =
                    floorf(std::max(count * (entry.unknown24 / entry.unknown28), 0.0f));
                if (entry.unknown0 >= count) {
                    entry.unknown0 -= count;
                    entry.unknown0 = std::max<int>(entry.unknown0, 0);
                    entry.unknown24 = 0.0f;
                }
                entry.unknownc = fabsf(entry.unknown14);
            }
            if (unknown94) {
                const float frames = 30.0f * particle.phase30;
                const float decay = powf(0.99f, frames);
                const float factor = powf(unknown7c, frames);
                Vector016b5ae8 &angles = entry.position; /* pitch, yaw, roll */
                angles.x += dt * angles.y * (decay * unknown80 + factor);
                if (unknown94 >= 2)
                    angles.z += particle.unknown4 * unknown8c;
            }
        }
    }
}
