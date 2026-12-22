/* src/include/tlg_game_object016b6440.h: the class whose vtable is at
 * 0x16b6440 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B6440_H
#define TLG_GAME_OBJECT016B6440_H

#include "tlg_types.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b6440 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b6440
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b4a640
 * and its complete destructor FUN_00b4a7b0), derived from Object016b85e0: a
 * counted reference to a pool at +0x250. Its complete destructor gives
 * the pool up (PoolRef01343090::shutdown()), then the reference is released
 * and the base's destructor 0xc55550 runs as a tail call; FUN_00b4a960, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. The other members are not traced.
 * Registered as "GrassSourceEntity" (regs.txt: 0x260 bytes, parent
 * "Entity", FUN_00a31aa0 0xa434b9); its creator FUN_00b4a640 inlines the
 * constructor after the base's 0xc55320. The link Base016d2068 at +0x238,
 * as in Object016b1d98 and SoundSourceLiner (Entity's other classes with a
 * list link there): its 16-byte store of zero comes before the vptr's
 * (0xb4a75f, vptr 0xb4a768), which only a base constructed before the
 * vptr gives; the members' 16 bytes after it are a store of their own
 * (0xb4a76b). */
class Object016b6440 : public Object016b85e0, public Base016d2068 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the link at
     * +0x238 cleared, the vptr, then +0x248 to +0x258 zero */
    Object016b6440(const Name &name) : Object016b85e0(name), unknown248(0), include(0) {}

    virtual ~Object016b6440();

  private:
    int unknown248;                     /* +0x248: 0 from the constructor; not traced */
    unsigned include;                   /* +0x24c: "include"; 0 from the constructor */
    PoolRef01343090<Pool016b6440> pool; /* +0x250 */
};

extern Type00503fb0 *D_5833ba0; /* derived name: the type of Object016b6440 */

#endif
