/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a node the ring may take and the value stored beside it
 * (FUN_00c0fb30 fills an array of them, 0x18 bytes each) */
struct Choice00c10210 {
    Node583950 *node;
    void *value; /* +0x8 */
    u64 unknown10;
};

/* derived name: with no choices nothing; unless the ring's last node is among the choices with no
 * value, one choice taken at random is stored at the ring's next index
 * (nothing when its node is null, when the ring is full, or when its node
 * has bit 1 of +0x84 set while the entry at +0x1cc holds a node) */
// NONMATCHING: registers: the base keeps the taken node in rdx and the next index in eax (`lea rax,
// [rdx + rdx*2]; mov rdx, [r14 + rax*8]`), this build the node in rax and the index in edx; the
// tail's schedule follows (`lea esi, [rax + 1]` after the mask's `and`)
void FUN_00c10210(WalkRing583950 *ring, Choice00c10210 *choices, unsigned count) /* derived name */
{
    Node583950 *current = ring->last < ring->walked ? ring->nodes[ring->last & 15] : 0;
    if (count == 0)
        return;
    for (unsigned i = 0; i < count; ++i) {
        if (current == choices[i].node && !choices[i].value)
            return;
    }
    const unsigned pick = count >= 2 ? static_cast<unsigned>(rand()) % count : 0;
    Node583950 *node = choices[pick].node;
    if (!node)
        return;
    void *value = choices[pick].value;
    if (ring->unknown1cc < ring->walked && ring->nodes[ring->unknown1cc & 15] &&
        (node->flags84 & 2))
        return;
    const unsigned next = ring->last + 1;
    if (next - ring->first > 15)
        return;
    const unsigned at = ring->walked;
    ring->nodes[at & 15] = node;
    ring->values[at & 15] = value;
    ring->unknown1d4 &= ~(1 << (at & 15));
    ring->walked = at + 1;
    ring->unknown1c8 = next < at ? next : at;
    if (node->flags84 & 1)
        ring->unknown1cc = at;
}
