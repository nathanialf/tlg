/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00d62e30.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016be370.h"

/* FUN_00e97960, the constructor: the base built from the name, the link and
 * the members cleared, the word at +0x48 set to 1; then the object adds a
 * reference to itself to its list in the lists the object at 0x5938c40
 * holds at +0x100 (0xe979b4 to 0xe97bb2), as Object016ba7c0's constructor
 * does through FUN_00d62e30 (leaf_00d56d80.cpp). Its factory FUN_00e97800
 * allocates 0x58 bytes. */
// NONMATCHING: 599 bytes against 631, single and in a mini with leaf_0139e0d0.cpp (round 1854D, 2
// compiles): the stores, both null tests of `this` (0xe97992, 0xe97b35), the list's add and its lock
// are the base's; left: the count's address this+8 one value here, held in r14 from before the test
// (GVN's scalar PRE puts it in the entry block), computed apart in the base (inside the raise's block,
// 0xe979ce, and again after the mutex, 0xe979ec, that one spilled for the drop); typing the reference
// AtomicRef0045c470<Object016b9108> (FUN_00d62e30's) changes nothing
Object016be370::Object016be370(const Name &name)
    : Object016b9108(name), held38(), name40(), name44(), unknown48(1), pending50(0)
{
    D_5938c40->unknown100->add(AtomicRef0045c470<Object016b9108>(this));
}
