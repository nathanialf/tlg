/* src/include/tlg_game_entry00a925e0.h: the entry whose destructor is
 * 0xa925e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ENTRY00A925E0_H
#define TLG_GAME_ENTRY00A925E0_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"

/* derived names: the kind of pool the entry refers to; nothing of it is
 * traced but its base */
class Pool00a925e0 : public Object016a76f8
{
};

/* derived names: an entry of 0x5e0 bytes whose destructor is 0xa925e0
 * (leaf_00a925e0.cpp): the pool its reference at +0x5b0 holds given up,
 * its word at +0x48 reset first, then the Name at +0x0 released; its only
 * callers are the two destructors of leaf_00a920f0.cpp, one call per
 * entry. The rest is not traced. */
class Entry00a925e0
{
  public:
    /* the name and the reference empty, the reference then emptied by
     * compare-and-swap (Object016b2a88's constructor, FUN_00a91e30: `mov
     * qword [r15+0x5b0], 0` before `lock cmpxchg`) */
    Entry00a925e0()
    {
        pool.clear();
    }

    ~Entry00a925e0();

    /* the name released and the data cleared: 0x5a0 bytes from +0x10 and
     * 0x20 from +0x5b8 (FUN_00a91e30: the call to memset, then one 32-byte
     * store) */
    void clear() /* derived name */
    {
        name0.release();
        memset(data10, 0, sizeof(data10));
        memset(unknown5b8, 0, sizeof(unknown5b8));
    }

    Name name0; /* +0x0 */

  private:
    u8 unknown4[0xc];
    u8 data10[0x5a0];                   /* +0x10 (derived name) */
    PoolRef01343090<Pool00a925e0> pool; /* +0x5b0 */
    u8 unknown5b8[0x20];
    u8 unknown5d8[0x8];
};

#endif
