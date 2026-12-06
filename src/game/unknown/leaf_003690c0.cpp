/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: the object at +0x8f8 of the global 0x57c9390's member
 * (leaf_00369260.cpp: the trico's tail): an array of the joints' names with
 * its own lock at +0x30. The rest is not traced. */
struct Tail003690c0 { /* derived name */
    u8 unknown0[0x30];
    Array01343a80<Name> joints30; /* +0x30 */
};

/* derived names: the name of the joint a weight along the tail picks, under
 * the array's lock: the weight held between 0 and 1, times the last index,
 * rounded (half added, to an int and back), the empty name when there are
 * no joints */
// NONMATCHING: 407 bytes for 408: the lock's wait loop (Lock059458a4::lock) without the base's
// flags copy after each exchange (`pushfq; pop rax; push rax; popfq` at 0x369103 and 0x3691a7,
// docs/DECISIONS.md D88; the lock's address made after the first exchange there, `lea r12,
// [rsi+0x44]` at 0x369105), and the end: the base returns nothing in rax (no `mov rax, rdi`
// after the result's store at 0x369226, the copy in edx, the result's address in rax) where
// a Name returned by value hands its address back: the base's is a function with no result
// that makes the Name at its first argument (a constructor's form; 0x369260 stores nothing to
// the slot before the call), not found. Everything else is the base's (round 960B).
Name FUN_003690c0(Tail003690c0 *tail, float value) /* derived name */
{
    Array01343a80<Name> &joints = tail->joints30;
    joints.lock.lock();
    const float weight = value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f);
    Name name = joints.size()
                    ? joints.at(unsigned(float(int(float(joints.size() - 1) * weight + 0.5f))))
                    : Name();
    joints.lock.unlock();
    return name;
}
