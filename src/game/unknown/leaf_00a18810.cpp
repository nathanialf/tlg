/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ce240.h"

/* derived name: the value a key has in GameProgress's table of names by
 * name (+0xa8; the entries of tlg_game_entry00a18f00.h), read under the
 * lock at +0x30c: the key's entry looked up by its index (`cmp [rax], ecx;
 * jne; cmp [rax+4], ecx` at 0xa18939), its value copied out (the name's
 * count raised, 0xa18950), the empty name for none (0xa1896a) */
// NONMATCHING: 83/104, 405 bytes against 402 (round 1832D, 1 compile + 1 mini): all but the end is the base's;
// the base has no `mov rax, rdi` before its return (the out slot written once on each arm, 0xa1895f /
// 0xa1896a): by cookbook 19860 not a Name returned by value but a CONSTRUCTOR of a class holding the name,
// built from (GameProgress, key) (rdi the object, rsi GameProgress, rdx the key); the class is not
// identified (func_004bc940.cpp and leaf_001b3c60.cpp use the result as a Name). FUN_00a1c590 is the same
// shape on PerpetualData's table (+0x118, lock +0x348).
Name Object016ce240::FUN_00a18810(const Name &key) /* derived name */
{
    lock30c.lock();
    Entry00a18f00 *entry = tablea8.find(key.index);
    Name value = entry ? entry->value : Name();
    lock30c.unlock();
    return value;
}
