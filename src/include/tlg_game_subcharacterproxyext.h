/* src/include/tlg_game_subcharacterproxyext.h: SubCharacterProxyExt, the class
 * whose vtable is at 0x16adf60 (game region; docs/TARGETS.md). Its name and
 * RequestColliderMass are registered; the other names here are derived. */
#ifndef TLG_GAME_SUBCHARACTERPROXYEXT_H
#define TLG_GAME_SUBCHARACTERPROXYEXT_H

#include "tlg_math.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_rigidbodyext.h"

/* FUN_00c63220, the new object of links the constructor holds at +0xe8
 * (0x80 from 0x7b288d), is declared with the links
 * (tlg_game_links00c63970.h) */

/* SubCharacterProxyExt: its vtable at 0x16adf60 (stored by FUN_007b2850
 * FUN_007b2a80 FUN_007b2b40), 0x130 bytes (`mov edi, 0x130` before operator
 * new in its creator FUN_007b26f0), derived from CharacterProxyExt (the type
 * its creator leaves, D_5819108, is registered as "SubCharacterProxyExt",
 * parent "CharacterProxyExt", size 0x130, FUN_007b3320 at 0x7c8d49; its destructor 0x7b2a80 tail-calls 0x13671a0,
 * which tail-calls 0xced570: the chain VolumeExt, PhysicsExt,
 * Object01343880, Object016b9108; the constructor 0x7b2850 calls 0xcb6310,
 * the root's constructor, with the bases' constructors inlined). Its fields
 * are typed from the constructor's stores and the destructor's release of
 * +0xe8, and are not traced further. */
class SubCharacterProxyExt : public CharacterProxyExt
{
  public:
    SubCharacterProxyExt(const Name &name); /* 0x7b2850, its row named after it (D15) */
    virtual ~SubCharacterProxyExt();

    /* the links of the object at +0xe8 taken out and the reference emptied
     * (leaf_007b2c00.cpp), called first by the destructor */
    friend void FUN_007b2c00(SubCharacterProxyExt *self);

  private:
    /* +0xe8, in CharacterProxyExt's tail padding: set by compare-and-swap in the constructor (0x7b2996) */
    AtomicRef0045c470<Object016bdb18> unknowne8;
    int unknownf0; /* +0xf0 */
    u8 unknownf4[0x2c];
    float
        RequestColliderMass; /* +0x120: "RequestColliderMass": -1, then 0.1 from the constructor's body */
    int unknown124;          /* +0x124 */
    u8 unknown128[0x8];
};

#endif
