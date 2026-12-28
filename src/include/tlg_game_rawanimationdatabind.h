/* src/include/tlg_game_rawanimationdatabind.h: RawAnimationDataBind (game
 * region; docs/TARGETS.md). */
#ifndef TLG_GAME_RAWANIMATIONDATABIND_H
#define TLG_GAME_RAWANIMATIONDATABIND_H

#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7fb0.h"

/* RawAnimationDataBind: the class whose vtable is at 0x16b79f0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00be4000 and
 * its complete destructor FUN_00be48c0), derived from Object016c7fb0. Its
 * type is D_58b6450, which FUN_00be42d0 registers (FUN_00cbb0e0 at
 * 0xbe4719: the name "RawAnimationDataBind", the parent
 * "AnimationDataBind", the size 0x108, the one field "data" at +0xd8, record
 * kind 11, as Object016be338's weights). The constructor is inlined in the
 * creator: the base's, the vptr, then the data's ('CDAT' at +0xec, the rest
 * zero: 0xbe4273 to 0xbe4292). The destructor's body is empty; the data's
 * buffer is reset, then the base's destructor FUN_00be1980 runs as a tail
 * call. FUN_00be4960, slot 1, is the deleting one. The destructor is the
 * class's key function, so leaf_00be48c0.cpp emits the vtable. */
class RawAnimationDataBind : public Object016c7fb0
{
  public:
    RawAnimationDataBind(const Name &name) : Object016c7fb0(name) {}

    virtual ~RawAnimationDataBind();
    virtual void slot5(); /* derived name; 0xbe4a60 */
    virtual void slot6(); /* derived name; 0xbe4a70 */
    virtual int slot7();  /* derived name; 0xbe4a10 */

  private:
    FileData00d44b30 data; /* +0xd8: "data" */
};

static_assert(sizeof(RawAnimationDataBind) == 0x108, "RawAnimationDataBind");

#endif
