/* src/include/tlg_game_object016d06d0.h: the class whose vtable is at
 * 0x16d06d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D06D0_H
#define TLG_GAME_OBJECT016D06D0_H

#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016d0660.h"
#include "tlg_game_object016d0698.h"

/* derived names: the class whose vtable is at 0x16d06d0
 * (config/vtables.derived.base.txt, stored by FUN_00c24000 FUN_013a2770 FUN_013a2840), the
 * type registered as "CustomShader" (FUN_00e10cd0 at 0xe462fd, 0x70 bytes; the
 * fields' names are the registration's), derived from Object016b9108: its
 * slots 2 to 4 are the base's.
 * The destructor is implicit: FUN_013a2770 and the deleting
 * FUN_013a2840 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_013a2770.cpp) emits the vtable
 * with both. */
class Object016d06d0 : public Object016b9108 /* derived name */
{
  public:
    Object016d06d0(const Name &name); /* FUN_00c24000 */

    Name path; /* +0x24: registered; released by the destructor (`mov eax, [rbx+0x24]; shl 5`) */

  private:
    int hasCustomZPass; /* +0x28: zero from the constructor's body */
    int pass;           /* +0x2c: left as it is by the constructor */
    int flags30;        /* +0x30: "flags", zero from the constructor's body, before +0x28 */
    /* +0x38, +0x50: "CustomShaderParam" and "CustomShaderTexture", each
     * emptied by the constructor in line (its class's own clear(), with no
     * copy left in the executable: 0xc240a9, 0xc241c0) and torn down by the
     * destructor (`lea rdi, [rbx+0x38]; call 0x134f620`) */
    RefArray0134f620<Object016d0660> params;   /* derived name */
    RefArray0134f620<Object016d0698> textures; /* derived name */
    /* +0x68: the hash of the names of both lists' objects joined
     * (FUN_00c24300); zero from the constructor's body, last */
    u32 hash; /* derived name */
    u8 unknown6c[0x4];
};

#endif
