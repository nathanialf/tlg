/* src/include/tlg_game_object016b7860.h: the class whose vtable is at
 * 0x16b7860, registered as "AnimationBhvExtern" (game region;
 * docs/TARGETS.md). Every name here is derived but the registered ones. */
#ifndef TLG_GAME_OBJECT016B7860_H
#define TLG_GAME_OBJECT016B7860_H

#include "tlg_types.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* the registered "BhvExtern" (regs.txt: 0x50 bytes, parent BhvNode): its
 * fields flags, externName and the node at +0x38. Its constructor sets
 * BhvNode's +0x24 to 1 after the fields: in the creator FUN_00bdb9d0 the
 * fields are cleared (+0x30, +0x28 and +0x2c one quadword, then +0x38 to
 * +0x50 one 16-byte and one 8-byte zero store), +0x24 set (0xbdbb0d) and
 * only then the derived class's vptr stored (0xbdbb15). The flags are set
 * in the body: +0x30's store before the quadword (0xbdbaef, 0xbdbaf7) is
 * the merge of +0x28 and +0x2c taking the later one's place (cookbook
 * 2142). Its own vtable is not known (its vptr store is dead wherever it is
 * inlined). */
class BhvExtern : public BhvNode
{
  public:
    BhvExtern(const Name &name) : BhvNode(name), unknown30(0), unknown40(0), unknown48(0)
    {
        flags = 0;
        nodeKind = 1;
    }

  private:
    u32 flags;       /* +0x28 */
    Name externName; /* +0x2c */
    int unknown30;   /* +0x30: 0 from the constructor; not traced */
    u8 unknown34[0x4];
    Ref00503fb0<BhvNode> node; /* +0x38: "BhvNode" (kind 12); derived name */
    void *unknown40;           /* +0x40: null from the constructor; not traced */
    void *unknown48;           /* +0x48: null from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x16b7860
 * (config/vtables.derived.base.txt, stored by FUN_00bdb9d0), registered as
 * "AnimationBhvExtern" (regs.txt: 0x50 bytes, parent BhvExtern; FUN_00bdbb50);
 * its destructor is not written. */
class Object016b7860 : public BhvExtern /* derived name */
{
  public:
    Object016b7860(const Name &name) : BhvExtern(name) {}

    virtual ~Object016b7860();
};

extern Type00503fb0 *D_58b6258; /* derived name: the type of Object016b7860 */

#endif
