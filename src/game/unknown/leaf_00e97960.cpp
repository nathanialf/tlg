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
Object016be370::Object016be370(const Name &name)
    : Object016b9108(name), held38(), name40(), name44(), unknown48(1), pending50(0)
{
    D_5938c40->unknown100->add(AtomicRef0045c470<Object016be370>(this));
}
