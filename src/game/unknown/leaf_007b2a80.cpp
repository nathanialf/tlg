/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_subcharacterproxyext.h"

/* derived names: the constructor (FUN_007b2850): the bases' constructors
 * inlined, the members set, the reference at +0xe8 set to a new object of
 * room 0x80, +0xf0 and +0x120 set again and the two ints at +0x5c and +0x60
 * cleared through their setters */
SubCharacterProxyExt::SubCharacterProxyExt(const Name &name)
    : CharacterProxyExt(name), unknownf0(0), RequestColliderMass(-1.0f), unknown124(0)
{
    unknowne8.set(FUN_00c63220(0x80));
    unknownf0 = 0;
    RequestColliderMass = 0.1f;
    setSelfFilter(0);
    setTargetFilter(0);
}

/* derived names: the complete destructor: FUN_007b2c00 first, then the
 * reference at +0xe8 released and the base's destructor run as a tail call;
 * FUN_007b2b40, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
SubCharacterProxyExt::~SubCharacterProxyExt()
{
    FUN_007b2c00(this);
}
